#include <linux/module.h>
#include <linux/init.h>
#include <linux/fs.h>
#include <linux/device.h>
#include <linux/cdev.h>
#include <linux/slab.h>
#include <linux/uaccess.h>

#define DRIVER_AUTHOR "duong"
#define DRIVER_DESC "Device Static Driver"
#define MEM_SIZE 1024

#define MY_MAJOR 200
#define MY_MINOR 0

dev_t dev_number = 0;
static struct class *device_class;
static struct cdev *cdev;
uint8_t *kernel_buffer;
unsigned open_cnt = 0;

static int driver_open(struct inode *inode, struct file *flip);
static int driver_release(struct inode *inode, struct file *filp);
static ssize_t driver_read(struct file *filp, char __user *user_buf, size_t len, loff_t *off);
static ssize_t driver_write(struct file *filp, const char __user *user_buf, size_t len, loff_t *off);

static struct file_operations fops = {
    .owner = THIS_MODULE,
    .read = driver_read,
    .write = driver_write,
    .open = driver_open,
    .release = driver_release,
};

static int driver_open(struct inode *inode, struct file *flip)
{
  open_cnt++;
  printk(KERN_INFO "lab4.2_dao_quang_duong: Device opened %u times\n", open_cnt);
  return 0;
}

static int driver_release(struct inode *inode, struct file *filp)
{
  printk(KERN_INFO "lab4.2_dao_quang_duong: Device closed\n");
  return 0;
}

static ssize_t driver_read(struct file *filp, char __user *user_buf, size_t len, loff_t *off)
{
  if (*off >= MEM_SIZE)
    return 0;

  if (copy_to_user(user_buf, kernel_buffer, MEM_SIZE))
  {
    printk(KERN_WARNING "lab4.2: Failed to copy to user\n");
    return -EFAULT;
  }

  *off += MEM_SIZE;
  printk(KERN_INFO "lab4.2: Read from device once\n");

  return MEM_SIZE;
}

static ssize_t driver_write(struct file *filp, const char __user *user_buf, size_t len, loff_t *off)
{
  size_t bytes_to_write = min(len, (size_t)MEM_SIZE);
  if (copy_from_user(kernel_buffer, user_buf, bytes_to_write))
  {
    printk(KERN_WARNING "lab4.2_dao_quang_duong: Failed to copy from user\n");
    return -EFAULT;
  }
  printk(KERN_INFO "lab4.2_dao_quang_duong: Written %zu bytes\n", bytes_to_write);
  return bytes_to_write;
}

static int __init char_driver_init(void)
{
  printk(KERN_INFO "[lab4.2_dao_quang_duong] Initializing character device driver\n");

  dev_number = MKDEV(MY_MAJOR, MY_MINOR);
  if (register_chrdev_region(dev_number, 1, "lab4.2_dao_quang_duong") < 0)
  {
    printk(KERN_ERR "lab4.2_dao_quang_duong: Failed to register dev number\n");
    return -1;
  }

  printk(KERN_INFO "lab4.2_dao_quang_duong: Registered with major %d minor %d\n", MAJOR(dev_number), MINOR(dev_number));

  device_class = class_create("Lab04");
  if (IS_ERR(device_class))
  {
    unregister_chrdev_region(dev_number, 1);
    return PTR_ERR(device_class);
  }

  if (device_create(device_class, NULL, dev_number, NULL, "lab4.2_dao_quang_duong") == NULL)
  {
    class_destroy(device_class);
    unregister_chrdev_region(dev_number, 1);
    return -1;
  }

  kernel_buffer = kmalloc(MEM_SIZE, GFP_KERNEL);
  if (!kernel_buffer)
  {
    device_destroy(device_class, dev_number);
    class_destroy(device_class);
    unregister_chrdev_region(dev_number, 1);
    return -ENOMEM;
  }

  cdev = cdev_alloc();
  cdev_init(cdev, &fops);
  if (cdev_add(cdev, dev_number, 1) < 0)
  {
    kfree(kernel_buffer);
    device_destroy(device_class, dev_number);
    class_destroy(device_class);
    unregister_chrdev_region(dev_number, 1);
    return -1;
  }

  printk(KERN_INFO "lab4.2_dao_quang_duong: Character driver loaded\n");
  return 0;
}

static void __exit char_driver_exit(void)
{
  cdev_del(cdev);
  kfree(kernel_buffer);
  device_destroy(device_class, dev_number);
  class_destroy(device_class);
  unregister_chrdev_region(dev_number, 1);
  printk(KERN_INFO "lab4.2_dao_quang_duong: Character driver unloaded\n");
}

module_init(char_driver_init);
module_exit(char_driver_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR(DRIVER_AUTHOR);
MODULE_DESCRIPTION(DRIVER_DESC);
