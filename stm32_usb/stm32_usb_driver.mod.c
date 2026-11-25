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
	{ 0xd35cce70, "_raw_spin_unlock_irqrestore" },
	{ 0xb02c08f7, "usb_submit_urb" },
	{ 0xba67253, "usb_clear_halt" },
	{ 0xe2c17b5d, "__SCT__might_resched" },
	{ 0xfe487975, "init_wait_entry" },
	{ 0x1000e51, "schedule" },
	{ 0x8c26d495, "prepare_to_wait_event" },
	{ 0x92540fbf, "finish_wait" },
	{ 0xf0fdf6cb, "__stack_chk_fail" },
	{ 0x30a80826, "__kfifo_from_user" },
	{ 0x13d0adf7, "__kfifo_out" },
	{ 0x4578f528, "__kfifo_to_user" },
	{ 0xe3ec2f2b, "alloc_chrdev_region" },
	{ 0x9cc4671d, "class_create" },
	{ 0x2a038964, "usb_register_driver" },
	{ 0x415d02be, "class_destroy" },
	{ 0x6091b333, "unregister_chrdev_region" },
	{ 0x7efa4b56, "usb_deregister" },
	{ 0x482ff4f, "kmalloc_caches" },
	{ 0xc25f21b, "__kmalloc_cache_noprof" },
	{ 0xd9a5ea54, "__init_waitqueue_head" },
	{ 0x139f2189, "__kfifo_alloc" },
	{ 0x161c97f2, "cdev_init" },
	{ 0x5137fb21, "cdev_add" },
	{ 0x545db108, "device_create" },
	{ 0x441d0de9, "__kmalloc_large_noprof" },
	{ 0xf1751808, "usb_alloc_urb" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0x92997ed8, "_printk" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xe2964344, "__wake_up" },
	{ 0x256606d6, "usb_kill_urb" },
	{ 0x9226804d, "usb_free_urb" },
	{ 0x37a0cba, "kfree" },
	{ 0xdb760f52, "__kfifo_free" },
	{ 0x2ac411c7, "device_destroy" },
	{ 0x48928113, "cdev_del" },
	{ 0x34db050b, "_raw_spin_lock_irqsave" },
	{ 0xf23fcb99, "__kfifo_in" },
	{ 0x5002fa32, "module_layout" },
};

MODULE_INFO(depends, "usbcore");

MODULE_ALIAS("usb:v0483p5740d*dc*dsc*dp*ic*isc*ip*in*");
