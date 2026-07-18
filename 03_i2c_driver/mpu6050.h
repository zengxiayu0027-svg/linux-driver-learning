#ifndef MPU6050_H
#define MPU6050_H

#include <linux/i2c.h>

#define DRIVER_NAME "mpu6050"
#define MPU6050_WHO_AM_I 0x75
#define MPU6050_WHO_AM_I_VALUE 0x68
#define MPU6050_REG_PWR_MGMT_1 0x6B
#define GYRO_XOUT_H 0x43
#define GYRO_XOUT_L 0x44


static s16 combine_bytes(u8 high, u8 low){
    return (s16)((high << 8) | low);
}

static int read_gyro_x(struct i2c_client *client, s16* gyro_x){
    s32 ret;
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

static int read_s16(struct i2c_client *client, s16 *data, u8 addr_h){
    s32 ret;
    u8 data_h;
    u8 addr_l = addr_h + 1;

    ret = i2c_smbus_read_byte_data(client, addr_h);
    if (ret < 0){
        dev_err(&client->dev,
        "Failed to read register 0x%02x: %d\n",
        addr_h,
        ret);
        return ret;
    }

    data_h = (u8)ret;

    ret = i2c_smbus_read_byte_data(client, addr_l);
    if (ret < 0){
        dev_err(&client->dev,
        "Failed to read register 0x%02x: %d\n",
        addr_l,
        ret);
        return ret;
    }

    *data = combine_bytes(data_h, ret);
    
    return 0;
}

#endif // MPU6050_H