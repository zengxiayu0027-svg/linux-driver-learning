## Operations

### Inspecting a Specific I2C Adapter in Sysfs

```bash
ls /sys/class/i2c-dev/i2c-1/
```

This directory links to the actual I2C adapter device in the kernel device model.

```bash
ls /sys/class/i2c-driver/i2c-1/device/
```

Here we can see specific adapter files.

### Creating a New I2C Device Dynamically

```bash
echo mpu6050 0x68 > /sys/class/i2c-dev/i2c-1/device-bew_device
```

Verify device creation:

```bash
ls /sys/bus/i2c/devices/
```