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

    data = container_of(inode->i_cdev, struct mpu6050_data, mpu6050_char_device);
    file->private_data = data;

    return 0;
}

static ssize_t mpu6050_dev_read(struct file *file, char __user *buf, size_t len, loff_t *offset){

    struct mpu6050_data *data = file->private_data;
    int ret;
    char kbuf[128];
    int out_len;

    if (*offset > 0) return 0;

    mutex_lock(&data->lock);
    ret = mpu6050_read_sample_block(data);
    mutex_unlock(&data->lock);

    if (ret < 0){
        printk(KERN_ERR "Failed to read sample block data.\n");
        return ret;
    }

    out_len = scnprintf(kbuf, sizeof(kbuf),
                        "ACCEL: X = %d, Y = %d, Z = %d | GYRO: X = %d, Y = %d, Z = %d\n",
                        data->sample.acc.x,
                        data->sample.acc.y,
                        data->sample.acc.z,
                        data->sample.gyro.x,
                        data->sample.gyro.y,
                        data->sample.gyro.z);

    return simple_read_from_buffer(buf, len, offset, kbuf, out_len);
}

static ssize_t mpu6050_dev_read2(struct file *file, char __user *buf, size_t len, loff_t *offset){
    
    struct mpu6050_data *data = file->private_data;
    struct mpu6050_sample sample;
    size_t bytes_to_read;
    int ret;

    if (*offset >= sizeof(struct mpu6050_sample)) return 0; // EOF
    if (len < sizeof(struct mpu6050_sample)) return -EINVAL;
    
    mutex_lock(&data->lock);
    ret = mpu6050_read_sample_block(data);
    sample = data->sample;
    mutex_unlock(&data->lock);

    if (ret < 0){
        printk(KERN_ERR "Failed to read sample block data.\n");
        return ret;
    }

    bytes_to_read = min(sizeof(struct mpu6050_sample) - *offset, len);
    if (copy_to_user(buf, (char *)&sample + *offset, bytes_to_read)){
        printk(KERN_ERR "Failed to copy data to user buffer.\n");
        return -EFAULT;
    }

    *offset += bytes_to_read;

    return bytes_to_read;
}

static long mpu6050_dev_ioctl(struct file *file, unsigned int cmd, unsigned long arg){
    struct mpu6050_data *data = file->private_data;
    struct mpu6050_sample tmp_sample;
    struct i2c_client *client = data->client;
    int ret;

    switch(cmd)
    {
        case MPU6050_IOCTL_GET_SAMPLE:
        {
            mutex_lock(&data->lock);

            ret = mpu6050_read_sample_block(data);
            if (ret < 0) return ret;
            tmp_sample = data->sample;
            
            mutex_unlock(&data->lock);
        
            if (copy_to_user((struct mpu6050_sample __user *)arg, &tmp_sample, sizeof(tmp_sample))){
                return -EFAULT;
            }
            return 0;
        }

        case MPU6050_IOCTL_GET_INFO:
        {
            struct mpu6050_info info;

            ret = i2c_smbus_read_byte_data(client, MPU6050_WHO_AM_I);
            if (ret < 0) return ret;

            info.who_am_i = (us8)ret;
            info.address = client->addr;
            if (copy_to_user((struct mpu6050_info __user *)arg, &info, sizeof(info))){
                return -EFAULT;
            }
            return 0;
        }

        case MPU6050_IOCTL_DEV_RESET:
        {
            u8 tmp_reg;

            mutex_lock(&data->lock);

            ret = i2c_smbus_read_byte_data(client, MPU6050_REG_PWR_MGMT_1);
            if (ret < 0) goto unlock;
            tmp_reg = ret;

            ret = i2c_smbus_write_byte_data(client, MPU6050_REG_PWR_MGMT_1, tmp_reg | (1 << 7));
            if (ret < 0) goto unlock;

            msleep(MPU6050_DEVICE_RESET_TIME_MS); // wait for device reset

            ret = i2c_smbus_write_byte_data(client, MPU6050_REG_PWR_MGMT_1, tmp_reg & 0x7f);
            if (ret < 0) goto unlock;

        unlock:
            mutex_unlock(&data->lock);
            return ret;      
        }


        default:
            printk(KERN_ERR "Invalid ioctl command.\n");
            return -ENOTTY;
    }
}

static const struct file_operations mpu6050_fops={
    .owner = THIS_MODULE,
    .open = mpu6050_dev_open,
    .read = mpu6050_dev_read2,
    .unlocked_ioctl = mpu6050_dev_ioctl,
};

int mpu6050_dev_init(struct mpu6050_data *data){
    int ret;

    ret = alloc_chrdev_region(&data->mpu6050_device_number, 0, 1, "mpu6050chardev");
    if (ret < 0){
        printk(KERN_ERR "Failed to alloc device number for mpu6050.\n");
        return ret;
    }

    // Bind device with file operations
    cdev_init(&data->mpu6050_char_device, &mpu6050_fops);
    data->mpu6050_char_device.owner = THIS_MODULE;

    // Add device
    ret = cdev_add(&data->mpu6050_char_device, data->mpu6050_device_number, 1);
    if (ret < 0){
        printk(KERN_ERR "Failed to add mpu6050 character device.\n");
        unregister_chrdev_region(data->mpu6050_device_number, 1);
        return ret;
    }

    // Create class
    data->mpu6050_class = class_create("mpu6050");
    if (IS_ERR(data->mpu6050_class)){
        printk(KERN_ERR "Failed to create mpu6050 class.\n");
        cdev_del(&data->mpu6050_char_device);
        unregister_chrdev_region(data->mpu6050_device_number, 1);
        return PTR_ERR(data->mpu6050_class);
    }

    // Create device
    data->mpu6050_device = device_create(data->mpu6050_class, NULL, data->mpu6050_device_number, NULL, "mpu6050chardev");
    if (IS_ERR(data->mpu6050_device)){
        printk(KERN_ERR "Failed to create mpu6050 device.\n");
        class_destroy(data->mpu6050_class);
        cdev_del(&data->mpu6050_char_device);
        unregister_chrdev_region(data->mpu6050_device_number, 1);
        return PTR_ERR(data->mpu6050_device);
    }

    printk(KERN_INFO "mpu6050 chardev is initialized properly.\n");
    return 0;
}

void mpu6050_dev_exit(struct mpu6050_data *data){
    device_destroy(data->mpu6050_class, data->mpu6050_device_number);
    class_destroy(data->mpu6050_class);
    cdev_del(&data->mpu6050_char_device);
    unregister_chrdev_region(data->mpu6050_device_number, 1);
    printk(KERN_INFO "Exit.\n");
}
