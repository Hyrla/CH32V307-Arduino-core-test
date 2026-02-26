#include <Wire.h>

void setup()
{
    Wire.begin();
    Serial.begin(115200);
    while (!Serial)
        ;
    delay(1000);
    Serial.println("I2C Scanner - Scanning for I2C devices...");
}

void loop()
{
    Wire.setTimeout(100); // Set short timeout for scanner

    Serial.println("\nScanning I2C bus...");
    int deviceCount = 0;

    for (uint8_t addr = 1; addr < 127; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t error = Wire.endTransmission();

        if (error == 0) // I2C_ERROR_OK
        {
            Serial.print("  Found device at 0x");
            if (addr < 16)
                Serial.print("0");
            Serial.println(addr, HEX);
            deviceCount++;
        }
        else if (error == 5) // I2C_ERROR_TIMEOUT
        {
            Serial.println("  Warning: I2C bus timeout");
            break;
        }
    }

    Serial.print("Total devices found: ");
    Serial.println(deviceCount);

    delay(5000);
}
