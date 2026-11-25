#include <linux/module.h>
#include <linux/init.h>
#include <linux/usb.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Your Name");
MODULE_DESCRIPTION("STM32 USB HS driver with echo");

#define VENDOR_ID  0x0483
#define PRODUCT_ID 0x5740
#define EP_IN      0x81   /* BULK IN  */
#define EP_OUT     0x01   /* BULK OUT */
#define BUF_SIZE   4096

static dev_t dev_num;
static struct cdev my_cdev;
static struct class *my_class;
static struct device *my_device;

static struct usb_device *stm32_dev = NULL;
static struct usb_interface *stm32_intf = NULL;

static int my_open(struct inode *inode, struct file *file) {
    printk("stm32_drv - Open\n");
    if (!stm32_dev) {
        printk("stm32_drv - Device not connected\n");
        return -ENODEV;
    }
    return 0;
}

static int my_release(struct inode *inode, struct file *file) {
    printk("stm32_drv - Release\n");
    return 0;
}

static ssize_t my_read(struct file *file, char __user *user_buffer,
                       size_t count, loff_t *offs) {
    int status, transferred;
    size_t to_copy;
    u8 *buf;

    if (!stm32_dev)
        return -ENODEV;

    if (count > BUF_SIZE)
        count = BUF_SIZE;

    buf = kmalloc(count, GFP_KERNEL);
    if (!buf)
        return -ENOMEM;

    status = usb_bulk_msg(stm32_dev,
                          usb_rcvbulkpipe(stm32_dev, EP_IN),
                          buf, count, &transferred, 1000);
    if (status < 0) {
        printk("stm32_drv - Read error: %d\n", status);
        kfree(buf);
        return status;
    }

    to_copy = min((size_t)transferred, count);
    if (copy_to_user(user_buffer, buf, to_copy)) {
        kfree(buf);
        return -EFAULT;
    }

    printk("stm32_drv - Read %d bytes\n", transferred);
    kfree(buf);
    return to_copy;
}

static ssize_t my_write(struct file *file, const char __user *user_buffer,
                        size_t count, loff_t *offs) {
    int status, transferred;
    size_t to_copy;
    u8 *buf;

    if (!stm32_dev)
        return -ENODEV;

    if (count > BUF_SIZE)
        count = BUF_SIZE;

    buf = kmalloc(count, GFP_KERNEL);
    if (!buf)
        return -ENOMEM;

    to_copy = min(count, (size_t)BUF_SIZE);
    if (copy_from_user(buf, user_buffer, to_copy)) {
        kfree(buf);
        return -EFAULT;
    }

    status = usb_bulk_msg(stm32_dev,
                          usb_sndbulkpipe(stm32_dev, EP_OUT),
                          buf, to_copy, &transferred, 1000);
    if (status < 0) {
        printk("stm32_drv - Write error: %d\n", status);
        kfree(buf);
        return status;
    }

    printk("stm32_drv - Wrote %d bytes\n", transferred);
    kfree(buf);
    return transferred;
}

static struct file_operations fops = {
    .owner   = THIS_MODULE,
    .open    = my_open,
    .release = my_release,
    .read    = my_read,
    .write   = my_write,
};

static int my_usb_probe(struct usb_interface *intf,
                        const struct usb_device_id *id) {
    struct usb_host_interface *iface_desc = intf->cur_altsetting;
    
    /* Захватываем только интерфейс с BULK-эндпоинтами (If 2) */
    if (iface_desc->desc.bInterfaceNumber != 1) {
        printk("stm32_drv - Skipping interface %d\n",
               iface_desc->desc.bInterfaceNumber);
        return -ENODEV;
    }
    
    printk("stm32_drv - Probe Function (interface %d)\n",
           iface_desc->desc.bInterfaceNumber);
    
    stm32_intf = intf;
    stm32_dev = interface_to_usbdev(intf);
    
    printk("stm32_drv - Interface has %d endpoints\n",
           iface_desc->desc.bNumEndpoints);
    
    for (int i = 0; i < iface_desc->desc.bNumEndpoints; i++) {
        struct usb_endpoint_descriptor *ep = &iface_desc->endpoint[i].desc;
        printk("stm32_drv - EP 0x%02x, type %d, maxpacket %d\n",
               ep->bEndpointAddress,
               ep->bmAttributes & USB_ENDPOINT_XFERTYPE_MASK,
               ep->wMaxPacketSize);
    }
    
    return 0;
}

static void my_usb_disconnect(struct usb_interface *intf) {
    printk("stm32_drv - Disconnect Function\n");
    stm32_dev = NULL;
    stm32_intf = NULL;
}

static struct usb_device_id usb_dev_table[] = {
    { USB_DEVICE(VENDOR_ID, PRODUCT_ID) },
    {},
};
MODULE_DEVICE_TABLE(usb, usb_dev_table);

static struct usb_driver my_usb_driver = {
    .name       = "stm32_drv",
    .id_table   = usb_dev_table,
    .probe      = my_usb_probe,
    .disconnect = my_usb_disconnect,
};

static int __init my_init(void) {
    int result;

    printk("stm32_drv - Init Function\n");

    result = alloc_chrdev_region(&dev_num, 0, 1, "stm32_drv");
    if (result < 0) {
        printk("stm32_drv - Failed to alloc chrdev\n");
        return result;
    }

    cdev_init(&my_cdev, &fops);
    my_cdev.owner = THIS_MODULE;
    result = cdev_add(&my_cdev, dev_num, 1);
    if (result < 0) {
        unregister_chrdev_region(dev_num, 1);
        return result;
    }

    my_class = class_create("stm32_my_class");
    if (IS_ERR(my_class)) {
        cdev_del(&my_cdev);
        unregister_chrdev_region(dev_num, 1);
        return PTR_ERR(my_class);
    }

    my_device = device_create(my_class, NULL, dev_num, NULL, "stm32_usb");
    if (IS_ERR(my_device)) {
        class_destroy(my_class);
        cdev_del(&my_cdev);
        unregister_chrdev_region(dev_num, 1);
        return PTR_ERR(my_device);
    }

    result = usb_register(&my_usb_driver);
    if (result) {
        printk("stm32_drv - USB register failed: %d\n", result);
        device_destroy(my_class, dev_num);
        class_destroy(my_class);
        cdev_del(&my_cdev);
        unregister_chrdev_region(dev_num, 1);
        return result;
    }

    printk("stm32_drv - Initialized. Device: /dev/stm32_usb\n");
    return 0;
}

static void __exit my_exit(void) {
    printk("stm32_drv - Exit Function\n");

    usb_deregister(&my_usb_driver);
    device_destroy(my_class, dev_num);
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_num, 1);
}

module_init(my_init);
module_exit(my_exit);