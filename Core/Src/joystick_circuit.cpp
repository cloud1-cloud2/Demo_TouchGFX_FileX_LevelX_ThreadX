#include "joystick_circuit.hpp"

void Joystick::init()
{
    previousState = 0;
}


bool Joystick::sample(uint8_t& key)
{
    uint8_t state = getKeyState();
    if (state == previousState)
    {
        return false;
    }
    previousState = state;
    if (state != 0)
    {
        key = state;
        return true;
    }
    return false;
}


uint8_t Joystick::getKeyState(void)
{
    uint8_t keyPressed = 0;

    if (touchgfx::HAL::getInstance()->getDisplayOrientation() == touchgfx::ORIENTATION_PORTRAIT)
    {
        if (HAL_GPIO_ReadPin(JOYSTICK_CENTER_GPIO_Port, JOYSTICK_CENTER_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '5'; // Corresponds to keyboard keypad center
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_LEFT_GPIO_Port, JOYSTICK_LEFT_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '4'; // Corresponds to keyboard keypad left
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_RIGHT_GPIO_Port, JOYSTICK_RIGHT_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '6'; // Corresponds to keyboard keypad right
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_UP_GPIO_Port, JOYSTICK_UP_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '8'; // Corresponds to keyboard keypad up
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_DOWN_GPIO_Port, JOYSTICK_DOWN_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '2'; // Corresponds to keyboard keypad down
        }
    }
    else
    {
        if (HAL_GPIO_ReadPin(JOYSTICK_CENTER_GPIO_Port, JOYSTICK_CENTER_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '5'; // Corresponds to keyboard keypad enter
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_LEFT_GPIO_Port, JOYSTICK_LEFT_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '8'; // Corresponds to keyboard keypad up
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_RIGHT_GPIO_Port, JOYSTICK_RIGHT_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '2'; // Corresponds to keyboard keypad down
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_UP_GPIO_Port, JOYSTICK_UP_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '6'; // Corresponds to keyboard keypad right
        }
        else if (HAL_GPIO_ReadPin(JOYSTICK_DOWN_GPIO_Port, JOYSTICK_DOWN_Pin) == GPIO_PIN_RESET)
        {
            keyPressed = '4'; // Corresponds to keyboard keypad left
        }
    }

    return keyPressed;
}