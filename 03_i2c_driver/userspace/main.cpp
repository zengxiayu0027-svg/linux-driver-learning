#include <iostream>
#include <stdio.h>

#include "mpu6050.hpp"

using namespace std;

int main(int argc, char* argv[]){

    if (argc != 2){
        // print usage
        return -1;
    }

    string cmd = argv[1];

    try{
        MPU6050 sensor(MPU6050_PATH);

        if (cmd == "info")
        {
            mpu6050_info info = sensor.getInfo();
            cout << "MPU6050 Info: \n";
            cout << "WHO_AM_I: 0x"
                 << std::hex
                 << static_cast<int>(info.who_am_i)
                 << std::dec << "\n";
            cout << "\t" << (int)info.address << endl;
            cout << "-------" << endl;
        }
        else if (cmd == "reset")
        {
            sensor.devReset();
            cout << "MPU6050 device reset.\n";
        }
        else if (cmd == "read")
        {
            mpu6050_sample data = sensor.readSample();
            cout << "GYRO Data: ";
            cout << "X: " << data.gyro.x << ", ";
            cout << "Y: " << data.gyro.y << ", ";
            cout << "Z: " << data.gyro.z << endl;
            cout << "ACCL Data: ";
            cout << "X: " << data.acc.x << ", ";
            cout << "Y: " << data.acc.y << ", ";
            cout << "Z: " << data.acc.z << endl;
        }
    }
    catch (const std::system_error& err){
        std::cerr << err.what() << endl;
        return -1;
    }

    return 0;
}