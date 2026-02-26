# Wire Library for CH32V307 Arduino Core

Complete I2C/TWI (Two Wire Interface) library implementation compatible with Arduino standard Wire API.

## Features

✅ **Full Arduino Compatibility** - Works with any library that uses the `Wire` class
- Adafruit sensor libraries (BME280, MPU6050, etc.)
- DFRobot modules
- Generic I2C EEPROM/Flash chips
- LCD/OLED displays with I2C interface
- And thousands of other Arduino sketches

✅ **Master Mode** (Full implementation)
- `begin()` / `begin(sda, scl)` - Initialize I2C bus
- `beginTransmission(address)` / `endTransmission(sendStop)` - Write operations
- `requestFrom(address, quantity)` / `requestFrom(address, quantity, sendStop)` - Read operations
- `write()` - Send bytes (buffered)
- `read()` - Receive bytes
- `available()` - Check received data

✅ **Error Handling**
- Proper error codes returned by `endTransmission()`:
  - `0` - Success (I2C_ERROR_OK)
  - `1` - Data too long (I2C_ERROR_ADDR)
  - `2` - NACK on address (I2C_ERROR_NACK)
  - `3` - NACK on data (I2C_ERROR_DATA)
  - `4` - Other error (I2C_ERROR_OTHER)
  - `5` - Timeout (I2C_ERROR_TIMEOUT)

✅ **Advanced Configuration**
- `setClock(frequency)` - Set I2C bus frequency (100kHz, 400kHz, 1MHz, etc.)
- `setTimeout(ms)` - Set timeout value (default 1000ms)
- `status()` - Get current bus status

✅ **Bus Control**
- `flush()` - Flush transmit buffer
- `getLastError()` - Get last error code
- `peak()` - Peek at next byte without consuming
- `availableForWrite()` - Check TX buffer space

🔄 **Slave Mode** (Callback support)
- `begin(address)` / `begin(address, sda, scl)` - Configure as slave
- `onReceive(callback)` - Register receive interrupt handler
- `onRequest(callback)` - Register request interrupt handler

## Default Pins

- **SDA**: PB7
- **SCL**: PB6

Alternative pins (with I2C1 remapping):
- **SDA**: PB9
- **SCL**: PB8

Can be changed via `Wire.begin(customSDA, customSCL)`

## I2C Frequencies

Predefined constants:
```cpp
#define I2C_100KHZ  100000
#define I2C_400KHZ  400000
#define I2C_1MHZ    1000000
```

## Usage Examples

### Basic Write
```cpp
#include <Wire.h>

// Write to device at address 0x50
Wire.begin();
Wire.beginTransmission(0x50);
Wire.write(0x00);    // Address
Wire.write(0x42);    // Data
uint8_t error = Wire.endTransmission();
```

### Basic Read
```cpp
// Read from device at address 0x50
size_t bytesRead = Wire.requestFrom(0x50, 2);
if (bytesRead == 2) {
    uint8_t byte1 = Wire.read();
    uint8_t byte2 = Wire.read();
}
```

### Change Frequency
```cpp
Wire.setClock(400000);  // 400 kHz (Fast mode)
```

### Error Handling
```cpp
Wire.beginTransmission(0x68);
Wire.write(data, sizeof(data));
uint8_t error = Wire.endTransmission();

switch(error) {
    case 0: break;  // OK
    case 2: Serial.println("Device not found"); break;
    case 5: Serial.println("I2C Timeout"); break;
}
```

### Using with Standard Arduino Libraries

The Wire library is fully compatible with standard Arduino I2C libraries. Example with a sensor:

```cpp
// This works with Adafruit BME280 library, etc.
#include <Wire.h>
#include <Adafruit_BME280.h>

Adafruit_BME280 bme;

void setup() {
    Wire.begin();  // Standard initialization
    bme.begin(0x77);  // Uses Wire internally
}

void loop() {
    float temp = bme.readTemperature();
    // ...
}
```

## Buffer Sizes

- TX Buffer: 32 bytes (I2C_BUFFER_LENGTH)
- RX Buffer: 32 bytes

Larger transfers must be split into multiple transactions.

## Known Limitations

- Slave mode interrupt handlers are registered but not yet interrupt-driven
- 10-bit addressing not fully supported (placeholder function present)
- Maximum data payload: 32 bytes per transaction

## Hardware Notes

The CH32V307 I2C peripheral (I2C1) is configured for:
- Standard mode (100 kHz) and Fast mode (400 kHz)
- 7-bit addressing (primary)
- Open-drain GPIO configuration (automatic)
- Hardware ACK/NACK control

## Testing

See the examples folder:
- `basic_scan/` - I2C device scanner
- `read_write/` - Simple read/write patterns
- `advanced_example/` - Error handling and advanced features

## Compatibility Notes

This implementation follows Arduino's `Wire.h` specification and should work with:
- ✅ Standard Arduino sketches
- ✅ Adafruit libraries
- ✅ DFRobot libraries
- ✅ SparkFun libraries
- ✅ Custom I2C libraries using standard patterns
- ✅ Libraries expecting begin()/beginTransmission()/endTransmission() pattern

## Technical Details

- **I2C Peripheral**: I2C1
- **Timeout**: 1000ms default (configurable)
- **Clock Source**: 48 MHz APB1
- **GPIO Mode**: Alternate Function Open-Drain (AF_OD)

## API Reference

See [Wire.h](src/Wire.h) for complete function declarations.
