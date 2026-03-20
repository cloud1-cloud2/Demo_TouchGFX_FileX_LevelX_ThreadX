/*
    Purpose: For TouchGFX
    Type: TFT LCD Display
    Driver IC: ILI9341
    Used Pins:
        - TE: PA0
        - RESX: PA1
        - SCL: PA5
        - SDO: PA6
        - SDI: PA7
        - DCX: PB10
        - CSX: PA9
    Data_Format: 16-bit RGB565
*/
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */

#ifndef DISPLAY_CIRCUIT_H
#define DISPLAY_CIRCUIT_H

#include "stm32u0xx_hal.h"

extern volatile uint8_t IsTransmittingBlock_;
extern uint32_t tearingEffectCount;

extern void touchgfxDisplayDriverTransmitBlock(const uint8_t* pixels, uint16_t x, uint16_t y, uint16_t w, uint16_t h);
extern void touchgfxSignalVSync(void);
extern int  touchgfxDisplayDriverTransmitActive(void);
extern void DisplayDriver_TransferCompleteCallback(void);
extern void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin);

extern void ili9341_set_initial_state(void);
extern void ili9341_display_on(void);
extern void ili9341_display_reset(void);

#endif /* DISPLAY_CIRCUIT_H */

#ifdef __cplusplus
}
#endif /* __cplusplus */