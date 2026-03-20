/*
    Purpose: For TouchGFX
    Type: Joystick
    Mode: Polling
    Used Pins:
        - UP: PC0
        - DOWN: PB4
        - LEFT: PB6
        - RIGHT: PB0
        - CENTER: PC7
    Class: Joystick
    Usage: Declare a object then use setButtonController function in TouchGFXHAL::initialize()
*/

#pragma once

#include <platform/driver/button/ButtonController.hpp>
#include "main.h"
#include <touchgfx/hal/HAL.hpp>

class Joystick : public touchgfx::ButtonController
{
    virtual void init();
    virtual bool sample(uint8_t& key);

private:
    uint8_t getKeyState(void);

    uint8_t previousState;
};