#ifndef Wire_h
#define Wire_h

#include <inttypes.h>
#include "Stream.h"
#include "pins_arduino.h" // for PIN_WIRE_SDA/PIN_WIRE_SCL

#define BUFFER_LENGTH 32

class TwoWire : public Stream
{
public:
    TwoWire();

    void begin();
    void begin(uint8_t sda, uint8_t scl);
    void begin(uint8_t address); // slave not implemented
    void begin(uint8_t address, uint8_t sda, uint8_t scl);

    void beginTransmission(uint8_t address);
    uint8_t endTransmission(void);
    uint8_t endTransmission(uint8_t sendStop);

    size_t requestFrom(uint8_t address, size_t quantity, uint8_t sendStop = true);

    // set clock rate (in Hz) for I2C bus; 100000 default
    void setClock(uint32_t frequency);

    virtual size_t write(uint8_t data);
    virtual size_t write(const uint8_t *data, size_t quantity);
    virtual int available(void);
    virtual int read(void);
    virtual int peek(void);
    virtual void flush(void) {}

    void onReceive(void (*)(int)) {}
    void onRequest(void (*)(void)) {}

private:
    uint8_t rxBuffer[BUFFER_LENGTH];
    uint8_t rxBufferIndex;
    uint8_t rxBufferLength;

    uint8_t txBuffer[BUFFER_LENGTH];
    uint8_t txBufferIndex;
    uint8_t txBufferLength;

    uint8_t transmitting;
    uint8_t i2c_addr;

    uint8_t sdaPin;
    uint8_t sclPin;
};

extern TwoWire Wire;

#endif
