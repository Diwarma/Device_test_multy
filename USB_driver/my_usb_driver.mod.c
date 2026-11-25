#include <linux/module.h>
#include <linux/export-internal.h>
#include <linux/compiler.h>

MODULE_INFO(name, KBUILD_MODNAME);

__visible struct module __this_module
__section(".gnu.linkonce.this_module") = {
	.name = KBUILD_MODNAME,
	.init = init_module,
#ifdef CONFIG_MODULE_UNLOAD
	.exit = cleanup_module,
#endif
	.arch = MODULE_ARCH_INIT,
};



static const struct modversion_info ____versions[]
__used __section("__versions") = {
	{ 0x48928113, "cdev_del" },
	{ 0x6091b333, "unregister_chrdev_region" },
	{ 0x545db108, "device_create" },
	{ 0x415d02be, "class_destroy" },
	{ 0x2a038964, "usb_register_driver" },
	{ 0x2ac411c7, "device_destroy" },
	{ 0x52c5c991, "__kmalloc_noprof" },
	{ 0x88db9f48, "__check_object_size" },
	{ 0x13c49cc2, "_copy_from_user" },
	{ 0x78f5d582, "usb_bulk_msg" },
	{ 0x37a0cba, "kfree" },
	{ 0xf0fdf6cb, "__stack_chk_fail" },
	{ 0x6b10bee1, "_copy_to_user" },
	{ 0x7efa4b56, "usb_deregister" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x92997ed8, "_printk" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xe3ec2f2b, "alloc_chrdev_region" },
	{ 0x161c97f2, "cdev_init" },
	{ 0x5137fb21, "cdev_add" },
	{ 0x9cc4671d, "class_create" },
	{ 0x5002fa32, "module_layout" },
};

MODULE_INFO(depends, "usbcore");

MODULE_ALIAS("usb:v0483p5740d*dc*dsc*dp*ic*isc*ip*in*");
