#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/init.h>

static int __init monitor_init(void) {
    printk(KERN_INFO "[container_monitor] Module loaded. Monitoring active.\n");
    return 0;
}

static void __exit monitor_exit(void) {
    printk(KERN_INFO "[container_monitor] Module unloaded.\n");
}

module_init(monitor_init);
module_exit(monitor_exit);
MODULE_LICENSE("GPL");