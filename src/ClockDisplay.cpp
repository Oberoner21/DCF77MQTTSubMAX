/*
===============================================================================
; ClockDisplayClass
;
; Class to drive a 7-Segment-Display with 8 digits type HW-179 show the time
; 
; To drive the divice with ESP32 use an voltage shifter from 3,3V to 5V
;
; by Oberoner, April 2026
===============================================================================
*/


#include "ClockDisplay.h"

//ClockDisplayClass ClockDisplay;

ClockDisplayClass::ClockDisplayClass()
{
}

void ClockDisplayClass::init(uint8_t DIN_PIN, uint8_t CS_PIN, uint8_t CLK_PIN)
{

    MAX7219Class::init(DIN_PIN, CS_PIN, CLK_PIN);

    startShutdown();
    setDecodeMode(c_DECODE_BCD);
    setScanlimit(7);
    setBrightness(0);
    stopShutdown();
    clear(); 
}

void ClockDisplayClass::printTime(int hour, int minute){

    // Hour convert to BCD 
    setDigit(Digit6, hour / 10);
    setDigit(Digit5, hour % 10);

    // Minute convert to BCD 
    setDigit(Digit2, minute / 10);
    setDigit(Digit1, minute % 10);

    // Second blink Digit 3 and 4 as Segment G
    if(m_blinkState)
    {
        setDigit(Digit3, c_BCD_BLANK);
        setDigit(Digit4, c_BCD_BLANK);
        m_blinkState = LOW;
    } 
    else
    {
        setDigit(Digit3, c_BCD_MINUS);
        setDigit(Digit4, c_BCD_MINUS);
        m_blinkState = HIGH;
    }
}

void ClockDisplayClass::updateCallback(CallbackType cbAction)
{
    actionUpdate = cbAction;
}

void ClockDisplayClass::loop()
{
    // need clock display update?
    if(millis() - m_lastDisplayUpdate >= 1000)
    {
        // if defind then call the callback function
        if(actionUpdate != NULL) actionUpdate();
        // DEBUG_PRINTLN_VALUE("ClockDisplayClass.loop()", "The timer has expired");
        m_lastDisplayUpdate = millis();
    }
}