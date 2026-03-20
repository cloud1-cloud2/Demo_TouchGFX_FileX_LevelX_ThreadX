/*
    Purpose: For TouchGFX and LevelX
    Type: NOR FLASH
    IC: MX25L6433F
    Protocol: SPI
    Used Pins:
        - CS: PA8
        - CLK: PB13
        - DO: PC2
        - DI: PC3
*/
#ifdef __cplusplus
extern "C" {
#endif /* __cplusplus */    

#ifndef NOR_FLASH_CIRCUIT_H
#define NOR_FLASH_CIRCUIT_H

#include "stm32u0xx_hal.h"

extern volatile uint8_t isReceivingData;
extern void DataReader_WaitForReceiveDone(void);
extern void DataReader_ReadData(uint32_t address24, uint8_t* buffer, uint32_t length);
extern void DataReader_StartDMAReadData(uint32_t address24, uint8_t* buffer, uint32_t length);
extern void mx25l6433f_page_program(uint32_t address24, uint8_t* data, uint32_t length);
extern void mx25l6433f_chip_erase();
extern void mx25l6433f_sector_erase(uint32_t address24);
extern void mx25l6433f_block_32k_erase(uint32_t address24);
extern int  mx25l6433f_erase_verify(uint32_t address24, uint32_t length);
extern void mx25l6433f_read_data(uint32_t address24, uint8_t* buffer, uint32_t length);
extern void mx25l6433f_write_data(uint32_t address24, uint8_t* data, uint32_t length);


#endif /* NOR_FLASH_CIRCUIT_H */

#ifdef __cplusplus
}
#endif /* __cplusplus */
