#include <linux/init.h>
#include <linux/module.h>
#include <linux/device.h>
#include <linux/kernel.h>
#include <linux/cdev.h>
#include <linux/fs.h>
#include <linux/uaccess.h>

#include "mpu6050.h"

static int mpu6050_dev_open(struct inode* inode, struct file* file){
    struct mpu6050_data *data;

    data = container_of(inode->i_dev, struct mpu6050_data, mpu6050_char_device);
    file->private_data = data;

    return 0;
}

static ssize_t mpu6050_dev_read(struct file *file, char __user *buf, size_t len, loff_t *offset){
    size_t bytes_to_read;
    struct mpu6050_data *data = file->private_data;
    int ret;

    if (len < sizeof(data->sample)){
        return -EINVAL;
    }else{
        bytes_to_read = sizeof(data->sample);
    }
    
    ret = mpu6050_read_sample_block(&data->sample);
    if (ret < 0){
        printk(KERN_ERR "Failed to read sample block data.\n");
        return ret;
    }
    
    if (copy_to_user(buf, &data->sample, bytes_to_read)) return -EFAULT;

    return bytes_to_read;
}

static const struct file_operations mpu6050_fops={
    .owner = THIS_MODULE,
    .open = mpu6050_dev_open,
    .read = mpu6050_dev_read,
};

int mpu6050_dev_init(struct mpu6050_data *data){
    int ret;

    ret = alloc_chrdev_region(&data->mpu6050_device_number, 0, 1, "mpu6050chardev");
    if (ret < 0){
        printk(KERN_ERR "Failed to alloc device number for mpu6050.\n");
        return ret;
    }

    // Bind device with file operations
    cdev_init(&data->mpu6050_char_device, mpu6050_fops);
    data->mpu6050_char_device.owner = THIS_MODULE;

    // Add device
    ret = cdev_add(&data->mpu6050_char_device, data->mpu6050_device_number, 1);
    if (ret < 0){
        printk(KERN_ERR "Failed to add mpu6050 character device.\n");
        unregister_chardev_region(data->mpu6050_device_number, 1);
        return ret;
    }

    // Create class
    data->mpu6050_class = class_create("mpu6050");
    if (IS_ERR(data->mpu6050_class)){
        printk(KERN_ERR "Failed to create mpu6050 class.\n");
        cdev_del(&data->mpu6050_char_device);
        unregister_chardev_region(data->mpu6050_device_number, 1);
        return PTR_ERR(data->mpu6050_class);
    }

    // Create device
    data->mpu6050_device = device_create(data->mpu6050_class, NULL, data->mpu6050_device_number, NULL, "mpu6050chardev");
    if (IS_ERR(data->mpu6050_device)){
        printk(KERN_ERR "Failed to create mpu6050 device.\n");
        class_destroy(data->mpu6050_class);
        cdev_del(&data->mpu6050_char_device);
        unregister_chardev_region(data->mpu6050_device_number, 1);
        return PTR_ERR(data->mpu6050_device);
    }

    printk(KERN_INFO "mpu6050 chardev is initialized properly.\n");
    return 0;
}

void mpu6050_dev_exit(struct mpu6050_data *data){
    device_destroy(data->mpu6050_class, data->mpu6050_device_number);
    class_destroy(data->mpu6050_class);
    cdev_del(&data->mpu6050_char_device);
    unregister_chardev_region(data->mpu6050_device_number, 1);
    printk(KERN_INFO "Exit.\n");
}
