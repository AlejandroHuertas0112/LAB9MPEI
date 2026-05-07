#include "mpu6050.h"

static void MPU6050_WriteReg(uint8_t reg, uint8_t value) {
    uint8_t buf[2] = {reg, value};
    HAL_I2C_Master_Transmit(&hi2c1, MPU6050_ADDR, buf, 2, HAL_MAX_DELAY);
}

static void MPU6050_ReadRegs(uint8_t reg, uint8_t *data, uint8_t len) {
    HAL_I2C_Master_Transmit(&hi2c1, MPU6050_ADDR, &reg, 1, HAL_MAX_DELAY);
    HAL_I2C_Master_Receive(&hi2c1, MPU6050_ADDR, data, len, HAL_MAX_DELAY);
}

uint8_t MPU6050_Init(void) {
    uint8_t who = 0;
    MPU6050_ReadRegs(MPU6050_WHO_AM_I, &who, 1);
    if (who != 0x68) return 0;

    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x00);
    HAL_Delay(100);
    return 1;
}

void MPU6050_Read(MPU6050_Data *data) {
    uint8_t buf[14];
    MPU6050_ReadRegs(MPU6050_ACCEL_XOUT, buf, 14);

    data->ax = (int16_t)(buf[0]  << 8 | buf[1]);
    data->ay = (int16_t)(buf[2]  << 8 | buf[3]);
    data->az = (int16_t)(buf[4]  << 8 | buf[5]);
    data->gx = (int16_t)(buf[8]  << 8 | buf[9]);
    data->gy = (int16_t)(buf[10] << 8 | buf[11]);
    data->gz = (int16_t)(buf[12] << 8 | buf[13]);
}