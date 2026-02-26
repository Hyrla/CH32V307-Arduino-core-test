#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#define INT_PORT_A 0
#define INT_PORT_B 1
#define INT_PORT_C 2
#define INT_PORT_D 3
#define INT_PORT_E 4

#define WCH_PIN(port, pin) (((port) << 4u) | (pin))
#define WCH_GET_PIN_NUM(wch_pin) ((wch_pin) & 0xfu)
#define WCH_GET_PORT_NUM(wch_pin) ((wch_pin) >> 4u)

// default I2C (Wire) pins -- changeable by begin(sda,scl)
#define PIN_WIRE_SDA PB7
#define PIN_WIRE_SCL PB6
static const uint8_t SDA = PIN_WIRE_SDA;
static const uint8_t SCL = PIN_WIRE_SCL;

// Port A (INT_PORT_A = 0) - 16 pins
#define PA0 WCH_PIN(INT_PORT_A, 0)
#define PA1 WCH_PIN(INT_PORT_A, 1)
#define PA2 WCH_PIN(INT_PORT_A, 2)
#define PA3 WCH_PIN(INT_PORT_A, 3)
#define PA4 WCH_PIN(INT_PORT_A, 4)
#define PA5 WCH_PIN(INT_PORT_A, 5)
#define PA6 WCH_PIN(INT_PORT_A, 6)
#define PA7 WCH_PIN(INT_PORT_A, 7)
#define PA8 WCH_PIN(INT_PORT_A, 8)
#define PA9 WCH_PIN(INT_PORT_A, 9)
#define PA10 WCH_PIN(INT_PORT_A, 10)
#define PA11 WCH_PIN(INT_PORT_A, 11)
#define PA12 WCH_PIN(INT_PORT_A, 12)
#define PA13 WCH_PIN(INT_PORT_A, 13)
#define PA14 WCH_PIN(INT_PORT_A, 14)
#define PA15 WCH_PIN(INT_PORT_A, 15)

// I2C pins recorded for hardware serial fallback (already defined above)

// Port B (INT_PORT_B = 1) - 16 pins
#define PB0 WCH_PIN(INT_PORT_B, 0)
#define PB1 WCH_PIN(INT_PORT_B, 1)
#define PB2 WCH_PIN(INT_PORT_B, 2)
#define PB3 WCH_PIN(INT_PORT_B, 3)
#define PB4 WCH_PIN(INT_PORT_B, 4)
#define PB5 WCH_PIN(INT_PORT_B, 5)
#define PB6 WCH_PIN(INT_PORT_B, 6)
#define PB7 WCH_PIN(INT_PORT_B, 7)
#define PB8 WCH_PIN(INT_PORT_B, 8)
#define PB9 WCH_PIN(INT_PORT_B, 9)
#define PB10 WCH_PIN(INT_PORT_B, 10)
#define PB11 WCH_PIN(INT_PORT_B, 11)
#define PB12 WCH_PIN(INT_PORT_B, 12)
#define PB13 WCH_PIN(INT_PORT_B, 13)
#define PB14 WCH_PIN(INT_PORT_B, 14)
#define PB15 WCH_PIN(INT_PORT_B, 15)

// Port C (INT_PORT_C = 2) - 16 pins
#define PC0 WCH_PIN(INT_PORT_C, 0)
#define PC1 WCH_PIN(INT_PORT_C, 1)
#define PC2 WCH_PIN(INT_PORT_C, 2)
#define PC3 WCH_PIN(INT_PORT_C, 3)
#define PC4 WCH_PIN(INT_PORT_C, 4)
#define PC5 WCH_PIN(INT_PORT_C, 5)
#define PC6 WCH_PIN(INT_PORT_C, 6)
#define PC7 WCH_PIN(INT_PORT_C, 7)
#define PC8 WCH_PIN(INT_PORT_C, 8)
#define PC9 WCH_PIN(INT_PORT_C, 9)
#define PC10 WCH_PIN(INT_PORT_C, 10)
#define PC11 WCH_PIN(INT_PORT_C, 11)
#define PC12 WCH_PIN(INT_PORT_C, 12)
#define PC13 WCH_PIN(INT_PORT_C, 13)
#define PC14 WCH_PIN(INT_PORT_C, 14)
#define PC15 WCH_PIN(INT_PORT_C, 15)

// Port D (INT_PORT_D = 3) - 16 pins
#define PD0 WCH_PIN(INT_PORT_D, 0)
#define PD1 WCH_PIN(INT_PORT_D, 1)
#define PD2 WCH_PIN(INT_PORT_D, 2)
#define PD3 WCH_PIN(INT_PORT_D, 3)
#define PD4 WCH_PIN(INT_PORT_D, 4)
#define PD5 WCH_PIN(INT_PORT_D, 5)
#define PD6 WCH_PIN(INT_PORT_D, 6)
#define PD7 WCH_PIN(INT_PORT_D, 7)
#define PD8 WCH_PIN(INT_PORT_D, 8)
#define PD9 WCH_PIN(INT_PORT_D, 9)
#define PD10 WCH_PIN(INT_PORT_D, 10)
#define PD11 WCH_PIN(INT_PORT_D, 11)
#define PD12 WCH_PIN(INT_PORT_D, 12)
#define PD13 WCH_PIN(INT_PORT_D, 13)
#define PD14 WCH_PIN(INT_PORT_D, 14)
#define PD15 WCH_PIN(INT_PORT_D, 15)

// Port E (INT_PORT_E = 4) - 16 pins
#define PE0 WCH_PIN(INT_PORT_E, 0)
#define PE1 WCH_PIN(INT_PORT_E, 1)
#define PE2 WCH_PIN(INT_PORT_E, 2)
#define PE3 WCH_PIN(INT_PORT_E, 3)
#define PE4 WCH_PIN(INT_PORT_E, 4)
#define PE5 WCH_PIN(INT_PORT_E, 5)
#define PE6 WCH_PIN(INT_PORT_E, 6)
#define PE7 WCH_PIN(INT_PORT_E, 7)
#define PE8 WCH_PIN(INT_PORT_E, 8)
#define PE9 WCH_PIN(INT_PORT_E, 9)
#define PE10 WCH_PIN(INT_PORT_E, 10)
#define PE11 WCH_PIN(INT_PORT_E, 11)
#define PE12 WCH_PIN(INT_PORT_E, 12)
#define PE13 WCH_PIN(INT_PORT_E, 13)
#define PE14 WCH_PIN(INT_PORT_E, 14)
#define PE15 WCH_PIN(INT_PORT_E, 15)

// #define HAVE_HWSERIAL0
#define HWSERIAL0 USART1

#define PIN_WIRE_HWSERIAL0_RX PA10
#define PIN_WIRE_HWSERIAL0_TX PA9
/* nothing yet. really */

// #define PIN_SPI_MISO  (12)
// #define PIN_SPI_SCK   (13)
// #define PIN_SPI_MOSI  (11)
// #define PIN_SPI_SS    (8)

// static const uint8_t SS   = PIN_SPI_SS;
// static const uint8_t MOSI = PIN_SPI_MOSI;
// static const uint8_t MISO = PIN_SPI_MISO;
// static const uint8_t SCK  = PIN_SPI_SCK;

// #define PIN_WIRE_SDA  (22)
// #define PIN_WIRE_SCL  (23)

// static const uint8_t SDA = PIN_WIRE_SDA;
// static const uint8_t SCL = PIN_WIRE_SCL;

#endif