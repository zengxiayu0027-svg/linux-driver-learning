#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/delay.h>
#include "mpu6050.h"


static int mpu6050_probe(struct i2c_client *client)
{
    s32 ret;
    struct mpu6050_data *data;

    dev_info(&client->dev, "MPU6050 client and driver match successfully.\n");

    // Allocate memory space for MPU6050 data
    if(!devm_kzalloc(&client->dev, sizeof(*data), GFP_KERNEL)){
        dev_err(&client->dev, "Failed to allocate memory for MPU6050 data.\n");
        return -ENOMEM;
    }

    // Bind data with I2C client
    data->client = client;
    i2c_set_clientdata(client, data);


    if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA)){
        dev_err(&client->dev, "Failed to do SMBus byte data read.\n");
        return -EOPNOTSUPP;
    }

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

    // Wait at least 10ms to have MPU6050 reading stable
    msleep(100);

    // Read GYRO-X value
    ret = read_s16(client, &data.gyro_x, MPU6050_REG_GYRO_XOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO X value: %d\n", ret);
        return ret;
    }
    dev_info(&client->dev, "GYRO X value is %d.\n", data.gyro_x);

    // Read GYRO-Y value
    ret = read_s16(client, &data.gyro_y, MPU6050_REG_GYRO_YOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO y value: %d\n", ret);
        return ret;
    }
    dev_info(&client->dev, "GYRO Y value is %d.\n", data.gyro_y);

    // Read GYRO-Z value
    ret = read_s16(client, &data.gyro_z, MPU6050_REG_GYRO_ZOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO z value: %d\n", ret);
        return ret;
    }
    dev_info(&client->dev, "GYRO Z value is %d.\n", data.gyro_z);

    // Read ACC-X value
    ret = read_s16(client, &data.acc_x, MPU6050_REG_ACCEL_XOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read ACCEL X value: %d\n", ret);
        return ret;
    }
    dev_info(&client->dev, "ACCEL X value is %d.\n", data.acc_x);

    // Read ACC-Y value
    ret = read_s16(client, &data.acc_y, MPU6050_REG_ACCEL_YOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read ACCEL y value: %d\n", ret);
        return ret;
    }
    dev_info(&client->dev, "ACCEL Y value is %d.\n", data.acc_y);

    // Read ACC-Z value
    ret = read_s16(client, &data.acc_z, MPU6050_REG_ACCEL_ZOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read ACCEL z value: %d\n", ret);
        return ret;
    }
    dev_info(&client->dev, "ACCEL Z value is %d.\n", data.acc_z);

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