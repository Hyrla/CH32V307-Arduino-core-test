#include <Wire.h>

void setup()
{
    Serial.begin(115200);
    while (!Serial)
        ;
    Serial.println("I2C Debug - scanner with error reporting");

    Wire.begin();
    Wire.setTimeout(200);
    Serial.print("Default SDA pin: ");
    Serial.println(SDA);
    Serial.print("Default SCL pin: ");
    Serial.println(SCL);
}

void loop()
{
    Serial.println("\nScanning I2C addresses 0x03..0x77");
    for (uint8_t addr = 3; addr < 0x78; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t err = Wire.endTransmission();
        if (err == 0)
        {
            Serial.print("Device at 0x");
            if (addr < 16)
                Serial.print('0');
            Serial.print(addr, HEX);
            Serial.print("  (OK)");
            Serial.println();
        }
        else if (err == I2C_ERROR_TIMEOUT)
        {
            Serial.println("Timeout while probing bus - aborting scan");
            break;
        }
        else
        {
            // Uncomment to see every error
            // Serial.print("Addr 0x"); Serial.print(addr, HEX); Serial.print(" -> err="); Serial.println(err);
        }
    }

    Serial.print("Last error code: ");
    Serial.println(Wire.getLastError());
    delay(3000);
}
