#ifndef GYROSCOPE_H
#define GYROSCOPE_H

#include "main.h"

typedef struct {
	int16_t x_raw;
	int16_t y_raw;
	int16_t z_raw;
	float dps_x;
	float dps_y;
	float dps_z;
} Gyro_Data_s;

typedef enum {
	GYRO_FS_250 = 0,
	GYRO_FS_500 = 1,
	GYRO_FS_2000 = 2
} Gyro_Chosen_DPS_t;

uint8_t Gyro_ReadRegister(SPI_HandleTypeDef *hspi, uint8_t reg);
void Gyro_WriteRegister(SPI_HandleTypeDef *hspi, uint8_t reg, uint8_t data);
void Gyro_GetData(SPI_HandleTypeDef *hspi, Gyro_Data_s *Gyro_Data);
uint8_t Gyro_Init(SPI_HandleTypeDef * hspi);


#endif
