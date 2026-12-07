#include "accelerometer.h"

void accelerometer_init() {
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	// CTRL_REG1_A (20h) - general settings
	uint8_t conf_register_buffor1_address = 0x20;
	uint8_t conf_register_buffor1_data = 0b00111111;
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor1_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor1_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET);

	// CTRL_REG2_A (21h) - high-pass filter settings
	uint8_t conf_register_buffor2_address = 0x21;
	uint8_t conf_register_buffor2_data = 0b01000000;
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor2_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor2_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET);

	// CTRL_REG3_A (22h) - FIFO and interrupts
	uint8_t conf_register_buffor3_address = 0x22;
	uint8_t conf_register_buffor3_data = 0b00000001;
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor3_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor3_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET);

	// CTRL_REG4_A (23h) - anti-aliasing: TEST LATER!!!!
	uint8_t conf_register_buffor4_address = 0x23;
	uint8_t conf_register_buffor4_data = 0b00000111;
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor4_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor4_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET);

	// CTRL_REG5_A (23h) - debug, frequency of data updates per samples,
	uint8_t conf_register_buffor5_address = 0x24;
	uint8_t conf_register_buffor5_data = 0x00;
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor5_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Transmit(&hspi2, &conf_register_buffor5_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET); // un-choosing accelerometer pin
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

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	uint8_t x_axis_output_register_address = 0b10101001;
	uint8_t x_axis_output_register_data = 0x00;
	HAL_SPI_Transmit(&hspi2, &x_axis_output_register_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Receive(&hspi2, &x_axis_output_register_data, SPI_DATA_LEN, SPI_TIMEOUT);
	acc.xL = x_axis_output_register_data;

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET); // un-choosing accelerometer pin


	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	uint8_t y_axis_output_register_address = 0b10101011;
	uint8_t y_axis_output_register_data = 0x00;
	HAL_SPI_Transmit(&hspi2, &y_axis_output_register_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Receive(&hspi2, &y_axis_output_register_data, SPI_DATA_LEN, SPI_TIMEOUT);
	acc.yL = y_axis_output_register_data;

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET); // un-choosing accelerometer pin


	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	uint8_t z_axis_output_register_address = 0b10101101;
	uint8_t z_axis_output_register_data = 0x00;
	HAL_SPI_Transmit(&hspi2, &z_axis_output_register_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Receive(&hspi2, &z_axis_output_register_data, SPI_DATA_LEN, SPI_TIMEOUT);
	acc.zL = z_axis_output_register_data;

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
	return acc;
}
