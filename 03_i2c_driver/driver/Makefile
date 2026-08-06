obj-m += mpu6050_driver.o

mpu6050_driver-objs := mpu6050_chardev.o mpu6050_core.o

all:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) modules
clean:
	make -C /lib/modules/$(shell uname -r)/build M=$(PWD) clean
