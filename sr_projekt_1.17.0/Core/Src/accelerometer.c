#include "accelerometer.h"

void Accel_Write(uint8_t address, uint8_t data) {
	if((address & 0b10000000) != 0)
		return;

	SPI2_SetDirection(SPI_DIRECTION_1LINE);
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	// CTRL_REG1_A (20h) - general settings
	uint8_t conf_register_address = address;
	uint8_t conf_register_data = data;
	HAL_SPI_Transmit(&hspi2, &conf_register_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Transmit(&hspi2, &conf_register_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
	SPI2_SetDirection(SPI_DIRECTION_2LINES);
}

uint8_t Accel_Read(uint8_t address) {
	if((address & 0b10000000) == 0)
		return 0x00;

	SPI2_SetDirection(SPI_DIRECTION_1LINE);
	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin

	// CTRL_REG1_A (20h) - general settings
	uint8_t data_register_address = address;
	uint8_t output_register_data = 0x00;
	HAL_SPI_Transmit(&hspi2, &data_register_address, SPI_DATA_LEN, SPI_TIMEOUT);
	HAL_SPI_Receive(&hspi2, &output_register_data, SPI_DATA_LEN, SPI_TIMEOUT);

	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
	SPI2_SetDirection(SPI_DIRECTION_2LINES);

	return output_register_data;
}


//void Accel_Init() {
//	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin
//
//	// CTRL_REG1_A (20h) - general settings
//	Accel_Write(0x20, 0b00111111);
//
//	// CTRL_REG3_A (22h) - interrupts
//	Accel_Write(0x22, 0b00000001);
//
//	// CTRL_REG4_A (23h) - SPI read/write mode, I2C disable
//	Accel_Write(0x23, 0b00000111);
////	HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_RESET); // choosing accelerometer pin
////
////	// CTRL_REG1_A (20h) - general settings
////	Accel_Write(0x20, 0b00111111);
////
////	// CTRL_REG2_A (21h) - high-pass filter settings
////	Accel_Write(0x21, 0b01000000);
////
////	// CTRL_REG3_A (22h) - FIFO and interrupts
////	Accel_Write(0x22, 0b00000001);
////
////	// CTRL_REG4_A (23h) - anti-aliasing: TEST LATER!!!!
////	Accel_Write(0x23, 0b00000111);
//}

void Accel_Init(void) {
    // 1. Stan spoczynkowy CS = HIGH przed pierwszą transmisją
    HAL_GPIO_WritePin(XL_CS_GPIO_Port, XL_CS_Pin, GPIO_PIN_SET);
    HAL_Delay(10);

    // 2. CTRL_REG4_A (23h) - najpierw włącz 3-wire SPI (SIM=1) i wyłącz I2C
    Accel_Write(0x23, 0b00000111);

    // 3. CTRL_REG1_A (20h) - wybudzenie (100 Hz), BDU=1, osie X/Y/Z włączone
    Accel_Write(0x20, 0b00111111);

    // 4. CTRL_REG3_A (22h) - przerwanie DRDY
    Accel_Write(0x22, 0b00000001);

    // 5. Czas na wygenerowanie pierwszej próbki (przy 100 Hz to min. 10 ms)
    HAL_Delay(20);
}

AccelerationData Accel_GetData() {
	AccelerationData acc = {
	    .xL = 0x00,
	    .yL = 0x00,
	    .zL = 0x00,
		.xH = 0x00,
		.yH = 0x00,
		.zH = 0x00
	};

	uint8_t address = 0b10101000;
	acc.xL = Accel_Read(address);
	acc.xH = Accel_Read(++address);
	acc.yL = Accel_Read(++address);
	acc.yH = Accel_Read(++address);
	acc.zL = Accel_Read(++address);
	acc.zH = Accel_Read(++address);

	return acc;
}

void SPI2_SetDirection(uint32_t direction) {
    if (hspi2.Init.Direction == direction) {
        return; // SPI2 już działa w wymaganym trybie
    }

    hspi2.Init.Direction = direction;
    if (HAL_SPI_Init(&hspi2) != HAL_OK) {
        Error_Handler();
    }
}
