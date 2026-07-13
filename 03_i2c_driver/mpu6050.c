#include <linux/i2c.h>
#include <linux/module.h>

#define DRIVER_NAME "mpu6050"
#define MPU6050_WHO_AM_I 0x75
#define MPU6050_WHO_AM_I_VALUE 0x68

static int mpu6050_probe(struct i2c_client *client)
{
    s32 ret;
    
    dev_info(&client->dev, "MPU6050 client and driver match successfully.\n");
    ret = i2c_smbus_read_byte_data(client, MPU6050_WHO_AM_I);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read WHO_AM_I: %d\n", ret);
        return ret;
    }
    if (ret != MPU6050_WHO_AM_I_VALUE) {
        dev_err(&client->dev, "Unexpected WHO_AM_I value: 0x%02x\n", ret);
        return -ENODEV;
    }
    dev_info(&client->dev, "WHO_AM_I = 0x%02x\n", ret);
    return 0;
}

static void mpu6050_remove(struct i2c_client *client)
{
    dev_info(&client->dev, "MPU6050 client is removed.\n");
}

static const struct i2c_device_id mpu6050_id[] = {
    {DRIVER_NAME, 0},
    {/* Essential to mark the end of table */},
};

MODULE_DEVICE_TABLE(i2c, mpu6050_id);

static struct i2c_driver mpu6050_driver = {
    .driver = {
        .name = DRIVER_NAME,
    },
    .probe = mpu6050_probe,
    .remove = mpu6050_remove,
    .id_table = mpu6050_id,
};

module_i2c_driver(mpu6050_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rain");
MODULE_DESCRIPTION("I2C skeleton for mpu6050");