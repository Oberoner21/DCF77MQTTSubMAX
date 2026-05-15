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

#pragma once
#include <Arduino.h>

enum DigitNumber_t 
{
    Digit0,
    Digit1,
    Digit2,
    Digit3,
    Digit4,
    Digit5,
    Digit6,
    Digit7
};

//===============================================================================
// CONSTANTS
//===============================================================================

const uint8_t c_REG_NOOP            = 0x00;
const uint8_t c_REG_INTENSITY       = 0x0A;
const uint8_t c_REG_SHUTDOWN        = 0x0C;
const uint8_t c_REG_DISPLAY_TEST    = 0x0F;
const uint8_t c_REG_SCANLIMIT       = 0x0B;
const uint8_t c_REG_DECODE          = 0x09;

const uint8_t c_DECODE_NONE         = 0x00;
const uint8_t c_DECODE_BCD0         = 0x01;
const uint8_t c_DECODE_BCD30        = 0x0F;
const uint8_t c_DECODE_BCD          = 0xFF;

const uint8_t c_REG_DIGIT0          = 0x01;
const uint8_t c_REG_DIGIT1          = 0x02;
const uint8_t c_REG_DIGIT2          = 0x03;
const uint8_t c_REG_DIGIT3          = 0x04;
const uint8_t c_REG_DIGIT4          = 0x05;
const uint8_t c_REG_DIGIT5          = 0x06;
const uint8_t c_REG_DIGIT6          = 0x07;
const uint8_t c_REG_DIGIT7          = 0x08;

const uint8_t c_BCD_MINUS           = 0x0A;
const uint8_t c_BCD_E               = 0x0B;
const uint8_t c_BCD_H               = 0x0C;
const uint8_t c_BCD_L               = 0x0D;
const uint8_t c_BCD_P               = 0x0E;
const uint8_t c_BCD_BLANK           = 0x0F;


class MAX7219Class 
{
    private:
        const uint8_t m_bitDelayTime = 50;  // 50uS
        uint8_t m_deviceCount = 0;
        uint8_t m_pinDIN, m_pinCS, m_pinCLK;
        uint8_t m_curDecodeMode = c_DECODE_NONE;
    protected:
        void bitDelay();
        void writeByte(uint8_t b);
    public:
        MAX7219Class();
        void init(uint8_t pinDIN, uint8_t pinCS, uint8_t pinCLK, uint8_t deviceCount = 0);
        void writeRegister(uint8_t regAddress, uint8_t data, uint8_t numDevice);
        void startShutdown(uint8_t numDevice = 0);
        void stopShutdown(uint8_t numDevice = 0);
        void startDisplaytest(uint8_t numDevice = 0);
        void stopDisplaytest(uint8_t numDevice = 0);
        void setBrightness(uint8_t brightness, uint8_t numDevice = 0);
        void setScanlimit(uint8_t scanLimit, uint8_t numDevice = 0);
        void setDecodeMode(uint8_t decodeMode, uint8_t numDevice = 0);
        void clear(uint8_t numDevice = 0);
        void setDigit(DigitNumber_t digitNum, uint8_t value, uint8_t numDevice = 0);
};