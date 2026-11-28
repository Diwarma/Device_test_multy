// SPDX-License-Identifier: GPL-2.0
/* STM32 USB Bulk driver: asynchronous RX/TX, coherent DMA buffers. */
#include <linux/module.h>
#include <linux/usb.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/device.h>
#include <linux/slab.h>
#include <linux/uaccess.h>
#include <linux/kfifo.h>
#include <linux/poll.h>
#include <linux/mutex.h>
#include <linux/spinlock.h>
#include <linux/kref.h>
#include <linux/version.h>

#define VENDOR_ID 0x0483
#define PRODUCT_ID 0x5740
#define NUM_RX_URBS 16
#define NUM_TX_URBS 16
#define RX_URB_BUF_SIZE 16384
#define TX_URB_BUF_SIZE 16384
#define RX_FIFO_SIZE (1024 * 1024)

struct stm32_dev;
struct stm32_slot {
    struct urb *urb;
    u8 *buf;
    dma_addr_t dma;
    struct stm32_dev *dev;
    bool busy;
};
struct stm32_dev {
    struct usb_device *udev;
    struct kref ref;
    spinlock_t lock; /* состояние, отправка URB, производитель RX FIFO */
    struct mutex read_lock, write_lock;
    wait_queue_head_t rx_wait, tx_wait;
    struct kfifo rx_fifo;
    struct stm32_slot rx[NUM_RX_URBS], tx[NUM_TX_URBS];
    unsigned int tx_pending;
    int error; /* первая ошибка потока; восстановление через переподключение */
    bool present;
    u8 in_ep, out_ep;
};
static DEFINE_MUTEX(reg_lock);
static struct stm32_dev *active;
static dev_t dev_num;
static struct cdev stm32_cdev;
static struct class *stm32_class;

static void wake_all(struct stm32_dev *d)
{
    wake_up_interruptible(&d->rx_wait);
    wake_up_interruptible(&d->tx_wait);
}
static void fail_locked(struct stm32_dev *d, int err)
{
    if (!d->error)
        WRITE_ONCE(d->error, err < 0 ? err : -EIO);
}
static int state_error(struct stm32_dev *d)
{
    if (!READ_ONCE(d->present))
        return -ENODEV;
    return READ_ONCE(d->error);
}
static void rx_complete(struct urb *urb)
{
    struct stm32_slot *s = urb->context;
    struct stm32_dev *d = s->dev;
    unsigned long flags;
    int ret;

    spin_lock_irqsave(&d->lock, flags);
    if (!d->present || d->error)
        goto out;
    if (urb->status) {
        fail_locked(d, urb->status);
        goto out;
    }
    if (urb->actual_length > kfifo_avail(&d->rx_fifo)) {
        fail_locked(d, -EOVERFLOW);
        goto out;
    }
    if (urb->actual_length)
        kfifo_in(&d->rx_fifo, s->buf, urb->actual_length);
    ret = usb_submit_urb(urb, GFP_ATOMIC);
    if (ret)
        fail_locked(d, ret);
out:
    spin_unlock_irqrestore(&d->lock, flags);
    wake_all(d);
}
static void tx_complete(struct urb *urb)
{
    struct stm32_slot *s = urb->context;
    struct stm32_dev *d = s->dev;
    unsigned long flags;

    spin_lock_irqsave(&d->lock, flags);
    if (d->present && (urb->status ||
        urb->actual_length != urb->transfer_buffer_length))
        fail_locked(d, urb->status ? urb->status : -EIO);
    s->busy = false;
    d->tx_pending--;
    spin_unlock_irqrestore(&d->lock, flags);
    wake_all(d);
}
static void free_slot(struct stm32_dev *d, struct stm32_slot *s, size_t size)
{
    usb_free_urb(s->urb);
    if (s->buf)
        usb_free_coherent(d->udev, size, s->buf, s->dma);
}
static void destroy_dev(struct kref *ref)
{
    struct stm32_dev *d = container_of(ref, struct stm32_dev, ref);
    int i;
    for (i = 0; i < NUM_RX_URBS; i++)
        free_slot(d, &d->rx[i], RX_URB_BUF_SIZE);
    for (i = 0; i < NUM_TX_URBS; i++)
        free_slot(d, &d->tx[i], TX_URB_BUF_SIZE);
    kfifo_free(&d->rx_fifo);
    usb_put_dev(d->udev);
    kfree(d);
}
static void stop_dev(struct stm32_dev *d)
{
    unsigned long flags;
    int i;
    spin_lock_irqsave(&d->lock, flags);
    WRITE_ONCE(d->present, false);
    spin_unlock_irqrestore(&d->lock, flags);
    wake_all(d);
    for (i = 0; i < NUM_RX_URBS; i++)
        if (d->rx[i].urb)
            usb_kill_urb(d->rx[i].urb);
    for (i = 0; i < NUM_TX_URBS; i++)
        if (d->tx[i].urb)
            usb_kill_urb(d->tx[i].urb);
}
static int alloc_slot(struct stm32_dev *d, struct stm32_slot *s, bool rx)
{
    size_t size = rx ? RX_URB_BUF_SIZE : TX_URB_BUF_SIZE;
    s->dev = d;
    s->urb = usb_alloc_urb(0, GFP_KERNEL);
    if (!s->urb)
        return -ENOMEM;
    s->buf = usb_alloc_coherent(d->udev, size, GFP_KERNEL, &s->dma);
    if (!s->buf)
        return -ENOMEM;
    usb_fill_bulk_urb(s->urb, d->udev,
        rx ? usb_rcvbulkpipe(d->udev, d->in_ep) :
             usb_sndbulkpipe(d->udev, d->out_ep),
        s->buf, size, rx ? rx_complete : tx_complete, s);
    s->urb->transfer_dma = s->dma;
    s->urb->transfer_flags |= URB_NO_TRANSFER_DMA_MAP;
    return 0;
}
static int stm32_open(struct inode *inode, struct file *file)
{
    int ret = -ENODEV;
    mutex_lock(&reg_lock);
    if (active && READ_ONCE(active->present)) {
        kref_get(&active->ref);
        file->private_data = active;
        nonseekable_open(inode, file);
        ret = 0;
    }
    mutex_unlock(&reg_lock);
    return ret;
}
static int stm32_release(struct inode *inode, struct file *file)
{
    struct stm32_dev *d = file->private_data;
    kref_put(&d->ref, destroy_dev);
    return 0;
}
static ssize_t stm32_read(struct file *file, char __user *buf,
                          size_t count, loff_t *pos)
{
    struct stm32_dev *d = file->private_data;
    unsigned int copied = 0;
    int ret;
    if (!count)
        return 0;
    if (file->f_flags & O_NONBLOCK) {
        if (!mutex_trylock(&d->read_lock))
            return -EAGAIN;
    } else if (mutex_lock_interruptible(&d->read_lock))
        return -ERESTARTSYS;
    for (;;) {
        ret = state_error(d);
        if (ret)
            break;
        if (!kfifo_is_empty(&d->rx_fifo)) {
            /* Один читатель и один сериализованный производитель FIFO. */
            ret = kfifo_to_user(&d->rx_fifo, buf,
                                min_t(size_t, count, RX_FIFO_SIZE), &copied);
            break;
        }
        if (file->f_flags & O_NONBLOCK) {
            ret = -EAGAIN;
            break;
        }
        ret = wait_event_interruptible(d->rx_wait,
            state_error(d) || !kfifo_is_empty(&d->rx_fifo));
        if (ret)
            break;
    }
    mutex_unlock(&d->read_lock);
    return copied ? (ssize_t)copied : ret;
}
/* Прямая запись в свободный DMA-буфер: TX FIFO больше не нужен.
 * write_lock сохраняет порядок отправки; callback освобождает слот.
 */
static ssize_t stm32_write(struct file *file, const char __user *buf,
                           size_t count, loff_t *pos)
{
    struct stm32_dev *d = file->private_data;
    size_t done = 0, len;
    struct stm32_slot *s;
    unsigned long flags;
    int i, ret = 0;
    if (!count)
        return 0;
    if (file->f_flags & O_NONBLOCK) {
        if (!mutex_trylock(&d->write_lock))
            return -EAGAIN;
    } else if (mutex_lock_interruptible(&d->write_lock))
        return -ERESTARTSYS;
    while (done < count) {
        spin_lock_irqsave(&d->lock, flags);
        ret = state_error(d);
        s = NULL;
        if (!ret)
            for (i = 0; i < NUM_TX_URBS; i++)
                if (!d->tx[i].busy) {
                    s = &d->tx[i];
                    s->busy = true;
                    break;
                }
        spin_unlock_irqrestore(&d->lock, flags);
        if (ret)
            break;
        if (!s) {
            if (done || (file->f_flags & O_NONBLOCK)) {
                ret = -EAGAIN;
                break;
            }
            ret = wait_event_interruptible(d->tx_wait, state_error(d) ||
                        READ_ONCE(d->tx_pending) < NUM_TX_URBS);
            if (ret)
                break;
            continue;
        }
        len = min_t(size_t, count - done, TX_URB_BUF_SIZE);
        if (copy_from_user(s->buf, buf + done, len)) {
            spin_lock_irqsave(&d->lock, flags);
            s->busy = false;
            spin_unlock_irqrestore(&d->lock, flags);
            ret = -EFAULT;
            break;
        }
        spin_lock_irqsave(&d->lock, flags);
        ret = state_error(d);
        if (!ret) {
            s->urb->transfer_buffer_length = len;
            d->tx_pending++;
            ret = usb_submit_urb(s->urb, GFP_ATOMIC);
            if (ret) {
                d->tx_pending--;
                fail_locked(d, ret);
            }
        }
        if (ret)
            s->busy = false;
        spin_unlock_irqrestore(&d->lock, flags);
        if (ret)
            break;
        done += len;
    }
    mutex_unlock(&d->write_lock);
    wake_all(d);
    return done ? (ssize_t)done : ret;
}
static int stm32_fsync(struct file *file, loff_t start, loff_t end, int datasync)
{
    struct stm32_dev *d = file->private_data;
    int ret;
    if (mutex_lock_interruptible(&d->write_lock))
        return -ERESTARTSYS;
    ret = wait_event_interruptible(d->tx_wait, state_error(d) ||
                                  !READ_ONCE(d->tx_pending));
    if (!ret)
        ret = state_error(d);
    mutex_unlock(&d->write_lock);
    wake_up_interruptible(&d->tx_wait);
    return ret;
}
static __poll_t stm32_poll(struct file *file, poll_table *wait)
{
    struct stm32_dev *d = file->private_data;
    __poll_t mask = 0;
    poll_wait(file, &d->rx_wait, wait);
    poll_wait(file, &d->tx_wait, wait);
    if (!READ_ONCE(d->present))
        return EPOLLERR | EPOLLHUP;
    if (READ_ONCE(d->error))
        return EPOLLERR;
    if (!kfifo_is_empty(&d->rx_fifo))
        mask |= EPOLLIN | EPOLLRDNORM;
    if (READ_ONCE(d->tx_pending) < NUM_TX_URBS)
        mask |= EPOLLOUT | EPOLLWRNORM;
    return mask;
}
static const struct file_operations stm32_fops = {
    .owner = THIS_MODULE, .open = stm32_open, .release = stm32_release,
    .read = stm32_read, .write = stm32_write, .poll = stm32_poll,
    .fsync = stm32_fsync,
};
static int stm32_probe(struct usb_interface *intf, const struct usb_device_id *id)
{
    struct stm32_dev *d;
    struct usb_host_interface *alt = intf->cur_altsetting;
    struct usb_endpoint_descriptor *ep;
    struct device *node;
    unsigned long flags;
    int i, ret;
    if (alt->desc.bInterfaceNumber != 1)
        return -ENODEV;
    d = kzalloc(sizeof(*d), GFP_KERNEL);
    if (!d)
        return -ENOMEM;
    kref_init(&d->ref);
    d->udev = usb_get_dev(interface_to_usbdev(intf));
    spin_lock_init(&d->lock);
    mutex_init(&d->read_lock);
    mutex_init(&d->write_lock);
    init_waitqueue_head(&d->rx_wait);
    init_waitqueue_head(&d->tx_wait);
    for (i = 0; i < alt->desc.bNumEndpoints; i++) {
        ep = &alt->endpoint[i].desc;
        if (!d->in_ep && usb_endpoint_is_bulk_in(ep))
            d->in_ep = ep->bEndpointAddress;
        if (!d->out_ep && usb_endpoint_is_bulk_out(ep))
            d->out_ep = ep->bEndpointAddress;
    }
    ret = -ENODEV;
    if (!d->in_ep || !d->out_ep)
        goto fail;
    ret = kfifo_alloc(&d->rx_fifo, RX_FIFO_SIZE, GFP_KERNEL);
    if (ret)
        goto fail;
    for (i = 0; i < NUM_RX_URBS; i++) {
        ret = alloc_slot(d, &d->rx[i], true);
        if (ret)
            goto fail;
    }
    for (i = 0; i < NUM_TX_URBS; i++) {
        ret = alloc_slot(d, &d->tx[i], false);
        if (ret)
            goto fail;
    }
    mutex_lock(&reg_lock);
    if (active) {
        ret = -EBUSY;
        goto unlock_fail;
    }
    spin_lock_irqsave(&d->lock, flags);
    WRITE_ONCE(d->present, true);
    for (i = 0; i < NUM_RX_URBS; i++) {
        ret = usb_submit_urb(d->rx[i].urb, GFP_ATOMIC);
        if (ret)
            break;
    }
    spin_unlock_irqrestore(&d->lock, flags);
    if (ret)
        goto unlock_fail;
    node = device_create(stm32_class, &intf->dev, dev_num, NULL, "stm32_usb");
    if (IS_ERR(node)) {
        ret = PTR_ERR(node);
        goto unlock_fail;
    }
    usb_set_intfdata(intf, d);
    active = d;
    mutex_unlock(&reg_lock);
    dev_info(&intf->dev, "stm32_usb ready: RX %d x %d, TX %d x %d\n",
             NUM_RX_URBS, RX_URB_BUF_SIZE, NUM_TX_URBS, TX_URB_BUF_SIZE);
    return 0;
unlock_fail:
    mutex_unlock(&reg_lock);
fail:
    stop_dev(d);
    kref_put(&d->ref, destroy_dev);
    return ret;
}
static void stm32_disconnect(struct usb_interface *intf)
{
    struct stm32_dev *d = usb_get_intfdata(intf);
    if (!d)
        return;
    mutex_lock(&reg_lock);
    usb_set_intfdata(intf, NULL);
    active = NULL;
    device_destroy(stm32_class, dev_num);
    stop_dev(d);
    mutex_unlock(&reg_lock);
    kref_put(&d->ref, destroy_dev);
}
static const struct usb_device_id stm32_table[] = {
    { USB_DEVICE(VENDOR_ID, PRODUCT_ID) }, { }
};
MODULE_DEVICE_TABLE(usb, stm32_table);
static struct usb_driver stm32_driver = {
    .name = "stm32_usb", .id_table = stm32_table,
    .probe = stm32_probe, .disconnect = stm32_disconnect,
};
static int __init stm32_init(void)
{
    int ret = alloc_chrdev_region(&dev_num, 0, 1, "stm32_usb");
    if (ret)
        return ret;
#if LINUX_VERSION_CODE >= KERNEL_VERSION(6, 4, 0)
    stm32_class = class_create("stm32_class");
#else
    stm32_class = class_create(THIS_MODULE, "stm32_class");
#endif
    if (IS_ERR(stm32_class)) {
        ret = PTR_ERR(stm32_class);
        goto unregister;
    }
    cdev_init(&stm32_cdev, &stm32_fops);
    stm32_cdev.owner = THIS_MODULE;
    ret = cdev_add(&stm32_cdev, dev_num, 1);
    if (ret)
        goto destroy_class;
    ret = usb_register(&stm32_driver);
    if (!ret)
        return 0;
    cdev_del(&stm32_cdev);
destroy_class:
    class_destroy(stm32_class);
unregister:
    unregister_chrdev_region(dev_num, 1);
    return ret;
}
static void __exit stm32_exit(void)
{
    usb_deregister(&stm32_driver);
    cdev_del(&stm32_cdev);
    class_destroy(stm32_class);
    unregister_chrdev_region(dev_num, 1);
}
module_init(stm32_init);
module_exit(stm32_exit);
MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("STM32 asynchronous USB Bulk driver");
