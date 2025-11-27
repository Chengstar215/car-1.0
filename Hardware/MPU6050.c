#include "MPU6050.h"
#include "Delay.h"
#include <math.h>

float gyro_offset_z = 0;

void MPU6050_Init(void)
{
    SI2C_Init();
    Delay_us(100000);
    
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x80);
    Delay_us(100000);
    
    MPU6050_WriteReg(MPU6050_PWR_MGMT_1, 0x01);
    MPU6050_WriteReg(MPU6050_SMPLRT_DIV, 0x07);
    MPU6050_WriteReg(MPU6050_CONFIG, 0x06);
    MPU6050_WriteReg(MPU6050_GYRO_CONFIG, 0x18);
    MPU6050_WriteReg(MPU6050_ACCEL_CONFIG, 0x18);
}

void MPU6050_WriteReg(uint8_t reg, uint8_t data)
{
    I2C_Start();
    I2C_SendByte(MPU6050_ADDR);
    I2C_Wait_Ack();
    I2C_SendByte(reg);
    I2C_Wait_Ack();
    I2C_SendByte(data);
    I2C_Wait_Ack();
    I2C_Stop();
}

uint8_t MPU6050_ReadReg(uint8_t reg)
{
    uint8_t data;
    
    I2C_Start();
    I2C_SendByte(MPU6050_ADDR);
	I2C_Wait_Ack();
    I2C_SendByte(reg);
    I2C_Wait_Ack();
    
    I2C_Start();
    I2C_SendByte(MPU6050_ADDR | 0x01);
    I2C_Wait_Ack();
    
    data = I2C_ReadByte();
    I2C_NAck();
    I2C_Stop();
    
    return data;
}

void MPU6050_ReadData(MPU6050_Data *data)
{
    uint8_t buf[14];
    uint8_t i;
    
    I2C_Start();
    I2C_SendByte(MPU6050_ADDR);
    I2C_Wait_Ack();
    I2C_SendByte(MPU6050_ACCEL_XOUT_H);
    I2C_Wait_Ack();
    
    I2C_Start();
    I2C_SendByte(MPU6050_ADDR | 0x01);
    I2C_Wait_Ack();
    
    for(i = 0; i < 13; i++)
    {
        buf[i] = I2C_ReadByte();
        I2C_Ack();
    }
    buf[13] = I2C_ReadByte();
    I2C_NAck();
    I2C_Stop();
    
    data->Accel_X = (buf[0] << 8) | buf[1];
    data->Accel_Y = (buf[2] << 8) | buf[3];
    data->Accel_Z = (buf[4] << 8) | buf[5];
    data->Gyro_X = (buf[8] << 8) | buf[9];
    data->Gyro_Y = (buf[10] << 8) | buf[11];
    data->Gyro_Z = (buf[12] << 8) | buf[13];
}

void MPU6050_ComplementaryFilter(MPU6050_Data *data, float dt)
{
    static float angle_yaw = 0.0f;
    
    float gyro_z = (data->Gyro_Z / 16.4f) - gyro_offset_z;
    angle_yaw += gyro_z * dt;
    
    if(angle_yaw > 180.0f) angle_yaw -= 360.0f;
    if(angle_yaw < -180.0f) angle_yaw += 360.0f;
    
    data->Yaw = angle_yaw;
}

void MPU6050_Calibrate(void)
{
    int32_t sum_gyro_z = 0;
    uint16_t i;
    MPU6050_Data temp_data;
    
    for(i = 0; i < 100; i++)
    {
        MPU6050_ReadData(&temp_data);
        sum_gyro_z += temp_data.Gyro_Z;
        Delay_us(10000);
    }
    
    gyro_offset_z = (sum_gyro_z / 100.0f) / 16.4f;
}
