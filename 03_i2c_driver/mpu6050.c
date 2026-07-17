#include <linux/i2c.h>
#include <linux/module.h>
#include "mpu6050.h"


static s16 combine_bytes(u8 high, u8 low){
    return (s16)((high << 8) | low);
}

static int read_gyro_x(struct i2c_client *client, s16* gyro_x){
    int ret;
    ret = i2c_smbus_read_byte_data(client, GYRO_XOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO X high.\n");
        return ret;
    }
    u8 high = ret;
    ret = i2c_smbus_read_byte_data(client, GYRO_XOUT_L);
        if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO X low.\n");
        return ret;
    }
    *gyro_x = combine_bytes(high, ret);
    return 0;
}

static int mpu6050_probe(struct i2c_client *client)
{
    s32 ret;
    s16 gyro_x;
    
    dev_info(&client->dev, "MPU6050 client and driver match successfully.\n");

    // Verify I2C communication through WHO_AM_I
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

    // Wake up MPU6050
    ret = i2c_smbus_write_byte_data(client, MPU6050_REG_PWR_MGMT_1, 0x00);
    if (ret < 0){
        dev_err(&client->dev, "Failed to wake up MPU6050.\n");
        return ret;
    }
    dev_info(&client->dev, "Device wake up successfully.\n");

    // Read GYRO-X value
    ret = read_gyro_x(client, &gyro_x);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO X value: %d\n", ret);
        return ret;
    }
    dev_info(&client->dev, "GYRO X value is %d.\n", gyro_x);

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