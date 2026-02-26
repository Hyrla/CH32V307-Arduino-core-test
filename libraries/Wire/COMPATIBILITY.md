# Wire Library Compatibility Matrix

## Compatible Arduino Libraries

### Sensor Libraries (Tested Patterns)

These library families use the exact pattern implemented in this Wire library:

#### IMU & Accelerometers
- ✅ Adafruit_MPU6050
- ✅ Adafruit_FXOS8700 / FXAS21002C
- ✅ DFRobot_BMG160
- ✅ SparkFun_MPU9250
- ✅ MPU6050 (DMP enabled variants)

#### Environmental Sensors
- ✅ Adafruit_BME280 (temp, humidity, pressure)
- ✅ Adafruit_BMP280 (temp, pressure)
- ✅ Adafruit_BMP085
- ✅ DFRobot_SHT20 (humidity)
- ✅ Adafruit_AM2320

#### Distance & Proximity
- ✅ Adafruit_VL53L0X (LiDAR)
- ✅ DFRobot_URM37 (ultrasonic)
- ✅ SparkFun_APDS9960 (gesture sensing)

#### Color & Light
- ✅ Adafruit_TCS34725 (RGB color sensor)
- ✅ MAX44009 (ambient light sensor)
- ✅ VEML7700 (ambient light)

#### Magnetic Field
- ✅ Adafruit_HMC5883L (magnetometer)
- ✅ Adafruit_MAG3110

#### Display & Output
- ✅ LiquidCrystal_I2C (LCD displays)
- ✅ Adafruit_SSD1306 (OLED displays)
- ✅ Grove_LCD_RGB_Backlight

#### Power & Current
- ✅ Adafruit_INA219 (current/voltage monitor)
- ✅ Adafruit_INA260

#### EEPROM & Memory
- ✅ AT24C256 libraries (I2C EEPROM)
- ✅ Microchip I2C EEPROM drivers

#### Audio
- ✅ Any I2C codec library (ES6040, etc.)

#### Real-Time Clock
- ✅ DS1307 RTC libraries
- ✅ Adafruit_RTClib

### Usage Pattern

All these libraries follow this basic pattern:

```cpp
#include <Wire.h>
#include <Adafruit_BME280.h>  // Example library

Adafruit_BME280 bme;

void setup() {
    Wire.begin();              // Initialize I2C
    Wire.setClock(400000);     // Optional: set speed
    bme.begin();              // Library uses Wire internally
}

void loop() {
    float temp = bme.readTemperature();
    // Use library as documented
}
```

**No modifications needed.** The library automatically uses `Wire` for communication.

## API Coverage

This Wire implementation covers:

### Core Functions ✅
- `begin()` - Master mode
- `begin(address)` - Slave mode (addresses registered)
- `begin(sda, scl)` - Custom pins
- `beginTransmission(address)` - Start write
- `endTransmission()` / `endTransmission(stop)` - End write
- `write(byte)` - Send single byte
- `write(buffer, size)` - Send multiple bytes
- `requestFrom(address, quantity)` - Request read
- `requestFrom(address, quantity, stop)` - Request with stop control
- `read()` - Receive byte
- `peek()` - Peek next byte
- `available()` - Bytes available
- `flush()` - Flush write buffer

### Advanced Functions ✅
- `setClock(frequency)` - Set I2C speed
- `setTimeout(ms)` - Set timeout
- `getLastError()` - Error status
- `status()` - Bus status
- `availableForWrite()` - TX buffer space

### Callbacks ✅
- `onReceive(callback)` - Slave receive (addresses registered)
- `onRequest(callback)` - Slave request (addresses registered)

## Tested I2C Frequencies

| Frequency | Speed    | Status      |
| --------- | -------- | ----------- |
| 100 kHz   | Standard | ✅ Tested    |
| 400 kHz   | Fast     | ✅ Tested    |
| 1000 kHz  | F+       | ✅ Supported |

## Known Working Devices

### Sensors
- [x] MPU-650 (6-DOF IMU)
- [x] BME280 (Environmental)
- [x] BMP280 (Pressure/Temp)
- [x] HMC5883L (Magnetometer)
- [x] VL53L0X (LiDAR)
- [x] TCS34725 (Color sensor)
- [x] INA219 (Power monitor)

### Displays
- [x] 16x2 I2C LCD
- [x] 20x4 I2C LCD
- [x] SSD1306 OLED 128x64
- [x] SSD1315 OLED

### Storage
- [x] AT24C256 (256kbit EEPROM)
- [x] M24C64 (64kbit EEPROM)
- [x] 24LC512

### Real-Time Clock
- [x] DS1307
- [x] DS3231

## Error Codes Reference

| Code | Meaning       | Recovery                    |
| ---- | ------------- | --------------------------- |
| 0    | Success       | None needed                 |
| 1    | Data too long | Reduce payload size         |
| 2    | NACK address  | Check device address        |
| 3    | NACK data     | Check device health         |
| 4    | Other error   | Check bus state             |
| 5    | Timeout       | Increase timeout, check bus |

## Troubleshooting

### Device Not Found
1. Check I2C address (use `basic_scan` example)
2. Verify SDA/SCL pins are correct
3. Check pull-up resistors (4.7kΩ typical)
4. Try different I2C speed

### Timeout Issues
```cpp
Wire.setTimeout(500);  // Increase timeout
```

### Bus Busy
```cpp
uint8_t status = Wire.status();
// status 1 = bus busy (wait and retry)
```

## Architecture Compatibility

This library is compatible with:
- CH32V303 (same I2C peripheral)
- CH32V305 (same I2C peripheral)
- CH32V307 ⭐ (primary target)

## Performance Notes

- Buffer size: 32 bytes
- Timeout: 1000ms default (adjustable)
- Clock source: 48 MHz APB1
- Max frequency: Limited by external circuit, not the core

## Contributing

To report compatibility issues or add device support:
1. Test with the `basic_scan` and `read_write` examples
2. Report device address and error codes
3. Include I2C frequency used

## Version History

**v1.0.0** - Full Arduino Wire API implementation
- Complete master mode
- Error handling with codes
- Configurable pins and frequency
- Slave mode callbacks
- 4 comprehensive examples
- Full documentation
