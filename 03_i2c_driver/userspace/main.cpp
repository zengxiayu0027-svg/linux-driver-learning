#include <iostream>
#include <stdio.h>

#include "mpu6050.hpp"

using namespace std;

int main(){
    try{
        MPU6050 device{MPU6050_PATH};
        auto data = device.readSample();
        cout << "GYRO Data: ";
        cout << "X: " << data.gyro.x << ", ";
        cout << "Y: " << data.gyro.y << ", ";
        cout << "Z: " << data.gyro.z << endl;
        cout << "ACCL Data: ";
        cout << "X: " << data.acc.x << ", ";
        cout << "Y: " << data.acc.y << ", ";
        cout << "Z: " << data.acc.z << endl;
    }
    catch (const std::system_error& err){
        std::cerr << err.what() << endl;
        return 1;
    }
    return 0;
}