#ifndef MPU6050_LIB_H
#define MPU6050_LIB_H

#ifdef __KERNEL__
#include <linux/types.h>
#include <linux/ioctl.h>
#else
#include <stdint.h>
#include <sys/ioctl.h>
#endif

#define MPU6050_IOCTL_MAGIC 'x'
#define MPU6050_IOCTL_GET_SAMPLE _IOR(MPU6050_IOCTL_MAGIC, 1, struct mpu6050_sample)

struct mpu6050_vec3{
#ifdef __KERNEL__
    s16 x;
    s16 y;
    s16 z;
#else
    int16_t x;
    int16_t y;
    int16_t z;
#endif
};

struct mpu6050_sample{
    mpu6050_vec3 gyro;
    mpu6050_vec3 acc;
};

#endif // MPU6050_LIB_H