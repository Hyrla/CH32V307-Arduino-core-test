#ifndef Wire_h
#define Wire_h

#include <inttypes.h>
#include "Stream.h"
#include "pins_arduino.h" // for PIN_WIRE_SDA/PIN_WIRE_SCL

#define BUFFER_LENGTH 32

// Error codes returned by endTransmission()
#define I2C_ERROR_OK 0      // success
#define I2C_ERROR_ADDR 1    // data too long to fit in transmit buffer
#define I2C_ERROR_NACK 2    // received NACK on transmit of address
#define I2C_ERROR_DATA 3    // received NACK on transmit of data
#define I2C_ERROR_OTHER 4   // other error
#define I2C_ERROR_TIMEOUT 5 // bus timeout

// I2C frequency definitions
#define I2C_100KHZ 100000
#define I2C_400KHZ 400000
#define I2C_1MHZ 1000000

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
    void end();

    // Configure buffer capacity for RX/TX (default BUFFER_LENGTH)
    bool setBufferSize(size_t newSize);
    uint32_t getClock(void);

    // requestFrom with optional sendStop parameter
    size_t requestFrom(uint8_t address, size_t quantity);
    size_t requestFrom(uint8_t address, size_t quantity, uint8_t sendStop);
    // for compatibility with some libraries (10-bit addresses)
    size_t requestFrom(uint8_t address, size_t quantity, uint32_t iaddress, uint8_t isize, uint8_t sendStop);

    // set clock rate (in Hz) for I2C bus; 100000 default
    void setClock(uint32_t frequency);

    virtual size_t write(uint8_t data);
    virtual size_t write(const uint8_t *data, size_t quantity);
    virtual int available(void);
    virtual int read(void);
    virtual int peek(void);
    virtual void flush(void);

    // Slave mode callbacks
    void onReceive(void (*function)(int));
    void onRequest(void (*function)(void));

    // Get error status
    uint8_t getLastError(void) { return lastError; }
    uint8_t status(void);

    // Set/get timeout value (in milliseconds)
    void setTimeout(uint16_t timeout);
    uint16_t getTimeout(void) { return i2c_timeout; }

private:
    uint8_t *rxBuffer;
    size_t rxBufferIndex;
    size_t rxBufferLength;

    uint8_t *txBuffer;
    size_t txBufferIndex;
    size_t txBufferLength;
    size_t buffer_capacity;

    uint8_t transmitting;
    uint8_t i2c_addr;
    uint8_t i2c_slave_addr;
    bool nonStop;

    uint8_t sdaPin;
    uint8_t sclPin;

    uint16_t i2c_timeout;   // timeout in milliseconds, default 1000
    uint8_t lastError;      // last error code
    uint32_t i2c_frequency; // current I2C bus frequency

    // Slave mode callbacks
    void (*user_onReceive)(int);
    void (*user_onRequest)(void);

    // Helper functions
    uint8_t i2c_wait_event(uint32_t event);
    void i2c_stop(void);
};

extern TwoWire Wire;

#endif
