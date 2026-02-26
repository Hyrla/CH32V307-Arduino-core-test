// Toggle SCL and SDA as GPIO outputs for a physical check
// Use an oscilloscope or logic analyzer to confirm lines toggle

#include <Wire.h>

void setup()
{
    Serial.begin(115200);
    while (!Serial)
        ;
    Serial.println("I2C Toggle Pins - switch SDA/SCL to GPIO for testing");
    Serial.print("SDA pin (macro SDA): ");
    Serial.println(SDA);
    Serial.print("SCL pin (macro SCL): ");
    Serial.println(SCL);

    // Configure as outputs and drive low/high
    pinMode(SDA, OUTPUT);
    pinMode(SCL, OUTPUT);

    // Drive both lines high for idle (requires pull-ups); if external pull-ups present, set HIGH to let them pull
    digitalWrite(SDA, HIGH);
    digitalWrite(SCL, HIGH);

    delay(200);
}

void loop()
{
    // Toggle SCL 10 times; SDA static HIGH
    for (int i = 0; i < 10; i++)
    {
        digitalWrite(SCL, LOW);
        delay(50);
        digitalWrite(SCL, HIGH);
        delay(50);
    }

    Serial.println("Toggled SCL 10 times. If you see no toggles on the line, check wiring/pull-ups.");

    // Restore to Open-Drain I2C mode by reinitializing Wire
    pinMode(SDA, INPUT);
    pinMode(SCL, INPUT);
    Wire.begin();
    delay(2000);
}
