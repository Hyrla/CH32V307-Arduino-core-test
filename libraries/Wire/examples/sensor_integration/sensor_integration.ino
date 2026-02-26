// Sensor Integration Example
// Shows how this Wire library works with standard Arduino sensor libraries
// (MPU6050, BME280, etc.)
#include <Wire.h>

// Reference implementation without external libraries
// This pattern is used by Adafruit, DFRobot, and countless Arduino libraries

#define SENSOR_ADDR 0x68 // MPU-6050 example address

// Sensor configuration
#define REG_POWER_MGMT_1 0x6B
#define REG_ACCEL_XOUT_H 0x3B

void setup()
{
    // Standard Wire initialization
    Wire.begin();
    Wire.setClock(I2C_400KHZ); // Use fast mode for sensors

    Serial.begin(115200);
    while (!Serial)
        ;
    delay(1000);

    Serial.println("Sensor Integration Example");
    Serial.println("Initializing sensor...");

    // Initialize sensor - standard pattern used by all Arduino libraries
    initializeSensor();
}

void loop()
{
    // Read sensor data
    int16_t accelX = readRegister16(SENSOR_ADDR, REG_ACCEL_XOUT_H);

    Serial.print("Accel X: ");
    Serial.println(accelX);

    delay(500);
}

void initializeSensor()
{
    // This pattern is identical to what Adafruit_MPU6050 uses internally:

    // Wake up sensor (clear sleep bit)
    writeRegister(SENSOR_ADDR, REG_POWER_MGMT_1, 0x00);

    delay(100);

    // Verify sensor is responding
    uint8_t whoAmI = readRegister(SENSOR_ADDR, 0x75);

    Serial.print("Sensor WHO_AM_I: 0x");
    Serial.println(whoAmI, HEX);

    if (whoAmI == 0x68)
    {
        Serial.println("Sensor found and initialized!");
    }
    else
    {
        Serial.println("Sensor not responding!");
    }
}

// Helper functions - these are the patterns used in ALL Arduino I2C libraries

// Write a single register
void writeRegister(uint8_t addr, uint8_t reg, uint8_t value)
{
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.write(value);
    uint8_t error = Wire.endTransmission();
    if (error != 0)
    {
        Serial.print("Write error: ");
        Serial.println(error);
    }
}

// Read a single register
uint8_t readRegister(uint8_t addr, uint8_t reg)
{
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.endTransmission(false); // Repeated START (important!)

    Wire.requestFrom(addr, 1);

    uint8_t value = 0;
    if (Wire.available())
    {
        value = Wire.read();
    }

    return value;
}

// Read a 16-bit register (big-endian)
int16_t readRegister16(uint8_t addr, uint8_t reg)
{
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.endTransmission(false); // Repeated START

    Wire.requestFrom(addr, 2);

    int16_t value = 0;
    if (Wire.available() >= 2)
    {
        uint8_t high = Wire.read();
        uint8_t low = Wire.read();
        value = ((int16_t)high << 8) | low;
    }

    return value;
}

// Read multiple registers - common pattern for sensor data
void readRegisters(uint8_t addr, uint8_t reg, uint8_t *buffer, uint8_t len)
{
    Wire.beginTransmission(addr);
    Wire.write(reg);
    Wire.endTransmission(false); // Repeated START

    size_t bytesRead = Wire.requestFrom(addr, len);

    for (size_t i = 0; i < bytesRead && i < len; i++)
    {
        if (Wire.available())
        {
            buffer[i] = Wire.read();
        }
    }
}

/*
 * COMPATIBILITY NOTES:
 *
 * This example demonstrates that the Wire library implementation
 * follows the exact Arduino API pattern. The helper functions shown
 * above (writeRegister, readRegister, etc.) are used identically in:
 *
 * - Adafruit Libraries:
 *   - Adafruit_MPU6050
 *   - Adafruit_BME280
 *   - Adafruit_BMP280
 *   - Adafruit_LPS35HW
 *   - Adafruit_VL53L0X
 *   - etc.
 *
 * - DFRobot Libraries:
 *   - DFRobot_BME280
 *   - DFRobot_MPU6050
 *   - etc.
 *
 * - SparkFun Libraries
 *
 * - Countless Arduino community libraries
 *
 * Because our Wire.h implements the full Arduino API, you can simply
 * #include any standard I2C library and it will work without modification.
 */
