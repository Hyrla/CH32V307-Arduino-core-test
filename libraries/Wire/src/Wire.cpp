#include "Arduino.h"
#include "Wire.h"
#include "pinmap.h"
#include "ch32v30x_i2c.h"
#include "ch32v30x_rcc.h"
#include "ch32v30x_gpio.h"

TwoWire Wire;

static void i2c_init_pins(uint8_t sda, uint8_t scl)
{
    // configure the GPIOs for alternate function open-drain
    pinmap_initgpio(sda, GPIO_Mode_AF_OD);
    pinmap_initgpio(scl, GPIO_Mode_AF_OD);
}

TwoWire::TwoWire()
{
    rxBufferIndex = rxBufferLength = 0;
    txBufferIndex = txBufferLength = 0;
    transmitting = 0;
    i2c_addr = 0;
    sdaPin = PIN_WIRE_SDA;
    sclPin = PIN_WIRE_SCL;
}

void TwoWire::begin()
{
    begin(sdaPin, sclPin);
}

void TwoWire::begin(uint8_t sda, uint8_t scl)
{
    sdaPin = sda;
    sclPin = scl;

    // enable peripheral clocks
    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB | RCC_APB2Periph_AFIO, ENABLE);
    RCC_APB1PeriphClockCmd(RCC_APB1Periph_I2C1, ENABLE);

    // remap if pins correspond to PB8/PB9
    if ((sda == PB9 && scl == PB8) || (sda == PB8 && scl == PB9))
    {
        AFIO->PCFR1 |= AFIO_PCFR1_I2C1_REMAP;
    }

    i2c_init_pins(sdaPin, sclPin);

    I2C_InitTypeDef I2C_InitStructure;
    I2C_InitStructure.I2C_ClockSpeed = 100000;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_Init(I2C1, &I2C_InitStructure);
}

void TwoWire::begin(uint8_t address)
{
    begin();
    // slave not supported yet
}

void TwoWire::begin(uint8_t address, uint8_t sda, uint8_t scl)
{
    begin(sda, scl);
    // slave address ignored
}

void TwoWire::setClock(uint32_t frequency)
{
    // Reinitialize I2C peripheral with new clock speed
    I2C_InitTypeDef I2C_InitStructure;
    I2C_InitStructure.I2C_ClockSpeed = frequency;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = 0x00;
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_Init(I2C1, &I2C_InitStructure);
}

void TwoWire::beginTransmission(uint8_t address)
{
    txBufferIndex = txBufferLength = 0;
    transmitting = 1;
    i2c_addr = address;
}

uint8_t TwoWire::endTransmission(void)
{
    return endTransmission(true);
}

uint8_t TwoWire::endTransmission(uint8_t sendStop)
{
    if (txBufferLength == 0)
    {
        if (sendStop)
            I2C_GenerateSTOP(I2C1, ENABLE);
        transmitting = 0;
        return 0;
    }

    I2C_GenerateSTART(I2C1, ENABLE);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT))
        ;
    I2C_Send7bitAddress(I2C1, i2c_addr << 1, I2C_Direction_Transmitter);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
        ;
    for (uint8_t i = 0; i < txBufferLength; i++)
    {
        I2C_SendData(I2C1, txBuffer[i]);
        while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_TRANSMITTING))
            ;
    }
    if (sendStop)
    {
        I2C_GenerateSTOP(I2C1, ENABLE);
    }
    transmitting = 0;
    return 0; // success
}

size_t TwoWire::write(uint8_t data)
{
    if (transmitting)
    {
        if (txBufferLength >= BUFFER_LENGTH)
            return 0;
        txBuffer[txBufferLength++] = data;
        return 1;
    }
    return 0;
}

size_t TwoWire::write(const uint8_t *data, size_t quantity)
{
    size_t written = 0;
    for (size_t i = 0; i < quantity; i++)
    {
        written += write(data[i]);
    }
    return written;
}

uint8_t TwoWire::requestFrom(uint8_t address, size_t quantity, uint8_t sendStop)
{
    if (quantity > BUFFER_LENGTH)
        quantity = BUFFER_LENGTH;
    rxBufferIndex = 0;
    rxBufferLength = 0;

    I2C_GenerateSTART(I2C1, ENABLE);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_MODE_SELECT))
        ;
    I2C_Send7bitAddress(I2C1, address << 1, I2C_Direction_Receiver);
    while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED))
        ;

    for (size_t i = 0; i < quantity; i++)
    {
        if (i == (quantity - 1))
        {
            if (sendStop)
                I2C_AcknowledgeConfig(I2C1, DISABLE);
        }
        while (!I2C_CheckEvent(I2C1, I2C_EVENT_MASTER_BYTE_RECEIVED))
            ;
        rxBuffer[rxBufferLength++] = I2C_ReceiveData(I2C1);
    }
    if (sendStop)
    {
        I2C_GenerateSTOP(I2C1, ENABLE);
        I2C_AcknowledgeConfig(I2C1, ENABLE);
    }
    return rxBufferLength;
}

int TwoWire::available(void)
{
    return rxBufferLength - rxBufferIndex;
}

int TwoWire::read(void)
{
    if (rxBufferIndex < rxBufferLength)
        return rxBuffer[rxBufferIndex++];
    return -1;
}

int TwoWire::peek(void)
{
    if (rxBufferIndex < rxBufferLength)
        return rxBuffer[rxBufferIndex];
    return -1;
}

// Stream overrides
int TwoWire::availableForWrite(void)
{
    return BUFFER_LENGTH - txBufferLength;
}
