#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>

#include "mpu6050.h"

static int mpu6050_dev_open(struct inode* inode, struct file* file){

    return 0;
}

static int mpu6050_dev_release(struct inode* inode, struct file* file){

    return 0;
}

static const struct file_operations mpu6050_fops={
    .owner = THIS_MODULE,
    .open = mpu6050_dev_open,
    .release = mpu6050_dev_release,
    // .read = ,
    // .write = ,
};

int mpu6050_dev_init(struct mpu6050_data *data){
    int ret;
    dev_t mpu6050_device_number = data->mpu6050_device_number;
    struct cdev mpu6050_char_device = data->mpu6050_char_device;
    struct class *mpu6050_class = data->mpu6050_class;
    struct device *mpu6050_devic = data->mpu6050_device;

    ret = alloc_chardev_region(&mpu6050_device_number, 0, 1, "mpu6050chardev");
    if (ret < 0){
        printk(KERN_ERR "Failed to alloc device number for mpu6050.\n");
        return ret;
    }

    // Bind device with file operations
    cdev_init(&mpu6050_char_device, &mpu6050_fops);
    mpu6050_char_device.owner = THIS_MODULE;

    // Add device
    ret = cdev_add(&mpu6050_char_device, mpu6050_device_number, 1);
    if (ret < 0){
        printk(KERN_ERR "Failed to add mpu6050 character device.\n");
        unregister_chardev_region(mpu6050_device_number, 1);
        return ret;
    }

    // Create class
    mpu6050_class = class_create("mpu6050");
    if (IS_ERR(mpu6050_class)){
        printk(KERN_ERR "Failed to create mpu6050 class.\n");
        cdev_del(&mpu6050_char_device);
        unregister_chardev_region(mpu6050_device_number, 1);
        return PTR_ERR(mpu6050_class);
    }

    // Create device
    mpu6050_device = device_create(mpu6050_class, NULL, mpu6050_device_number, NULL, "mpu6050chardev");
    if (IS_ERR(mpu6050_device)){
        printk(KERN_ERR "Failed to create mpu6050 device.\n");
        class_destroy(mpu6050_class);
        cdev_del(&mpu6050_char_device);
        unregister_chardev_region(mpu6050_device_number, 1);
        return PTR_ERR(mpu6050_device);
    }

    printk(KERN_INFO "mpu6050 chardev is initialized properly.\n");
    return 0;
}

void mpu6050_dev_exit(struct mpu6050_data *data){
    dev_t mpu6050_device_number = data->mpu6050_device_number;
    struct cdev mpu6050_char_device = data->mpu6050_char_device;
    struct class *mpu6050_class = data->mpu6050_class;
    struct device *mpu6050_devic = data->mpu6050_device;
    
    device_destroy(mpu6050_class, mpu6050_device_number);
    class_destroy(mpu6050_class);
    cdev_del(&mpu6050_char_device);
    unregister_chardev_region(mpu6050_device_number, 1);
    printk(KERN_INFO "Exit.\n");
}

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rain");
MODULE_DESCRIPTION("MPU6050 character device");