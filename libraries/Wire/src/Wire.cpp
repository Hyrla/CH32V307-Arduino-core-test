#include "Arduino.h"
#include "Wire.h"
#include "pinmap.h"
#include "ch32v30x_i2c.h"
#include "ch32v30x_rcc.h"
#include "ch32v30x_gpio.h"

// Global instance
TwoWire Wire;

// Default timeout values
#define DEFAULT_TIMEOUT_MS 1000
#define TIMEOUT_100KHZ_10BYTES (10 * 10 * 1000 / 100) // ~10ms for 10 bytes at 100kHz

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
    i2c_slave_addr = 0;
    sdaPin = PIN_WIRE_SDA;
    sclPin = PIN_WIRE_SCL;
    i2c_timeout = DEFAULT_TIMEOUT_MS;
    lastError = I2C_ERROR_OK;
    user_onReceive = NULL;
    user_onRequest = NULL;
    nonStop = false;
    // allocate default buffers
    buffer_capacity = BUFFER_LENGTH;
    rxBuffer = (uint8_t *)malloc(buffer_capacity);
    txBuffer = (uint8_t *)malloc(buffer_capacity);
    i2c_frequency = I2C_100KHZ;
}

void TwoWire::end()
{
    // disable I2C peripheral
    I2C_Cmd(I2C1, DISABLE);

    // free buffers
    if (rxBuffer)
    {
        free(rxBuffer);
        rxBuffer = NULL;
    }
    if (txBuffer)
    {
        free(txBuffer);
        txBuffer = NULL;
    }
    buffer_capacity = 0;
}

uint32_t TwoWire::getClock(void)
{
    return i2c_frequency;
}

bool TwoWire::setBufferSize(size_t newSize)
{
    if (newSize == 0)
        return false;

    uint8_t *newRx = (uint8_t *)realloc(rxBuffer, newSize);
    if (!newRx)
        return false;
    rxBuffer = newRx;

    uint8_t *newTx = (uint8_t *)realloc(txBuffer, newSize);
    if (!newTx)
        return false;
    txBuffer = newTx;

    buffer_capacity = newSize;
    if (rxBufferIndex >= (int)buffer_capacity)
        rxBufferIndex = 0, rxBufferLength = 0;
    if (txBufferIndex >= (int)buffer_capacity)
        txBufferIndex = 0, txBufferLength = 0;
    return true;
}

void TwoWire::begin()
{
    begin(PIN_WIRE_SDA, PIN_WIRE_SCL);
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

    I2C_Cmd(I2C1, ENABLE);
    lastError = I2C_ERROR_OK;
    transmitting = 0;
}

void TwoWire::begin(uint8_t address)
{
    i2c_slave_addr = address;
    begin(PIN_WIRE_SDA, PIN_WIRE_SCL);
    // Enable slave mode: set own address
    I2C_OwnAddress1Config(I2C1, (address << 1), I2C_OwnAddress1_7bit);
}

void TwoWire::begin(uint8_t address, uint8_t sda, uint8_t scl)
{
    i2c_slave_addr = address;
    begin(sda, scl);
    // Enable slave mode: set own address
    I2C_OwnAddress1Config(I2C1, (address << 1), I2C_OwnAddress1_7bit);
}

void TwoWire::setClock(uint32_t frequency)
{
    I2C_InitTypeDef I2C_InitStructure;
    I2C_InitStructure.I2C_ClockSpeed = frequency;
    I2C_InitStructure.I2C_Mode = I2C_Mode_I2C;
    I2C_InitStructure.I2C_DutyCycle = I2C_DutyCycle_2;
    I2C_InitStructure.I2C_OwnAddress1 = (i2c_slave_addr << 1);
    I2C_InitStructure.I2C_Ack = I2C_Ack_Enable;
    I2C_InitStructure.I2C_AcknowledgedAddress = I2C_AcknowledgedAddress_7bit;
    I2C_Init(I2C1, &I2C_InitStructure);
    i2c_frequency = frequency;
}

void TwoWire::setTimeout(uint16_t timeout)
{
    i2c_timeout = timeout;
}

uint8_t TwoWire::i2c_wait_event(uint32_t event)
{
    uint32_t timeout_count = 0;
    uint32_t max_timeout;

    if (i2c_timeout == 0)
    {
        max_timeout = 0xFFFFFFFF; // no timeout
    }
    else
    {
        max_timeout = 48000 * i2c_timeout; // ~1000 iterations per microsecond at 48MHz
    }

    while (!I2C_CheckEvent(I2C1, event))
    {
        if (timeout_count++ > max_timeout)
        {
            lastError = I2C_ERROR_TIMEOUT;
            return 0;
        }
    }
    return 1;
}

void TwoWire::i2c_stop(void)
{
    I2C_GenerateSTOP(I2C1, ENABLE);
}

void TwoWire::beginTransmission(uint8_t address)
{
    txBufferIndex = txBufferLength = 0;
    transmitting = 1;
    i2c_addr = address;
    lastError = I2C_ERROR_OK;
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
            i2c_stop();
        // No data to send — ensure nonStop is cleared
        nonStop = false;
        transmitting = 0;
        return lastError;
    }

    if (txBufferLength > buffer_capacity)
    {
        lastError = I2C_ERROR_ADDR;
        transmitting = 0;
        return I2C_ERROR_ADDR;
    }

    // Generate START condition
    I2C_GenerateSTART(I2C1, ENABLE);
    if (!i2c_wait_event(I2C_EVENT_MASTER_MODE_SELECT))
    {
        lastError = I2C_ERROR_TIMEOUT;
        transmitting = 0;
        return I2C_ERROR_TIMEOUT;
    }

    // Send slave address in write mode
    I2C_Send7bitAddress(I2C1, i2c_addr << 1, I2C_Direction_Transmitter);
    if (!i2c_wait_event(I2C_EVENT_MASTER_TRANSMITTER_MODE_SELECTED))
    {
        lastError = I2C_ERROR_NACK;
        transmitting = 0;
        return I2C_ERROR_NACK;
    }

    // Send all bytes
    for (uint8_t i = 0; i < txBufferLength; i++)
    {
        I2C_SendData(I2C1, txBuffer[i]);
        if (!i2c_wait_event(I2C_EVENT_MASTER_BYTE_TRANSMITTED))
        {
            lastError = I2C_ERROR_DATA;
            transmitting = 0;
            if (sendStop)
                i2c_stop();
            return I2C_ERROR_DATA;
        }
    }

    if (sendStop)
    {
        i2c_stop();
        nonStop = false;
    }
    else
    {
        // Leave bus open for repeated START (combined write+read)
        nonStop = true;
    }

    transmitting = 0;
    lastError = I2C_ERROR_OK;
    return I2C_ERROR_OK;
}

size_t TwoWire::write(uint8_t data)
{
    if (transmitting)
    {
        if (txBufferLength >= buffer_capacity)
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

size_t TwoWire::requestFrom(uint8_t address, size_t quantity)
{
    return requestFrom(address, quantity, true);
}

size_t TwoWire::requestFrom(uint8_t address, size_t quantity, uint8_t sendStop)
{
    if (quantity > buffer_capacity)
        quantity = buffer_capacity;

    rxBufferIndex = 0;
    rxBufferLength = 0;
    lastError = I2C_ERROR_OK;

    // If a previous endTransmission(false) left the bus open, perform a repeated START
    // to switch to receiver mode without issuing a STOP in between.
    if (nonStop && (i2c_addr == address))
    {
        // Generate repeated START condition
        I2C_GenerateSTART(I2C1, ENABLE);
        if (!i2c_wait_event(I2C_EVENT_MASTER_MODE_SELECT))
        {
            lastError = I2C_ERROR_TIMEOUT;
            nonStop = false;
            // clear tx buffer since transaction is aborted
            txBufferIndex = txBufferLength = 0;
            return 0;
        }

        // Send slave address in read mode
        I2C_Send7bitAddress(I2C1, address << 1, I2C_Direction_Receiver);
        if (!i2c_wait_event(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED))
        {
            lastError = I2C_ERROR_NACK;
            nonStop = false;
            txBufferIndex = txBufferLength = 0;
            return 0;
        }

        // Receive bytes (same as below)
        for (size_t i = 0; i < quantity; i++)
        {
            if (i == (quantity - 1))
            {
                if (sendStop)
                    I2C_AcknowledgeConfig(I2C1, DISABLE);
            }

            if (!i2c_wait_event(I2C_EVENT_MASTER_BYTE_RECEIVED))
            {
                lastError = I2C_ERROR_TIMEOUT;
                if (sendStop)
                    i2c_stop();
                nonStop = false;
                txBufferIndex = txBufferLength = 0;
                return rxBufferLength;
            }

            rxBuffer[rxBufferLength++] = I2C_ReceiveData(I2C1);
        }

        if (sendStop)
        {
            i2c_stop();
            I2C_AcknowledgeConfig(I2C1, ENABLE);
        }

        // Combined transaction complete; clear nonStop and tx buffer
        nonStop = false;
        txBufferIndex = txBufferLength = 0;

        return rxBufferLength;
    }
    // Generate START condition
    I2C_GenerateSTART(I2C1, ENABLE);
    if (!i2c_wait_event(I2C_EVENT_MASTER_MODE_SELECT))
    {
        lastError = I2C_ERROR_TIMEOUT;
        return 0;
    }

    // Send slave address in read mode
    I2C_Send7bitAddress(I2C1, address << 1, I2C_Direction_Receiver);
    if (!i2c_wait_event(I2C_EVENT_MASTER_RECEIVER_MODE_SELECTED))
    {
        lastError = I2C_ERROR_NACK;
        return 0;
    }

    // Receive bytes
    for (size_t i = 0; i < quantity; i++)
    {
        if (i == (quantity - 1))
        {
            // Last byte: send NACK before reading
            if (sendStop)
                I2C_AcknowledgeConfig(I2C1, DISABLE);
        }

        if (!i2c_wait_event(I2C_EVENT_MASTER_BYTE_RECEIVED))
        {
            lastError = I2C_ERROR_TIMEOUT;
            if (sendStop)
                i2c_stop();
            return rxBufferLength;
        }

        rxBuffer[rxBufferLength++] = I2C_ReceiveData(I2C1);
    }

    if (sendStop)
    {
        i2c_stop();
        I2C_AcknowledgeConfig(I2C1, ENABLE); // Re-enable ACK for next transaction
    }

    return rxBufferLength;
}

// 10-bit address variant (for compatibility)
size_t TwoWire::requestFrom(uint8_t address, size_t quantity, uint32_t iaddress, uint8_t isize, uint8_t sendStop)
{
    // For now, redirect to standard requestFrom
    // Full 10-bit support can be added later if needed
    return requestFrom(address, quantity, sendStop);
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

void TwoWire::flush(void)
{
    // If transmitting and data in buffer, send it
    if (transmitting && txBufferLength > 0)
    {
        endTransmission(false); // Send without STOP
    }
}

int TwoWire::availableForWrite(void)
{
    return (int)(buffer_capacity - txBufferLength);
}

void TwoWire::onReceive(void (*function)(int))
{
    user_onReceive = function;
}

void TwoWire::onRequest(void (*function)(void))
{
    user_onRequest = function;
}

uint8_t TwoWire::status(void)
{
    uint32_t i2c_status = I2C1->STAR1;

    if (i2c_status & I2C_FLAG_BUSY)
        return 1; // Bus busy
    if (transmitting)
        return 2; // Transmitting
    if (rxBufferLength > 0 && rxBufferIndex < rxBufferLength)
        return 3; // Data available to read
    return 0;     // Idle
}
