#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <errno.h>
#include <system_error>

#include <iostream>
#include "mpu6050_uapi.h"

using namespace std;

#define MPU6050_PATH "/dev/mpu6050_chardev"

class MPU6050{
public:
    explicit MPU6050(const char *path);
    ~MPU6050();
    MPU6050(const MPU6050&) = delete;
    MPU6050& operator=(const MPU6050&) = delete;

    mpu6050_sample readSample() const;

private:
    int _fd;
};

MPU6050::MPU6050(const char *path) : _fd{::open(path, O_RDONLY)}
{
    if (_fd < 0){
        throw system_error(
            errno,
            generic_category(),
            "Failed to open MPU6050 device."
        );
    }
}

MPU6050::~MPU6050()
{
    if (_fd >= 0){
        ::close(_fd);
    }
}

mpu6050_sample MPU6050::readSample() const{
    mpu6050_sample data{};
    if (::ioctl(_fd, MPU6050_IOCTL_GET_SAMPLE, &data) < 0){
        throw system_error(
            errno,
            generic_category(),
            "Failed to run ioctl get sample."
        );
    }

    return data;
}

int main(){
    try{
        MPU6050 device{MPU6050_PATH};
        auto data = device.readSample();
        cout << "GYRO Data: ";
        cout << "X: " << data.gyro_x << ", ";
        cout << "Y: " << data.gyro_y << ", ";
        cout << "Z: " << data.gyro_z << endl;
        cout << "ACCL Data: ";
        cout << "X: " << data.acc_x << ", ";
        cout << "Y: " << data.acc_y << ", ";
        cout << "Z: " << data.acc_z << endl;
    }
    catch (const std::system_error& err){
        std::cerr << err.what() << endl;
        return 1;
    }
    return 0;
}