#ifndef MBED_GP2Y0E03_H
#define MBED_GP2Y0E03_H

#include "mbed.h"

class GP2Y0E03
{
public:
    GP2Y0E03(I2C* i2c, uint8_t address);
    float rd();
    uint16_t getDistance();
    bool getImageSensorData(uint32_t *data, size_t dataSize, size_t *dataSizeActual);
    
private:
    I2C *i2c;
    uint8_t address;

    void read(uint8_t regAddress, uint8_t *data, size_t dataSize);
    void write(uint8_t regAddress, uint8_t data);
    
};

#endif
