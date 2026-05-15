/*
===============================================================================
; ClockDisplayClass
;
; Class to drive a 7-Segment-Display with 4 digits and 2 LED's
; 
; To drive the divice with ESP32 use an voltage shifter from 3,3V to 5V
;
; by Oberoner, April 2026
===============================================================================
*/

#pragma once
#include <Arduino.h>
#include <SmartDebug.h>
#include "MAX7219.h"

class ClockDisplayClass : public MAX7219Class 
{
    using CallbackType = void(*)();
    private:
        CallbackType actionUpdate = NULL;
        bool m_blinkState = LOW;
        uint32_t m_lastDisplayUpdate = 0;
    public:
        ClockDisplayClass();
        void init(uint8_t DIN_PIN, uint8_t CS_PIN, uint8_t CLK_PIN);
        void printTime(int hour, int minute);
        void updateCallback(CallbackType cbAction);
        void loop();
};

//extern ClockDisplayClass ClockDisplay;