#include "gyroscope.h"


uint8_t Gyro_ReadRegister(SPI_HandleTypeDef *hspi, uint8_t reg){
	uint8_t tx_data = reg | 0x80; // logiczne 1 dla 7 bitu (MSB) oznacza odczyt
	uint8_t rx_data = 0;

	HAL_GPIO_WritePin(GYRO_CS_GPIO_Port, GYRO_CS_Pin, GPIO_PIN_RESET);

	HAL_SPI_Transmit(hspi, & tx_data, 1, HAL_MAX_DELAY);
	HAL_SPI_Receive(hspi, & rx_data, 1, HAL_MAX_DELAY);

	HAL_GPIO_WritePin(GYRO_CS_GPIO_Port, GYRO_CS_Pin, GPIO_PIN_SET);

	return rx_data;

}

uint8_t Gyro_Init(SPI_HandleTypeDef *hspi) {
	uint8_t who_am_i_reg = Gyro_ReadRegister(hspi, 0x0F);
	return who_am_i_reg;
}

