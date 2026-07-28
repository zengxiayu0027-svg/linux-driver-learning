#include <stdio.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdint.h>

#define MPU6050_IOCTL_MAGIC 'x'
#define MPU6050_IOCTL_GET_SAMPLE _IOR(MPU6050_IOCTL_MAGIC, 1, struct mpu6050_sample)

struct mpu6050_sample{
    int16_t gyro_x;
    int16_t gyro_y;
    int16_t gyro_z;

    int16_t acc_x;
    int16_t acc_y;
    int16_t acc_z;
};

int main(void){
    int fd = open("/dev/mpu6050_chardev", O_RDWR);
    struct mpu6050_sample data;

    if (fd < 0){
        perror("open");
        return 1;
    }

    if (ioctl(fd, MPU6050_IOCTL_GET_SAMPLE, &data) < 0){
        perror("ioctl GET SAMPLE");
        close(fd);
        return 1;
    }

    printf("GYRO: X = %d, Y = %d, Z = %d | ACCEL: X = %d, Y = %d, Z = %d\n", 
            (int)data.gyro_x,
            (int)data.gyro_y,
            (int)data.gyro_z,
            (int)data.acc_x,
            (int)data.acc_y,
            (int)data.acc_z);
    
    close(fd);
    return 0;
}