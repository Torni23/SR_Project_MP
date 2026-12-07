#ifndef ACCELEROMETER_H
#define ACCELEROMETER_H

typedef struct {
    uint8_t xL;
    uint8_t yL;
    uint8_t zL;
    uint8_t xH;
    uint8_t yH;
    uint8_t zH;
} AccelerationData;

void accelerometer_init();

AccelerationData get_accelerometer_data();

#endif
