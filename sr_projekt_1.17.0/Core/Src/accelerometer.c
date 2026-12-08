#include "accelerometer.h"

void accelerometer_write(uint8_t address, uint8_t data) {
	if((address & 0b10000000) != 0)
		return;

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	// CTRL_REG1_A (20h) - general settings
	uint8_t conf_register_address = address;
	uint8_t conf_register_data = data;
	HAL_SPI_Transmit(&hspi2, &conf_register_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Transmit(&hspi2, &conf_register_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
}

uint8_t accelerometer_read(uint8_t address) {
	if((address & 0b10000000) == 0)
		return 0x00;

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	// CTRL_REG1_A (20h) - general settings
	uint8_t data_register_address = address;
	uint8_t output_register_data = 0x00;
	HAL_SPI_Transmit(&hspi2, &data_register_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Receive(&hspi2, &output_register_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);

	return output_register_data;
}


void accelerometer_init() {
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	// CTRL_REG1_A (20h) - general settings
	accelerometer_write(0x20, 0b00111111);

	// CTRL_REG2_A (21h) - high-pass filter settings
	accelerometer_write(0x21, 0b01000000);

	// CTRL_REG3_A (22h) - FIFO and interrupts
	accelerometer_write(0x22, 0b00000001);

	// CTRL_REG4_A (23h) - anti-aliasing: TEST LATER!!!!
	accelerometer_write(0x23, 0b00000111);

	// CTRL_REG5_A (23h) - debug, frequency of data updates per samples,
	accelerometer_write(0x24, 0x00);

}

AccelerationData get_accelerometer_data() {
	AccelerationData acc = {
	    .xL = 0x00,
	    .yL = 0x00,
	    .zL = 0x00,
		.xH = 0x00,
		.yH = 0x00,
		.zH = 0x00
	};

	uint8_t address = 0b10101000;
	acc.xL = accelerometer_read(address);
	acc.xH = accelerometer_read(++address);
	acc.yL = accelerometer_read(++address);
	acc.yH = accelerometer_read(++address);
	acc.zL = accelerometer_read(++address);
	acc.zH = accelerometer_read(++address);

	return acc;
}
