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
	{ 0xe2c17b5d, "__SCT__might_resched" },
	{ 0x3213f038, "mutex_unlock" },
	{ 0xe2964344, "__wake_up" },
	{ 0xfe487975, "init_wait_entry" },
	{ 0x1000e51, "schedule" },
	{ 0x8c26d495, "prepare_to_wait_event" },
	{ 0x92540fbf, "finish_wait" },
	{ 0xf0fdf6cb, "__stack_chk_fail" },
	{ 0x34db050b, "_raw_spin_lock_irqsave" },
	{ 0xd35cce70, "_raw_spin_unlock_irqrestore" },
	{ 0xbb9ed3bf, "mutex_trylock" },
	{ 0x88db9f48, "__check_object_size" },
	{ 0x13c49cc2, "_copy_from_user" },
	{ 0x85bcefe5, "usb_submit_urb" },
	{ 0x4578f528, "__kfifo_to_user" },
	{ 0x8a9d50d6, "usb_deregister" },
	{ 0x4dfa8d4b, "mutex_lock" },
	{ 0xb5d4acf6, "nonseekable_open" },
	{ 0x296695f, "refcount_warn_saturate" },
	{ 0xf09f7c63, "usb_free_urb" },
	{ 0xaae0c2b, "usb_free_coherent" },
	{ 0xdb760f52, "__kfifo_free" },
	{ 0xe9e9ab9f, "usb_put_dev" },
	{ 0x37a0cba, "kfree" },
	{ 0x65487097, "__x86_indirect_thunk_rax" },
	{ 0x48ab5b8b, "usb_kill_urb" },
	{ 0x471649bf, "device_destroy" },
	{ 0xf9218641, "kmalloc_caches" },
	{ 0xbec2158c, "__kmalloc_cache_noprof" },
	{ 0x59d5bc42, "usb_get_dev" },
	{ 0xcefb0c9f, "__mutex_init" },
	{ 0xd9a5ea54, "__init_waitqueue_head" },
	{ 0x139f2189, "__kfifo_alloc" },
	{ 0x99988ad5, "device_create" },
	{ 0x62a7dcee, "_dev_info" },
	{ 0xf23fcb99, "__kfifo_in" },
	{ 0xbdfb6dbb, "__fentry__" },
	{ 0xe3ec2f2b, "alloc_chrdev_region" },
	{ 0xb8afe8af, "class_create" },
	{ 0xf2482bb2, "cdev_init" },
	{ 0x345951c1, "cdev_add" },
	{ 0x72b1660c, "usb_register_driver" },
	{ 0xb3072726, "cdev_del" },
	{ 0xf52f9b1a, "class_destroy" },
	{ 0x6091b333, "unregister_chrdev_region" },
	{ 0x5b8239ca, "__x86_return_thunk" },
	{ 0xf4973965, "usb_alloc_urb" },
	{ 0xcddae4ce, "usb_alloc_coherent" },
	{ 0x89940875, "mutex_lock_interruptible" },
	{ 0x2f9b2b9a, "module_layout" },
};

MODULE_INFO(depends, "usbcore");

MODULE_ALIAS("usb:v0483p5740d*dc*dsc*dp*ic*isc*ip*in*");
