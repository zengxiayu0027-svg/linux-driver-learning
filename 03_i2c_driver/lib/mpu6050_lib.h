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
#define MPU6050_IOCTL_GET_INFO   _IOR(MPU6050_IOCTL_MAGIC, 2, struct mpu6050_info)
#define MPU6050_IOCTL_DEV_RESET  _IO(MPU6050_IOCTL_MAGIC, 3)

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

struct mpu6050_info{
#ifdef __KERNEL__
    u8 who_am_i;
    u8 address;
#else
    uint8_t who_am_i;
    uint8_t address;
#endif
};

#endif // MPU6050_LIB_H