#ifndef MPU6050_HPP
#define MPU6050_HPP

#include "../lib/mpu6050_lib.h"

#define MPU6050_PATH "/dev/mpu6050_chardev"

class MPU6050{
public:
    explicit MPU6050(const char *path);
    ~MPU6050();
    MPU6050(const MPU6050&) = delete;
    MPU6050& operator=(const MPU6050&) = delete;

    // User function APIs
    mpu6050_sample read() const;        // kernel: read()
    mpu6050_vec3   readGyro() const;      
    mpu6050_vec3   readAcc() const;
    
    mpu6050_sample readSample() const;  // kernel: ioctl(), legacy code
    
    /**
     * TODO:
     * ioctl GET_INFO
     * ioctl SET_SAMPLE_RATE
     * ioctl SET_CALIBRATION    
     */
    

private:
    int _fd;
};

#endif // MPU6050_HPP