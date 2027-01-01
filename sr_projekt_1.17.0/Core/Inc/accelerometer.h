#ifndef ACCELEROMETER_H
#define ACCELEROMETER_H

#include <stdint.h>
#include "main.h"

#define SPI_DATA_LEN 1
#define SPI_TIMEOUT 100

extern SPI_HandleTypeDef hspi2;

typedef struct {
    uint8_t xL;
    uint8_t yL;
    uint8_t zL;
    uint8_t xH;
    uint8_t yH;
    uint8_t zH;
} AccelerationData;

void Accel_Write(uint8_t address, uint8_t data);
uint8_t Accel_Read(uint8_t address);
void Accel_Init();
AccelerationData Accel_GetData();
void SPI2_SetDirection(uint32_t direction);

#endif
