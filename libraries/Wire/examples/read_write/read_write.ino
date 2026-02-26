// Example: Master Write and Read - compatible with standard Arduino libraries
// This shows how to write to an I2C device and read from it
#include <Wire.h>

#define I2C_ADDR 0x50 // Example: EEPROM address (adjust to your device)

void setup()
{
    Wire.begin();
    Serial.begin(115200);
    while (!Serial)
        ;
    delay(1000);
    Serial.println("I2C Master Read/Write Example");
    Serial.println("Writing test data...");
}

void loop()
{
    // Example 1: Write data to device
    // This pattern works with most Arduino I2C libraries:
    // - Adafruit sensors
    // - DFRobot modules
    // - Generic I2C EEPROMs
    // - LCD/OLED displays
    // etc.

    Wire.beginTransmission(I2C_ADDR);
    Wire.write(0x00); // Register/memory address
    Wire.write(0x42); // Data byte 1: 'B'
    Wire.write(0x43); // Data byte 2: 'C'
    Wire.write(0x44); // Data byte 3: 'D'
    uint8_t writeError = Wire.endTransmission();

    Serial.print("Write result: ");
    printI2CError(writeError);

    delay(100);

    // Example 2: Read data from device
    size_t bytesRead = Wire.requestFrom(I2C_ADDR, 3); // Request 3 bytes

    Serial.print("Read ");
    Serial.print(bytesRead);
    Serial.println(" bytes:");

    while (Wire.available())
    {
        uint8_t data = Wire.read();
        Serial.print("  0x");
        if (data < 16)
            Serial.print("0");
        Serial.println(data, HEX);
    }

    delay(2000);
}

void printI2CError(uint8_t error)
{
    switch (error)
    {
    case 0:
        Serial.println("OK");
        break;
    case 1:
        Serial.println("ERROR: Data too long for buffer");
        break;
    case 2:
        Serial.println("ERROR: NACK on address");
        break;
    case 3:
        Serial.println("ERROR: NACK on data");
        break;
    case 4:
        Serial.println("ERROR: Other error");
        break;
    case 5:
        Serial.println("ERROR: Timeout");
        break;
    default:
        Serial.println("ERROR: Unknown");
    }
}
