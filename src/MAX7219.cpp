/*
===============================================================================
; MAX7219
;
; Basic command library to drive one or cascaded units with MAX7219
; 
; To drive the divice with ESP32 use an voltage shifter from 3,3V to 5V
;
; by Oberoner, April 2026
===============================================================================
*/

#include "MAX7219.h"


MAX7219Class::MAX7219Class()
{
}

void MAX7219Class::init(uint8_t pinDIN, uint8_t pinCS, uint8_t pinCLK, uint8_t deviceCount)
{

    m_pinDIN = pinDIN;
    m_pinCS = pinCS;
    m_pinCLK = pinCLK;
    m_deviceCount = deviceCount;

    digitalWrite(m_pinCLK, LOW);
    digitalWrite(m_pinDIN, LOW);
    digitalWrite(m_pinCS, HIGH);

    pinMode(m_pinDIN, OUTPUT);
    pinMode(m_pinCS, OUTPUT);
    pinMode(m_pinCLK, OUTPUT);
}

void MAX7219Class::startShutdown(uint8_t numDevice)
{

    writeRegister(c_REG_SHUTDOWN, 0, numDevice);
}

void MAX7219Class::stopShutdown(uint8_t numDevice)
{

    writeRegister(c_REG_SHUTDOWN, 1, numDevice);
}

void MAX7219Class::startDisplaytest(uint8_t numDevice)
{

    writeRegister(c_REG_DISPLAY_TEST, 1, numDevice);
}

void MAX7219Class::stopDisplaytest(uint8_t numDevice)
{

    writeRegister(c_REG_DISPLAY_TEST, 0, numDevice);
}

void MAX7219Class::setBrightness(uint8_t brightness, uint8_t numDevice)
{

    writeRegister(c_REG_INTENSITY, brightness, numDevice);
}

void MAX7219Class::setScanlimit(uint8_t scanLimit, uint8_t numDevice)
{

    writeRegister(c_REG_SCANLIMIT, scanLimit, numDevice);
}

void MAX7219Class::setDecodeMode(uint8_t decodeMode, uint8_t numDevice)
{

    m_curDecodeMode = decodeMode;
    writeRegister(c_REG_DECODE, decodeMode, numDevice);
}

void MAX7219Class::clear(uint8_t numDevice)
{

    uint8_t clearPattern;

    if(m_curDecodeMode == c_DECODE_NONE) 
    {

        clearPattern = 0x00;
    } else 
    {
        clearPattern = c_BCD_BLANK;
    }

    for(uint8_t digitReg = 1; digitReg < 9; digitReg++)
    {

        writeRegister(digitReg, clearPattern, numDevice);
    }
}

void MAX7219Class::setDigit(DigitNumber_t digitNum, uint8_t value, uint8_t numDevice)
{
    uint8_t digitReg;

    switch(digitNum) 
    {
        case 0: digitReg = c_REG_DIGIT0; break;
        case 1: digitReg = c_REG_DIGIT1; break;
        case 2: digitReg = c_REG_DIGIT2; break;
        case 3: digitReg = c_REG_DIGIT3; break;
        case 4: digitReg = c_REG_DIGIT4; break;
        case 5: digitReg = c_REG_DIGIT5; break;
        case 6: digitReg = c_REG_DIGIT6; break;
        case 7: digitReg = c_REG_DIGIT7; break;
    }
    
    writeRegister(digitReg, value, numDevice);
}

void MAX7219Class::writeRegister(uint8_t regAddress, uint8_t data, uint8_t numDevice){

    uint8_t curDevice;

    // Set CS to LOW
    digitalWrite(m_pinCS, LOW);

    // NOOPS before, then cascading
    if(m_deviceCount > 0)    // Only one device, no cascading?
    {
        curDevice = numDevice;
        while(curDevice != m_deviceCount) 
        {
            writeByte(c_REG_NOOP);
            writeByte(0);
            curDevice++;
        }
        
    }

    // Write the given command
    writeByte(regAddress);
    writeByte(data);

    // NOOPS after, then cascading
    if(m_deviceCount > 0)    // Only one device, no cascading?
    {
        curDevice = 0;
        while(curDevice != numDevice)
        {
            writeByte(c_REG_NOOP);
            writeByte(0);
            curDevice++;
        }
    }

    // Set CS to HIGH
    digitalWrite(m_pinCS, HIGH);
}


void MAX7219Class::bitDelay() 
{
    delayMicroseconds(m_bitDelayTime);
}


void MAX7219Class::writeByte(uint8_t b){

    uint8_t bit = 0;
    uint8_t data = b;
    
    do
    {
        // Bitbang the DIN line MSB first
        data & 0x80 ? digitalWrite(m_pinDIN, HIGH) : digitalWrite(m_pinDIN, LOW);

        // Toggle the CLK line
        digitalWrite(m_pinCLK, HIGH);
        bitDelay();
        digitalWrite(m_pinCLK, LOW);
        bitDelay();

        // shift data 1 step to left
        data = data << 1;

        // increment the bit counter
        bit++;

    } while (bit < 8);
}