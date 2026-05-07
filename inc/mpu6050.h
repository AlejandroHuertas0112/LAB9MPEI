#ifndef MPU6050_H
#define MPU6050_H

#include "main.h"

#define MPU6050_ADDR        (0x68 << 1)
#define MPU6050_WHO_AM_I    0x75
#define MPU6050_PWR_MGMT_1  0x6B
#define MPU6050_ACCEL_XOUT  0x3B

extern I2C_HandleTypeDef hi2c1;

typedef struct {
    int16_t ax, ay, az;
    int16_t gx, gy, gz;
} MPU6050_Data;

uint8_t MPU6050_Init(void);
void    MPU6050_Read(MPU6050_Data *data);

#endif