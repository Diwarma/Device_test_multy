/*
 * stm32_usb_driver.c - High-Speed USB драйвер для STM32
 * 
 * Использует асинхронные URB (несколько в полёте) для максимальной скорости.
 * Основано на usb-skeleton.c, драйверах lan78xx и usbnet.
 */

#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/usb.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/slab.h>
#include <linux/kfifo.h>
#include <linux/wait.h>
#include <linux/mutex.h>
#include <linux/spinlock.h>

#define VENDOR_ID  0x0483
#define PRODUCT_ID 0x5740

/* ====== КЛЮЧЕВЫЕ ПАРАМЕТРЫ ДЛЯ СКОРОСТИ ====== */
#define NUM_RX_URBS     16              // Количество RX URB
#define NUM_TX_URBS     16              // Количество TX URB 
#define URB_BUF_SIZE    16384           // 16 КБ на один URB
#define RX_FIFO_SIZE    (1024 * 1024)   // 1 МБ буфер приёма
#define TX_FIFO_SIZE    (1024 * 1024)   // 1 МБ буфер отправки

/* ====== Структура одного URB ====== */
struct stm32_urb {
    struct urb *urb;
    u8 *buffer;
    struct stm32_usb_dev *dev;
    int dir;                // 0 = RX, 1 = TX
};

//Структура устройства
struct stm32_usb_dev {
    struct usb_device *udev;
    struct usb_interface *interface;

    unsigned char bulk_in_addr;
    unsigned char bulk_out_addr;
    size_t bulk_in_size;
    size_t bulk_out_size;

    // RX: устройство -> хост 
    struct kfifo rx_fifo;
    spinlock_t rx_lock;
    wait_queue_head_t rx_wait;

    // TX: хост -> устройство
    struct kfifo tx_fifo;
    spinlock_t tx_lock;
    wait_queue_head_t tx_wait;

    struct stm32_urb rx_urbs[NUM_RX_URBS];
    struct stm32_urb tx_urbs[NUM_TX_URBS];

    atomic_t tx_urbs_free;
    bool device_present;

    struct cdev cdev;
};

static dev_t dev_num;
static struct class *stm32_class;
static struct stm32_usb_dev *g_dev;

//RX CALLBACK - вызывается при завершении приема URB
static void stm32_rx_callback(struct urb *urb)
{
    struct stm32_urb *sur = urb->context;
    struct stm32_usb_dev *dev = sur->dev;
    unsigned long flags;
    int retval;

    if (!dev)
        return;

    switch (urb->status) {
    case 0:
        break;
    case -ECONNRESET:
    case -ENOENT:
    case -ESHUTDOWN:
        return;     // URB убит - не переотправляем
    case -EPIPE:
        usb_clear_halt(urb->dev, urb->pipe);
        break;
    default:
        break;
    }

    // Копируем полученные данные в FIFO
    if (urb->actual_length > 0) {
        spin_lock_irqsave(&dev->rx_lock, flags);
        kfifo_in(&dev->rx_fifo, sur->buffer, urb->actual_length);
        spin_unlock_irqrestore(&dev->rx_lock, flags);

        /* Будим читателей */
        wake_up_interruptible(&dev->rx_wait);
    }

    // НЕМЕДЛЕННО переотправляем URB - это ключ к скорости! 
    if (dev->device_present) {
        usb_fill_bulk_urb(urb, dev->udev,
                          usb_rcvbulkpipe(dev->udev, dev->bulk_in_addr),
                          sur->buffer, URB_BUF_SIZE,
                          stm32_rx_callback, sur);
        retval = usb_submit_urb(urb, GFP_ATOMIC);
        if (retval)
            pr_err("stm32_usb: rx resubmit failed: %d\n", retval);
    }
}

// FSYNC - ждём, пока все TX URBs завершатся
 static int stm32_fsync(struct file *file, loff_t start, loff_t end, int datasync)
{
    struct stm32_usb_dev *dev = file->private_data;
    int ret;

    if (!dev->device_present)
        return -ENODEV;

    //Ждём, пока все TX URBs освободятся (данные реально ушли)
    ret = wait_event_interruptible(dev->tx_wait,
                atomic_read(&dev->tx_urbs_free) == NUM_TX_URBS ||
                !dev->device_present);

    if (!dev->device_present)
        return -ENODEV;

    return ret;
}

//TX CALLBACK - вызывается при завершении отправки URB
static void stm32_tx_callback(struct urb *urb)
{
    struct stm32_urb *sur = urb->context;
    struct stm32_usb_dev *dev = sur->dev;
    unsigned long flags;
    unsigned int len;
    int retval;

    if (!dev)
        return;

    switch (urb->status) {
    case 0:
    case -ECONNRESET:
    case -ENOENT:
    case -ESHUTDOWN:
        break;
    case -EPIPE:
        usb_clear_halt(urb->dev, urb->pipe);
        break;
    default:
        break;
    }

    //Пробуем сразу отправить следующий блок из FIFO
    if (dev->device_present) {
        spin_lock_irqsave(&dev->tx_lock, flags);
        if (!kfifo_is_empty(&dev->tx_fifo)) {
            len = kfifo_len(&dev->tx_fifo);
            if (len > URB_BUF_SIZE)
                len = URB_BUF_SIZE;
            kfifo_out(&dev->tx_fifo, sur->buffer, len);
            spin_unlock_irqrestore(&dev->tx_lock, flags);

            usb_fill_bulk_urb(urb, dev->udev,
                              usb_sndbulkpipe(dev->udev, dev->bulk_out_addr),
                              sur->buffer, len,
                              stm32_tx_callback, sur);
            retval = usb_submit_urb(urb, GFP_ATOMIC);
            if (retval) {
                pr_err("stm32_usb: tx resubmit failed: %d\n", retval);
                atomic_inc(&dev->tx_urbs_free);
                wake_up_interruptible(&dev->tx_wait);
            }
            return;
        }
        spin_unlock_irqrestore(&dev->tx_lock, flags);
    }

    // URB свободен
    atomic_inc(&dev->tx_urbs_free);
    wake_up_interruptible(&dev->tx_wait);
}

//FILE OPERATIONS
 static int stm32_open(struct inode *inode, struct file *file)
{
    struct stm32_usb_dev *dev;

    dev = container_of(inode->i_cdev, struct stm32_usb_dev, cdev);
    file->private_data = dev;

    if (!dev->device_present) {
        pr_err("stm32_usb: Device not connected\n");
        return -ENODEV;
    }

    pr_info("stm32_usb: Open\n");
    return 0;
}

static int stm32_release(struct inode *inode, struct file *file)
{
    pr_info("stm32_usb: Release\n");
    return 0;
}

static ssize_t stm32_read(struct file *file, char __user *buf,
                          size_t count, loff_t *ppos)
{
    struct stm32_usb_dev *dev = file->private_data;
    unsigned int copied = 0;
    int ret;

    if (!dev->device_present)
        return -ENODEV;

    if (kfifo_is_empty(&dev->rx_fifo)) {
        if (file->f_flags & O_NONBLOCK)
            return -EAGAIN;

        ret = wait_event_interruptible(dev->rx_wait,
                    !kfifo_is_empty(&dev->rx_fifo) || !dev->device_present);
        if (ret)
            return ret;

        if (!dev->device_present)
            return -ENODEV;
    }

    ret = kfifo_to_user(&dev->rx_fifo, buf, count, &copied);
    if (ret)
        return -EFAULT;

    return copied;
}

static ssize_t stm32_write(struct file *file, const char __user *buf,
                           size_t count, loff_t *ppos)
{
    struct stm32_usb_dev *dev = file->private_data;
    unsigned int copied = 0;
    int i, ret;

    if (!dev->device_present)
        return -ENODEV;

    // Копируем данные в TX FIFO
    ret = kfifo_from_user(&dev->tx_fifo, buf, count, &copied);
    if (ret)
        return -EFAULT;

    if (copied == 0) {
        if (file->f_flags & O_NONBLOCK)
            return -EAGAIN;
        return 0;
    }

    // Отправляем через все свободные URB
    for (i = 0; i < NUM_TX_URBS; i++) {
        struct stm32_urb *sur = &dev->tx_urbs[i];
        unsigned long flags;
        unsigned int len;

        if (atomic_read(&dev->tx_urbs_free) <= 0)
            break;

        if (sur->urb->status == -EINPROGRESS)
            continue;

        spin_lock_irqsave(&dev->tx_lock, flags);
        if (kfifo_is_empty(&dev->tx_fifo)) {
            spin_unlock_irqrestore(&dev->tx_lock, flags);
            break;
        }
        len = kfifo_len(&dev->tx_fifo);
        if (len > URB_BUF_SIZE)
            len = URB_BUF_SIZE;
        kfifo_out(&dev->tx_fifo, sur->buffer, len);
        spin_unlock_irqrestore(&dev->tx_lock, flags);

        atomic_dec(&dev->tx_urbs_free);

        usb_fill_bulk_urb(sur->urb, dev->udev,
                          usb_sndbulkpipe(dev->udev, dev->bulk_out_addr),
                          sur->buffer, len,
                          stm32_tx_callback, sur);
        ret = usb_submit_urb(sur->urb, GFP_KERNEL);
        if (ret) {
            atomic_inc(&dev->tx_urbs_free);
            pr_err("stm32_usb: submit failed: %d\n", ret);
            break;
        }
    }

    return copied;
}
static __poll_t stm32_poll(struct file *file,
                          poll_table *wait)
{
    struct stm32_usb_dev *dev = file->private_data;
    __poll_t mask = 0;

    poll_wait(file, &dev->rx_wait, wait);
    poll_wait(file, &dev->tx_wait, wait);

    if (!READ_ONCE(dev->device_present))
        return EPOLLERR | EPOLLHUP;

    if (!kfifo_is_empty(&dev->rx_fifo))
        mask |= EPOLLIN | EPOLLRDNORM;

    if (kfifo_avail(&dev->tx_fifo) > 0)
        mask |= EPOLLOUT | EPOLLWRNORM;

    return mask;
}

static const struct file_operations stm32_fops = {
    .owner   = THIS_MODULE,
    .open    = stm32_open,
    .release = stm32_release,
    .read    = stm32_read,
    .write   = stm32_write,
    .fsync   = stm32_fsync,  
    .poll    = stm32_poll,
};

/* ============================================================
 * stm32_probe_cleanup - освобождает все ресурсы, выделенные в probe
 *
 * Вызывается при любой ошибке в stm32_probe.
 * Флаги показывают, что именно уже было создано.
 * ============================================================ */
static void stm32_probe_cleanup(struct stm32_usb_dev *dev,
                                 bool device_ok,
                                 bool cdev_ok,
                                 bool rx_fifo_ok,
                                 bool tx_fifo_ok,
                                 bool g_dev_set)
{
    int i;

    if (!dev)
        return;

    /* Освобождаем все RX URB (usb_kill_urb безопасен и для неотправленных) */
    for (i = 0; i < NUM_RX_URBS; i++) {
        struct stm32_urb *sur = &dev->rx_urbs[i];

        if (sur->urb) {
            usb_kill_urb(sur->urb);
            usb_free_urb(sur->urb);
            sur->urb = NULL;
        }
        if (sur->buffer) {
            kfree(sur->buffer);
            sur->buffer = NULL;
        }
    }

    /* Освобождаем все TX URB (они не отправлялись) */
    for (i = 0; i < NUM_TX_URBS; i++) {
        struct stm32_urb *sur = &dev->tx_urbs[i];

        if (sur->urb) {
            usb_free_urb(sur->urb);
            sur->urb = NULL;
        }
        if (sur->buffer) {
            kfree(sur->buffer);
            sur->buffer = NULL;
        }
    }

    /* Откатываем регистрации (в обратном порядке) */
    if (device_ok)
        device_destroy(stm32_class, dev_num);
    if (cdev_ok)
        cdev_del(&dev->cdev);
    if (tx_fifo_ok)
        kfifo_free(&dev->tx_fifo);
    if (rx_fifo_ok)
        kfifo_free(&dev->rx_fifo);
    if (g_dev_set)
        g_dev = NULL;

    kfree(dev);
}

//USB PROBE
 static int stm32_probe(struct usb_interface *interface,
                       const struct usb_device_id *id)
{
    struct stm32_usb_dev *dev;
    struct usb_host_interface *iface_desc;
    struct usb_endpoint_descriptor *ep;
    struct device *stm32_device;
    int i, retval;

    //Флаги состояния для очистки
    bool rx_fifo_ok = false;
    bool tx_fifo_ok = false;
    bool cdev_ok    = false;
    bool device_ok  = false;
    bool g_dev_set  = false;

    pr_info("stm32_usb: Probe (interface %d)\n",
            interface->cur_altsetting->desc.bInterfaceNumber);

    // 1. Захватываем только интерфейс 1 (CDC Data) 
    if (interface->cur_altsetting->desc.bInterfaceNumber != 1) {
        pr_info("stm32_usb: Skipping interface %d\n",
                interface->cur_altsetting->desc.bInterfaceNumber);
        return -ENODEV;
    }

    // 2. Выделяем структуру устройства 
    dev = kzalloc(sizeof(*dev), GFP_KERNEL);
    if (!dev)
        return -ENOMEM;

    dev->udev = interface_to_usbdev(interface);
    dev->interface = interface;
    dev->device_present = true;

    spin_lock_init(&dev->rx_lock);
    spin_lock_init(&dev->tx_lock);
    init_waitqueue_head(&dev->rx_wait);
    init_waitqueue_head(&dev->tx_wait);
    atomic_set(&dev->tx_urbs_free, NUM_TX_URBS);

    // 3. RX FIFO
    if (kfifo_alloc(&dev->rx_fifo, RX_FIFO_SIZE, GFP_KERNEL)) {
        pr_err("stm32_usb: rx_fifo alloc failed\n");
        kfree(dev);
        return -ENOMEM;
    }
    rx_fifo_ok = true;

    // 4. TX FIFO
    if (kfifo_alloc(&dev->tx_fifo, TX_FIFO_SIZE, GFP_KERNEL)) {
        pr_err("stm32_usb: tx_fifo alloc failed\n");
        kfifo_free(&dev->rx_fifo);
        kfree(dev);
        return -ENOMEM;
    }
    tx_fifo_ok = true;

    // 5. Поиск BULK-эндпоинтов
    iface_desc = interface->cur_altsetting;
    for (i = 0; i < iface_desc->desc.bNumEndpoints; i++) {
        ep = &iface_desc->endpoint[i].desc;

        pr_info("stm32_usb: EP 0x%02X type %d maxpacket %d\n",
                ep->bEndpointAddress,
                ep->bmAttributes & USB_ENDPOINT_XFERTYPE_MASK,
                ep->wMaxPacketSize);

        if (!dev->bulk_in_addr && usb_endpoint_is_bulk_in(ep)) {
            dev->bulk_in_addr = ep->bEndpointAddress;
            dev->bulk_in_size = ep->wMaxPacketSize;
        }
        if (!dev->bulk_out_addr && usb_endpoint_is_bulk_out(ep)) {
            dev->bulk_out_addr = ep->bEndpointAddress;
            dev->bulk_out_size = ep->wMaxPacketSize;
        }
    }

    if (!dev->bulk_in_addr || !dev->bulk_out_addr) {
        pr_err("stm32_usb: BULK endpoints not found\n");
        kfifo_free(&dev->tx_fifo);
        kfifo_free(&dev->rx_fifo);
        kfree(dev);
        return -ENODEV;
    }

    pr_info("stm32_usb: BULK IN=0x%02X OUT=0x%02X, URB=%d bytes x %d\n",
            dev->bulk_in_addr, dev->bulk_out_addr,
            URB_BUF_SIZE, NUM_RX_URBS);

    usb_set_intfdata(interface, dev);

    //6. Регистрируем символьное устройство
    cdev_init(&dev->cdev, &stm32_fops);
    dev->cdev.owner = THIS_MODULE;
    retval = cdev_add(&dev->cdev, dev_num, 1);
    if (retval) {
        pr_err("stm32_usb: cdev_add failed: %d\n", retval);
        kfifo_free(&dev->tx_fifo);
        kfifo_free(&dev->rx_fifo);
        kfree(dev);
        return retval;
    }
    cdev_ok = true;

    g_dev = dev;
    g_dev_set = true;

    //7. Создаём /dev/stm32_usb
    stm32_device = device_create(stm32_class, NULL, dev_num, NULL, "stm32_usb");
    if (IS_ERR(stm32_device)) {
        retval = PTR_ERR(stm32_device);
        pr_err("stm32_usb: device_create failed: %d\n", retval);
        g_dev = NULL;
        cdev_del(&dev->cdev);
        kfifo_free(&dev->tx_fifo);
        kfifo_free(&dev->rx_fifo);
        kfree(dev);
        return retval;
    }
    device_ok = true;
    pr_info("stm32_usb: /dev/stm32_usb created\n");

    /* ============================================================
     * 8. АЛЛОКАЦИЯ И ЗАПУСК RX URB (ключевой момент для скорости!)
     * ============================================================ */
    for (i = 0; i < NUM_RX_URBS; i++) {
        struct stm32_urb *sur = &dev->rx_urbs[i];

        sur->dev = dev;
        sur->dir = 0;

        /* 8.1. Буфер */
        sur->buffer = kmalloc(URB_BUF_SIZE, GFP_KERNEL);
        if (!sur->buffer) {
            pr_err("stm32_usb: rx buffer %d alloc failed\n", i);
            stm32_probe_cleanup(dev, device_ok, cdev_ok,
                                rx_fifo_ok, tx_fifo_ok, g_dev_set);
            return -ENOMEM;
        }

        //8.2. URB 
        sur->urb = usb_alloc_urb(0, GFP_KERNEL);
        if (!sur->urb) {
            pr_err("stm32_usb: rx urb %d alloc failed\n", i);
            stm32_probe_cleanup(dev, device_ok, cdev_ok,
                                rx_fifo_ok, tx_fifo_ok, g_dev_set);
            return -ENOMEM;
        }

        //8.3. Заполняем и отправляем 
        usb_fill_bulk_urb(sur->urb, dev->udev,
                          usb_rcvbulkpipe(dev->udev, dev->bulk_in_addr),
                          sur->buffer, URB_BUF_SIZE,
                          stm32_rx_callback, sur);

        retval = usb_submit_urb(sur->urb, GFP_KERNEL);
        if (retval) {
            pr_err("stm32_usb: rx submit %d failed: %d\n", i, retval);
            stm32_probe_cleanup(dev, device_ok, cdev_ok,
                                rx_fifo_ok, tx_fifo_ok, g_dev_set);
            return retval;
        }
    }

    // 9. Аллокация TX URB (пока не отправляем)
     for (i = 0; i < NUM_TX_URBS; i++) {
        struct stm32_urb *sur = &dev->tx_urbs[i];

        sur->dev = dev;
        sur->dir = 1;

        /* 9.1. Буфер */
        sur->buffer = kmalloc(URB_BUF_SIZE, GFP_KERNEL);
        if (!sur->buffer) {
            pr_err("stm32_usb: tx buffer %d alloc failed\n", i);
            stm32_probe_cleanup(dev, device_ok, cdev_ok,
                                rx_fifo_ok, tx_fifo_ok, g_dev_set);
            return -ENOMEM;
        }

        // 9.2. URB
        sur->urb = usb_alloc_urb(0, GFP_KERNEL);
        if (!sur->urb) {
            pr_err("stm32_usb: tx urb %d alloc failed\n", i);
            stm32_probe_cleanup(dev, device_ok, cdev_ok,
                                rx_fifo_ok, tx_fifo_ok, g_dev_set);
            return -ENOMEM;
        }
    }

    pr_info("stm32_usb: HS driver ready, %d RX URBs in flight\n", NUM_RX_URBS);
    return 0;
}

// USB DISCONNECT
static void stm32_disconnect(struct usb_interface *interface)
{
    struct stm32_usb_dev *dev = usb_get_intfdata(interface);
    int i;

    pr_info("stm32_usb: Disconnect\n");

    if (!dev)
        return;

    dev->device_present = false;

    // Будим всех, кто ждёт
    wake_up_interruptible(&dev->rx_wait);
    wake_up_interruptible(&dev->tx_wait);

    // Убиваем все URB
    for (i = 0; i < NUM_RX_URBS; i++) {
        struct stm32_urb *sur = &dev->rx_urbs[i];
        if (sur->urb)
            usb_kill_urb(sur->urb);
    }
    for (i = 0; i < NUM_TX_URBS; i++) {
        struct stm32_urb *sur = &dev->tx_urbs[i];
        if (sur->urb)
            usb_kill_urb(sur->urb);
    }

    // Освобождаем память 
    for (i = 0; i < NUM_RX_URBS; i++) {
        struct stm32_urb *sur = &dev->rx_urbs[i];
        if (sur->urb)
            usb_free_urb(sur->urb);
        if (sur->buffer)
            kfree(sur->buffer);
    }
    for (i = 0; i < NUM_TX_URBS; i++) {
        struct stm32_urb *sur = &dev->tx_urbs[i];
        if (sur->urb)
            usb_free_urb(sur->urb);
        if (sur->buffer)
            kfree(sur->buffer);
    }

    kfifo_free(&dev->rx_fifo);
    kfifo_free(&dev->tx_fifo);

    device_destroy(stm32_class, dev_num);
    cdev_del(&dev->cdev);

    usb_set_intfdata(interface, NULL);
    kfree(dev);
    g_dev = NULL;

    pr_info("stm32_usb: Disconnected\n");
}

//ID TABLE / DRIVER
 static struct usb_device_id stm32_table[] = {
    { USB_DEVICE(VENDOR_ID, PRODUCT_ID) },
    {},
};
MODULE_DEVICE_TABLE(usb, stm32_table);

static struct usb_driver stm32_driver = {
    .name       = "stm32_usb",
    .id_table   = stm32_table,
    .probe      = stm32_probe,
    .disconnect = stm32_disconnect,
};

//INIT / EXIT
 static int __init stm32_init(void)
{
    int retval;

    pr_info("stm32_usb: Init (High-Speed driver)\n");

    retval = alloc_chrdev_region(&dev_num, 0, 1, "stm32_usb");
    if (retval)
        return retval;

    stm32_class = class_create("stm32_class");
    if (IS_ERR(stm32_class)) {
        retval = PTR_ERR(stm32_class);
        unregister_chrdev_region(dev_num, 1);
        return retval;
    }

    retval = usb_register(&stm32_driver);
    if (retval) {
        class_destroy(stm32_class);
        unregister_chrdev_region(dev_num, 1);
        return retval;
    }

    pr_info("stm32_usb: Driver registered\n");
    return 0;
}

static void __exit stm32_exit(void)
{
    pr_info("stm32_usb: Exit\n");
    usb_deregister(&stm32_driver);
    class_destroy(stm32_class);
    unregister_chrdev_region(dev_num, 1);
}

module_init(stm32_init);
module_exit(stm32_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("STM32 USB High-Speed driver with multiple URBs");
