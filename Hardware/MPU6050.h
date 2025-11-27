#ifndef __MPU6050_H
#define __MPU6050_H

#include "stm32f10x.h"
#include "i2c.h"

#define MPU6050_ADDR         0xD0
#define MPU6050_SMPLRT_DIV   0x19
#define MPU6050_CONFIG       0x1A
#define MPU6050_GYRO_CONFIG  0x1B
#define MPU6050_ACCEL_CONFIG 0x1C
#define MPU6050_ACCEL_XOUT_H 0x3B
#define MPU6050_GYRO_XOUT_H  0x43
#define MPU6050_PWR_MGMT_1   0x6B

typedef struct
{
    int16_t Accel_X;
    int16_t Accel_Y;
    int16_t Accel_Z;
    int16_t Gyro_X;
    int16_t Gyro_Y;
    int16_t Gyro_Z;
    float Yaw;
} MPU6050_Data;

void MPU6050_Init(void);
void MPU6050_WriteReg(uint8_t reg, uint8_t data);
uint8_t MPU6050_ReadReg(uint8_t reg);
void MPU6050_ReadData(MPU6050_Data *data);
void MPU6050_ComplementaryFilter(MPU6050_Data *data, float dt);
void MPU6050_Calibrate(void);

extern float gyro_offset_z;

#endif
