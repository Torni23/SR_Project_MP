#ifndef GYROSCOPE_H
#define GYROSCOPE_H

#include "main.h"

uint8_t Gyro_ReadRegister(SPI_HandleTypeDef *hspi, uint8_t reg);
uint8_t Gyro_Init(SPI_HandleTypeDef * hspi);


#endif
