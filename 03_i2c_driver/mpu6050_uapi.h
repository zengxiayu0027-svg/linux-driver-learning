#ifndef MPU6050_UAPI_H
#define MPU6050_UAPI_H

#ifdef __KERNEL__
#include <linux/types.h>
#include <linux/ioctl.h>
#else
#include <stdint.h>
#include <sys/ioctl.h>
#endif

#define MPU6050_IOCTL_MAGIC 'x'
#define MPU6050_IOCTL_GET_SAMPLE _IOR(MPU6050_IOCTL_MAGIC, 1, struct mpu6050_sample)

struct mpu6050_sample{
#ifdef __KERNEL__
    s16 gyro_x;
    s16 gyro_y;
    s16 gyro_z;

    s16 acc_x;
    s16 acc_y;
    s16 acc_z;
#else
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;

    int16_t acc_x;
    int16_t acc_y;
    int16_t acc_z;
#endif
};

#endif