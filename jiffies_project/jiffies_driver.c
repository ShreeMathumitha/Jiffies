#include <linux/module.h>
#include <linux/kernel.h>
#include <linux/fs.h>
#include <linux/uaccess.h>
#include <linux/jiffies.h>

#define DEVICE_NAME "jiffies_dev"

static int major;
static unsigned long start_jiffies;

static ssize_t driver_read(struct file *file,
                           char __user *buffer,
                           size_t len,
                           loff_t *offset)
{
    char msg[100];
    int msg_len;
    unsigned long elapsed;

    elapsed = jiffies - start_jiffies;

    msg_len = snprintf(msg, sizeof(msg),
                       "Elapsed Jiffies: %lu\nElapsed Seconds: %lu\n",
                       elapsed,
                       elapsed / HZ);

    if (*offset >= msg_len)
        return 0;

    if (len > msg_len - *offset)
        len = msg_len - *offset;

    if (copy_to_user(buffer, msg + *offset, len))
        return -EFAULT;

    *offset += len;

    return len;
}

static struct file_operations fops =
{
    .owner = THIS_MODULE,
    .read = driver_read,
};

static int __init jiffies_init(void)
{
    start_jiffies = jiffies;

  major = register_chrdev(0, DEVICE_NAME, &fops);

if (major < 0)
{
    printk(KERN_ALERT "Register failed\n");
    return major;
}

    printk(KERN_INFO "Jiffies Driver Loaded\n");
    printk(KERN_INFO "Major Number = %d\n", major);
    printk(KERN_INFO "Start Jiffies = %lu\n", start_jiffies);

    return 0;
}

static void __exit jiffies_exit(void)
{
    unregister_chrdev(major, DEVICE_NAME);

    printk(KERN_INFO "Jiffies Driver Removed\n");
}

module_init(jiffies_init);
module_exit(jiffies_exit);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("OpenAI");
MODULE_DESCRIPTION("Jiffies Driver");
