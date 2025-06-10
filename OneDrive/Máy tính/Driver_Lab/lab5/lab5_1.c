#include <linux/module.h>
#include <linux/fs.h>
#include <linux/cdev.h>
#include <linux/uaccess.h>
#include <linux/device.h>

#define DEVICE_NAME "lab5.1_duong"
#define BUFFER_SIZE 1024

static dev_t dev_num;
static struct cdev my_cdev;
static struct class *my_class;
static char kernel_buffer[BUFFER_SIZE];
static size_t buffer_len;

// Hàm chuyển số hệ 10 sang hệ 2 (nhị phân)
static void dec_to_bin(long decimal, char *output, size_t size)
{
  char temp[65];
  int i = 0;
  if (decimal == 0)
  {
    snprintf(output, size, "0");
    return;
  }
  while (decimal && i < size - 1)
  {
    temp[i++] = (decimal & 1) ? '1' : '0';
    decimal >>= 1;
  }
  temp[i] = '\0';
  // Đảo ngược chuỗi
  int j;
  for (j = 0; j < i; j++)
  {
    output[j] = temp[i - 1 - j];
  }
  output[i] = '\0';
}

static int device_open(struct inode *inode, struct file *file)
{
  printk(KERN_INFO "%s: Device opened\n", DEVICE_NAME);
  return 0;
}

static int device_release(struct inode *inode, struct file *file)
{
  printk(KERN_INFO "%s: Device released\n", DEVICE_NAME);
  return 0;
}

static ssize_t device_read(struct file *file, char __user *buffer, size_t len, loff_t *offset)
{
  size_t to_read;

  if (*offset >= buffer_len || buffer_len == 0)
  {
    printk(KERN_INFO "%s: No data to read or offset beyond buffer\n", DEVICE_NAME);
    return 0;
  }

  to_read = min(len, buffer_len - (size_t)(*offset));
  if (copy_to_user(buffer, kernel_buffer + *offset, to_read))
  {
    printk(KERN_ERR "%s: Failed to copy to user\n", DEVICE_NAME);
    return -EFAULT;
  }

  *offset += to_read;
  printk(KERN_INFO "%s: Read %zu bytes, offset=%lld\n", DEVICE_NAME, to_read, *offset);
  return to_read;
}

static ssize_t device_write(struct file *file, const char __user *buffer, size_t len, loff_t *offset)
{
  char input[256];
  long decimal;
  char binary[65];

  if (len > sizeof(input) - 1)
  {
    printk(KERN_ERR "%s: Input too long\n", DEVICE_NAME);
    return -EINVAL;
  }

  if (copy_from_user(input, buffer, len))
  {
    printk(KERN_ERR "%s: Failed to copy from user\n", DEVICE_NAME);
    return -EFAULT;
  }
  input[len] = '\0';

  if (kstrtol(input, 10, &decimal) < 0)
  {
    printk(KERN_ERR "%s: Invalid decimal number\n", DEVICE_NAME);
    return -EINVAL;
  }

  dec_to_bin(decimal, binary, sizeof(binary));
  buffer_len = snprintf(kernel_buffer, BUFFER_SIZE,
                        "Decimal: %ld\nBinary: %s\nOctal: %lo\nHex: %lx\n",
                        decimal, binary, decimal, decimal);
  *offset = 0;
  printk(KERN_INFO "%s: Wrote %zu bytes, buffer_len=%zu\n", DEVICE_NAME, len, buffer_len);
  return len;
}

static loff_t device_llseek(struct file *file, loff_t offset, int whence)
{
  loff_t new_offset;
  switch (whence)
  {
  case SEEK_SET:
    new_offset = offset;
    break;
  case SEEK_CUR:
    new_offset = file->f_pos + offset;
    break;
  case SEEK_END:
    new_offset = buffer_len + offset;
    break;
  default:
    return -EINVAL;
  }
  if (new_offset < 0 || new_offset > buffer_len)
    return -EINVAL;
  file->f_pos = new_offset;
  printk(KERN_INFO "%s: Seek to offset=%lld\n", DEVICE_NAME, new_offset);
  return new_offset;
}

static struct file_operations fops = {
    .open = device_open,
    .release = device_release,
    .read = device_read,
    .write = device_write,
    .llseek = device_llseek,
};

static int __init lab51_init(void)
{
  if (alloc_chrdev_region(&dev_num, 0, 1, DEVICE_NAME) < 0)
  {
    printk(KERN_ERR "%s: Failed to allocate device number\n", DEVICE_NAME);
    return -1;
  }

  cdev_init(&my_cdev, &fops);
  if (cdev_add(&my_cdev, dev_num, 1) < 0)
  {
    unregister_chrdev_region(dev_num, 1);
    printk(KERN_ERR "%s: Failed to add cdev\n", DEVICE_NAME);
    return -1;
  }

  my_class = class_create(DEVICE_NAME);
  if (IS_ERR(my_class))
  {
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_num, 1);
    printk(KERN_ERR "%s: Failed to create class\n", DEVICE_NAME);
    return PTR_ERR(my_class);
  }

  if (!device_create(my_class, NULL, dev_num, NULL, DEVICE_NAME))
  {
    class_destroy(my_class);
    cdev_del(&my_cdev);
    unregister_chrdev_region(dev_num, 1);
    printk(KERN_ERR "%s: Failed to create device\n", DEVICE_NAME);
    return -1;
  }

  buffer_len = 0;
  printk(KERN_INFO "%s: Initialized with Major %d\n", DEVICE_NAME, MAJOR(dev_num));
  return 0;
}

static void __exit lab51_exit(void)
{
  device_destroy(my_class, dev_num);
  class_destroy(my_class);
  cdev_del(&my_cdev);
  unregister_chrdev_region(dev_num, 1);
  printk(KERN_INFO "%s: Exited\n", DEVICE_NAME);
}

module_init(lab51_init);
module_exit(lab51_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Pham Hong Minh");
MODULE_DESCRIPTION("Dynamic Character Driver for Number Conversion");
