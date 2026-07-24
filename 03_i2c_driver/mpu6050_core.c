#include <linux/i2c.h>
#include <linux/module.h>
#include <linux/delay.h>
#include <linux/slab.h>
#include "mpu6050.h"

#ifdef DEVICE_TREE_PATH
#include <linux/of.h>
#endif


static int mpu6050_probe(struct i2c_client *client)
{
    s32 ret;
    struct mpu6050_data *data;

    dev_info(&client->dev, "MPU6050 client and driver match successfully.\n");

    /* Allocate memory space for MPU6050 data */
    data = devm_kzalloc(&client->dev, sizeof(*data), GFP_KERNEL);
    if(!data){
        dev_err(&client->dev, "Failed to allocate memory for MPU6050 data.\n");
        return -ENOMEM;
    }

    // Bind data with I2C client
    data->client = client;
    i2c_set_clientdata(client, data);

    // /* Verify i2c functionality and communication */
    // if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_BYTE_DATA)){
    //     dev_err(&client->dev, "Failed to do SMBus byte data read.\n");
    //     return -EOPNOTSUPP;
    // }

    /* Verify i2c functionality and communication */
    if (!i2c_check_functionality(client->adapter, I2C_FUNC_SMBUS_READ_I2C_BLOCK)){
        dev_err(&client->dev, "Failed to do SMBus block data read.\n");
        return -EOPNOTSUPP;
    }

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

    /* Read MPU6050 data */
    ret = i2c_smbus_write_byte_data(client, MPU6050_REG_PWR_MGMT_1, 0x00);
    if (ret < 0){
        dev_err(&client->dev, "Failed to wake up MPU6050.\n");
        return ret;
    }
    dev_info(&client->dev, "Device wake up successfully.\n");

    // Wait at least 10ms to have MPU6050 reading stable
    msleep(100);

    // Print sample data
    mutex_lock(&data->lock);
    ret = mpu6050_read_sample_block(data);
    mutex_unlock(&data->lock);
    if (ret < 0) return ret;

    dev_info(&client->dev,
            "ACCEL: X=%d Y=%d Z=%d | GYRO: X=%d Y=%d Z=%d\n",
            (int)data->sample.acc_x,
            (int)data->sample.acc_y,
            (int)data->sample.acc_z,
            (int)data->sample.gyro_x,
            (int)data->sample.gyro_y,
            (int)data->sample.gyro_z);

    // Initialize mpu6050 character device
    ret = mpu6050_dev_init(data);
    if (ret < 0){
        dev_err(&client->dev, "Failed to initialize mpu6050 chardev.\n");
        return ret;
    }

    return 0;
}

static void mpu6050_remove(struct i2c_client *client)
{
    struct mpu6050_data *data;

    data = i2c_get_clientdata(client);
    mpu6050_dev_exit(data);
    dev_info(&client->dev, "MPU6050 client is removed.\n");
}

#ifdef DEVICE_ID_TABLE_PATH
static const struct i2c_device_id mpu6050_id[] = {
    {DRIVER_NAME, 0},
    {/* Essential to mark the end of table */ }
};

MODULE_DEVICE_TABLE(i2c, mpu6050_id);
#endif

#ifdef DEVICE_TREE_PATH
static const struct of_device_id mpu6050_of_match[] = {
    {.compatible = "rain,mpu6050"},
    {/* Essential to mark the end of table */ }
};

MODULE_DEVICE_TABLE(of, mpu6050_of_match);
#endif

static struct i2c_driver mpu6050_driver = {
    .driver = {
        .name = DRIVER_NAME,
#ifdef DEVICE_TREE_PATH
        .of_match_table = mpu6050_of_match,
#endif
    },
    .probe = mpu6050_probe,
    .remove = mpu6050_remove,
#ifdef DEVICE_ID_TABLE_PATH
    .id_table = mpu6050_id,
#endif
};

module_i2c_driver(mpu6050_driver);

MODULE_LICENSE("GPL");
MODULE_AUTHOR("Rain");
MODULE_DESCRIPTION("I2C skeleton for mpu6050");