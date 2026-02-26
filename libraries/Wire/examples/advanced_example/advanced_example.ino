// Advanced I2C Example - error handling, timeouts, different frequencies
// Shows how to handle various I2C scenarios properly
#include <Wire.h>

#define I2C_SCAN_INTERVAL 10000 // Rescan every 10 seconds
#define DEFAULT_TIMEOUT_MS 100

void setup()
{
    Wire.begin();
    Wire.setTimeout(DEFAULT_TIMEOUT_MS);
    Serial.begin(115200);
    while (!Serial)
        ;
    delay(1000);

    Serial.println("========================================");
    Serial.println("CH32V307 Advanced I2C Example");
    Serial.println("========================================");

    // Try different I2C speeds
    Serial.println("\nTesting different I2C frequencies...");
    testI2CSpeed(I2C_100KHZ);
    delay(500);
    testI2CSpeed(I2C_400KHZ);
    delay(500);

    // Reset to 100kHz for normal operation
    Wire.setClock(I2C_100KHZ);
    Serial.println("\nReverted to 100kHz for normal operation");
}

void loop()
{
    Serial.println("\n--- Performing I2C Bus Status Check ---");
    checkBusStatus();
    scanDevices();
    delay(I2C_SCAN_INTERVAL);
}

void testI2CSpeed(uint32_t frequency)
{
    Wire.setClock(frequency);
    Serial.print("Testing at ");
    Serial.print(frequency);
    Serial.println(" Hz...");

    // Try to scan with this frequency
    int foundCount = 0;
    for (uint8_t addr = 1; addr < 127; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t error = Wire.endTransmission();
        if (error == 0)
        {
            foundCount++;
        }
    }
    Serial.print("  Found ");
    Serial.print(foundCount);
    Serial.println(" devices");
}

void checkBusStatus()
{
    uint8_t status = Wire.status();

    Serial.print("Bus Status: ");
    switch (status)
    {
    case 0:
        Serial.println("IDLE");
        break;
    case 1:
        Serial.println("BUSY");
        break;
    case 2:
        Serial.println("TRANSMITTING");
        break;
    case 3:
        Serial.println("DATA AVAILABLE");
        break;
    default:
        Serial.println("UNKNOWN");
    }

    uint8_t lastError = Wire.getLastError();
    if (lastError != 0)
    {
        Serial.print("Last Error: ");
        printErrorCode(lastError);
    }
}

void scanDevices()
{
    Serial.println("\nScanning for I2C devices:");
    int deviceCount = 0;

    for (uint8_t addr = 1; addr < 127; addr++)
    {
        Wire.beginTransmission(addr);
        uint8_t error = Wire.endTransmission();

        if (error == 0)
        {
            Serial.print("  Device at 0x");
            if (addr < 16)
                Serial.print("0");
            Serial.print(addr, HEX);

            // Try a test read to determine device type
            // (this is just an example pattern)
            size_t bytesAvailable = Wire.requestFrom(addr, 1, false);
            if (bytesAvailable > 0)
            {
                Serial.print(" (responsive, ");
                Serial.print(bytesAvailable);
                Serial.println(" bytes)");
            }
            else
            {
                Serial.println(" (write-only)");
            }
            deviceCount++;
        }
        else if (error == 5)
        {
            Serial.println("  Timeout during scan - stopping");
            break;
        }
    }

    if (deviceCount == 0)
    {
        Serial.println("  No devices found on I2C bus");
    }
    else
    {
        Serial.print("  Total: ");
        Serial.print(deviceCount);
        Serial.println(" device(s)");
    }
}

void printErrorCode(uint8_t error)
{
    switch (error)
    {
    case 0:
        Serial.println("OK");
        break;
    case 1:
        Serial.println("DATA_TOO_LONG");
        break;
    case 2:
        Serial.println("NACK_ADDRESS");
        break;
    case 3:
        Serial.println("NACK_DATA");
        break;
    case 4:
        Serial.println("OTHER_ERROR");
        break;
    case 5:
        Serial.println("TIMEOUT");
        break;
    default:
        Serial.println("UNKNOWN_ERROR");
    }
}

// Example pattern compatible with Adafruit libraries
void compatibilityExample()
{
    // Standard Arduino pattern used by thousands of libraries:

    uint8_t reg = 0x0F; // Some register address
    uint8_t value = 0x42;

    // Write pattern (used by Adafruit, DFRobot, etc.)
    Wire.beginTransmission(0x68);
    Wire.write(reg);
    Wire.write(value);
    Wire.endTransmission();

    // Read pattern
    Wire.beginTransmission(0x68);
    Wire.write(reg);
    Wire.endTransmission(false); // Repeated START
    Wire.requestFrom(0x68, 1);   // Read 1 byte

    if (Wire.available())
    {
        uint8_t readValue = Wire.read();
        // Process value
    }
}
