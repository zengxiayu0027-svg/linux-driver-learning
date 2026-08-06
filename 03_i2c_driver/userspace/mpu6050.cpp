#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <system_error>
#include <iostream>
#include <string>

#include "mpu6050.hpp"

MPU6050::MPU6050(const char *path) : _fd{::open(path, O_RDONLY)}
{
    if (_fd < 0){
        throw std::system_error(
            errno,
            std::generic_category(),
            "Failed to open MPU6050 device."
        );
    }
}

MPU6050::~MPU6050()
{
    if (_fd >= 0){
        ::close(_fd);
    }
    throw std::system_error(
        errno,
        std::generic_category(),
        "Failed to close MPU6050 device."
    );
}

mpu6050_sample MPU6050::read() const{
    mpu6050_sample sample {};

    ssize_t ret = ::read(_fd, &sample, sizeof(sample));

    if (ret < 0){
        throw std::runtime_error("read failed");
    }

    if (ret < sizeof(sample)){
        throw std::runtime_error("incomplete read");
    }

    return sample;
}

mpu6050_vec3 MPU6050::readGyro() const{
    return read().gyro;
}

mpu6050_vec3 MPU6050::readAcc() const{
    return read().acc;
}

// legacy code
mpu6050_sample MPU6050::readSample() const{
    mpu6050_sample data{};

    if (::ioctl(_fd, MPU6050_IOCTL_GET_SAMPLE, &data) < 0){
        throw std::system_error(
            errno,
            std::generic_category(),
            "Failed to run ioctl get sample."
        );
    }

    return data;
}

mpu6050_info MPU6050::getInfo() const{
    mpu6050_info info{};

    if (::ioctl(_fd, MPU6050_IOCTL_GET_INFO, &info) < 0){
        throw std::system_error(
            errno,
            std::generic_category(),
            "Failed to run ioctl get info."
        );
    }

    return info;
}

void MPU6050::devReset() const{
    if (::ioctl(_fd, MPU6050_IOCTL_DEV_RESET, nullptr) < 0){
        throw std::system_error(
            errno,
            std::generic_category(),
            "Failed to run ioctl reset device."
        );
    }
}