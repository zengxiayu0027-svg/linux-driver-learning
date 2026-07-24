#ifndef MPU6050_H
#define MPU6050_H

#include <linux/i2c.h>
#include <linux/cdev.h>
#include <linux/mutex.h>

#define DEVICE_TREE_PATH
#define DEVICE_ID_TABLE_PATH

#define MPU6050_IOCTL_MAGIC 'x'
#define MPU6050_IOCTL_GET_SAMPLE _IOR(MPU6050_IOCTL_MAGIC, 1, struct mpu6050_sample)

#define DRIVER_NAME "mpu6050"
#define MPU6050_WHO_AM_I 0x75
#define MPU6050_WHO_AM_I_VALUE 0x68
#define MPU6050_REG_PWR_MGMT_1 0x6B

#define MPU6050_REG_GYRO_XOUT_H 0x43
#define MPU6050_REG_GYRO_XOUT_L 0x44

#define MPU6050_REG_GYRO_YOUT_H  0x45
#define MPU6050_REG_GYRO_YOUT_L  0x46

#define MPU6050_REG_GYRO_ZOUT_H  0x47
#define MPU6050_REG_GYRO_ZOUT_L  0x48

#define MPU6050_REG_ACCEL_XOUT_H  0x3B
#define MPU6050_REG_ACCEL_XOUT_L  0x3C

#define MPU6050_REG_ACCEL_YOUT_H  0x3D
#define MPU6050_REG_ACCEL_YOUT_L  0x3E

#define MPU6050_REG_ACCEL_ZOUT_H  0x3F
#define MPU6050_REG_ACCEL_ZOUT_L  0x40

#define MPU6050_DATA_LENGTH 14u


struct mpu6050_sample{
    s16 gyro_x;
    s16 gyro_y;
    s16 gyro_z;

    s16 acc_x;
    s16 acc_y;
    s16 acc_z;
};

struct mpu6050_data{
    struct i2c_client *client;
    struct mpu6050_sample sample;
    struct mutex lock;

    /* MPU6050 character device */
    dev_t mpu6050_device_number;
    struct cdev mpu6050_char_device;
    struct class *mpu6050_class;
    struct device *mpu6050_device;
};


int mpu6050_dev_init(struct mpu6050_data *data);

void mpu6050_dev_exit(struct mpu6050_data *data);

static s16 combine_bytes(u8 high, u8 low){
    return (s16)((high << 8) | low);
}

static int read_gyro_x(struct i2c_client *client, s16* gyro_x){
    s32 ret;
    ret = i2c_smbus_read_byte_data(client, MPU6050_REG_GYRO_XOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO X high.\n");
        return ret;
    }
    u8 high = ret;
    ret = i2c_smbus_read_byte_data(client, MPU6050_REG_GYRO_XOUT_L);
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
    u8 data_l;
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

    data_l = (u8)ret;

    // dev_info(&client->dev, "High bit: 0x%02x; Low bit: 0x%02x.\n", data_h, data_l);

    *data = combine_bytes(data_h, data_l);
    
    return 0;
}

static int mpu6050_read_sample(struct mpu6050_data *data){
    int ret;
    struct i2c_client *client = data->client;

    // Read GYRO-X value
    ret = read_s16(client, &data->sample.gyro_x, MPU6050_REG_GYRO_XOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO X value: %d\n", ret);
        return ret;
    }

    // Read GYRO-Y value
    ret = read_s16(client, &data->sample.gyro_y, MPU6050_REG_GYRO_YOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO y value: %d\n", ret);
        return ret;
    }

    // Read GYRO-Z value
    ret = read_s16(client, &data->sample.gyro_z, MPU6050_REG_GYRO_ZOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read GYRO z value: %d\n", ret);
        return ret;
    }

    // Read ACC-X value
    ret = read_s16(client, &data->sample.acc_x, MPU6050_REG_ACCEL_XOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read ACCEL X value: %d\n", ret);
        return ret;
    }

    // Read ACC-Y value
    ret = read_s16(client, &data->sample.acc_y, MPU6050_REG_ACCEL_YOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read ACCEL y value: %d\n", ret);
        return ret;
    }

    // Read ACC-Z value
    ret = read_s16(client, &data->sample.acc_z, MPU6050_REG_ACCEL_ZOUT_H);
    if (ret < 0){
        dev_err(&client->dev, "Failed to read ACCEL z value: %d\n", ret);
        return ret;
    }
    
    return 0;
}

static int mpu6050_read_sample_block(struct mpu6050_data *data){
    int ret;
    struct i2c_client *client = data->client;
    u8 data_buffer[MPU6050_DATA_LENGTH];

    ret = i2c_smbus_read_i2c_block_data(client, 
        MPU6050_REG_ACCEL_XOUT_H, 
        MPU6050_DATA_LENGTH, 
        data_buffer);

    // Validate the block read result
    if (ret < 0){
        dev_err(&client->dev, "Block read failed: %d\n", ret);
        return ret;
    }else if (ret != MPU6050_DATA_LENGTH){
        dev_err(&client->dev, "Read incorrect bytes data.\n");
        return -EIO;
    }

    data->sample.acc_x = combine_bytes(*data_buffer, *(data_buffer+1));
    data->sample.acc_y = combine_bytes(*(data_buffer+2), *(data_buffer+3));
    data->sample.acc_z = combine_bytes(*(data_buffer+4), *(data_buffer+5));

    data->sample.gyro_x = combine_bytes(*(data_buffer+8), *(data_buffer+9));
    data->sample.gyro_y = combine_bytes(*(data_buffer+10), *(data_buffer+11));
    data->sample.gyro_z = combine_bytes(*(data_buffer+12), *(data_buffer+13));

    return 0;
}

#endif // MPU6050_H