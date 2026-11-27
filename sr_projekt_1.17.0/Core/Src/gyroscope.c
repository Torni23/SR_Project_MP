#include "gyroscope.h"

#define WHO_AM_I_REG 0x0F
#define CTRL_REG1 0x20
#define CTRL_REG4 0x23
#define OUT_X_L 0x28
#define OUT_X_H 0x29
#define OUT_Y_L 0x2A
#define OUT_Y_H 0x2B
#define OUT_Z_L 0x2C
#define OUT_Z_H 0x2D

// Tymczasowo, potencjalnie później można dodać wybór ilości dps, a tym samym sensitivity się zmieni
#define SENSITIVITY 0.00875f

uint8_t Gyro_ReadRegister(SPI_HandleTypeDef *hspi, uint8_t reg){
	// Logiczne 1 dla 7 bitu (MSB) oznacza odczyt. Resztę zostawiamy bez zmian (zastosowanie maski)
	uint8_t tx_data = reg | 0x80;
	uint8_t rx_data = 0;

	HAL_GPIO_WritePin(GYRO_CS_GPIO_Port, GYRO_CS_Pin, GPIO_PIN_RESET);

	HAL_SPI_Transmit(hspi, & tx_data, 1, HAL_MAX_DELAY);
	HAL_SPI_Receive(hspi, & rx_data, 1, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(GYRO_CS_GPIO_Port, GYRO_CS_Pin, GPIO_PIN_SET);

	return rx_data;

}

void Gyro_WriteRegister(SPI_HandleTypeDef *hspi, uint8_t reg, uint8_t data){
	uint8_t tx_data[2];
	// Logiczne 0 dla 7 bitu (MSB) oznacza zapis. Resztę zostawiamy bez zmian (zastosowanie maski)
	tx_data[0] = reg & 0x7F;
	tx_data[1] = data;
	HAL_GPIO_WritePin(GYRO_CS_GPIO_Port, GYRO_CS_Pin, GPIO_PIN_RESET);
	HAL_SPI_Transmit(hspi, & tx_data, 2, HAL_MAX_DELAY);
	HAL_GPIO_WritePin(GYRO_CS_GPIO_Port, GYRO_CS_Pin, GPIO_PIN_SET);
}

void Gyro_GetData(SPI_HandleTypeDef *hspi, Gyro_Data_s *Gyro_Data){
	uint8_t x_low = Gyro_ReadRegister(hspi, OUT_X_L);
	uint8_t x_high = Gyro_ReadRegister(hspi, OUT_X_H);
	uint8_t y_low = Gyro_ReadRegister(hspi, OUT_Y_L);
	uint8_t y_high = Gyro_ReadRegister(hspi, OUT_Y_H);
	uint8_t z_low = Gyro_ReadRegister(hspi, OUT_Z_L);
	uint8_t z_high = Gyro_ReadRegister(hspi, OUT_Z_H);

	// Najpierw rzutujemy na uint16_t, potem przesuwamy o 8 bitów w lewo (są teraz bitami 8-15)
	// Następnie sumą bitową (|) dodajemy młodsze bity 0-7
	// Całość rzutujemy jako int16_t, żeby wiedzieć w którą stronę jest obrót
	Gyro_Data->x_raw = (int16_t)(((uint16_t)x_high) << 8 | x_low);
	Gyro_Data->y_raw = (int16_t)(((uint16_t)y_high) << 8 | y_low);
	Gyro_Data->z_raw = (int16_t)(((uint16_t)z_high) << 8 | z_low);

	Gyro_Data->dps_x = (float) Gyro_Data->x_raw * SENSITIVITY;
	Gyro_Data->dps_y = (float) Gyro_Data->y_raw * SENSITIVITY;
	Gyro_Data->dps_z = (float) Gyro_Data->z_raw * SENSITIVITY;
}

uint8_t Gyro_Init(SPI_HandleTypeDef *hspi) {
	uint8_t who_am_i = Gyro_ReadRegister(hspi, WHO_AM_I_REG);
	if (who_am_i== 0xD4){
		// Normal mode, Z axis enabled, Y axis enabled, X axis enabled
		Gyro_WriteRegister(hspi, CTRL_REG1, 0x0F);
		// 0x00 to wartość początkowa tego rejestru, ale może być chęć zmiany dps (degrees per second)
		// Są za to odpowiedzialne bity 2 i 1
		Gyro_WriteRegister(hspi, CTRL_REG4, 0x00);
	}
	return who_am_i;
}

