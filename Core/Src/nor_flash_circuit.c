#include "nor_flash_circuit.h"
#include "main.h"

#define CMD_RDID 0x9F
#define CMD_READ 0x03
#define CMD_WREN 0x06
#define CMD_PP   0x02
#define CMD_RDSR 0x05
#define CMD_SE   0xD8
#define CMD_CE   0xC7
#define CMD_BE32K 0x52
#define STATUS_WIP 0x01
#define SECTOR_SIZE 4096 //byte
#define PAGE_SIZE 256 //byte

extern SPI_HandleTypeDef hspi2;

volatile uint8_t isReceivingData = 0;

void DataReader_WaitForReceiveDone(void)
{
    while(isReceivingData)
    {}
}

void DataReader_ReadData(uint32_t address24, uint8_t* buffer, uint32_t length)
{
    uint8_t cmd[4];
    cmd[0] = CMD_READ;
    cmd[1] = (address24 >> 16) & 0xFF;
    cmd[2] = (address24 >> 8) & 0xFF;
    cmd[3] = address24 & 0xFF;

    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, cmd, 4, HAL_MAX_DELAY);
    HAL_SPI_Receive(&hspi2, buffer, length, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);
}

void DataReader_StartDMAReadData(uint32_t address24, uint8_t* buffer, uint32_t length)
{
    isReceivingData = 1;
    //Blocked receiving version
    //isReceivingData = 1;

    uint8_t cmd[4];
    cmd[0] = CMD_READ;
    cmd[1] = (address24 >> 16) & 0xFF;
    cmd[2] = (address24 >> 8) & 0xFF;
    cmd[3] = address24 & 0xFF;

    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, cmd, 4, HAL_MAX_DELAY);
    HAL_SPI_Receive_DMA(&hspi2, buffer, length);
    
    //Blocked receiving version
    //HAL_SPI_Receive(&hspi2, buffer, length, HAL_MAX_DELAY);
    //HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);
    //isReceivingData = 0;
}


void mx25l6433f_page_program(uint32_t address24, uint8_t* data, uint32_t length)
{
    uint8_t cmd[4];
    cmd[0] = CMD_PP;
    cmd[1] = (address24 >> 16) & 0xFF;
    cmd[2] = (address24 >> 8) & 0xFF;
    cmd[3] = address24 & 0xFF;

    // Write Enable
    uint8_t wren_cmd = CMD_WREN;
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, &wren_cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Page Program
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, cmd, 4, HAL_MAX_DELAY);
    HAL_SPI_Transmit(&hspi2, data, length, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Wait for program to complete
    uint8_t status;
    do {
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
        uint8_t rdsr_cmd = CMD_RDSR;
        HAL_SPI_Transmit(&hspi2, &rdsr_cmd, 1, HAL_MAX_DELAY);
        HAL_SPI_Receive(&hspi2, &status, 1, HAL_MAX_DELAY);
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);
    } while (status & STATUS_WIP);
}

void mx25l6433f_chip_erase()
{
    // Write Enable
    uint8_t wren_cmd = CMD_WREN;
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, &wren_cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Chip Erase
    uint8_t cmd = CMD_CE; // Chip Erase command
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, &cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Wait for erase to complete
    uint8_t status;
    do {
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
        uint8_t rdsr_cmd = CMD_RDSR;
        HAL_SPI_Transmit(&hspi2, &rdsr_cmd, 1, HAL_MAX_DELAY);
        HAL_SPI_Receive(&hspi2, &status, 1, HAL_MAX_DELAY);
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);
    } while (status & STATUS_WIP);
}

void mx25l6433f_sector_erase(uint32_t address24)
{
    uint8_t cmd[4];
    cmd[0] = CMD_SE;
    cmd[1] = (address24 >> 16) & 0xFF;
    cmd[2] = (address24 >> 8) & 0xFF;
    cmd[3] = address24 & 0xFF;

    // Write Enable
    uint8_t wren_cmd = CMD_WREN;
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, &wren_cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Sector Erase
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, cmd, 4, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Wait for erase to complete
    uint8_t status;
    do {
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
        uint8_t rdsr_cmd = CMD_RDSR;
        HAL_SPI_Transmit(&hspi2, &rdsr_cmd, 1, HAL_MAX_DELAY);
        HAL_SPI_Receive(&hspi2, &status, 1, HAL_MAX_DELAY);
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);
    } while (status & STATUS_WIP);
}

void mx25l6433f_block_32k_erase(uint32_t address24)
{
    uint8_t cmd[4];
    cmd[0] = CMD_BE32K;
    cmd[1] = (address24 >> 16) & 0xFF;
    cmd[2] = (address24 >> 8) & 0xFF;
    cmd[3] = address24 & 0xFF;

    // Write Enable
    uint8_t wren_cmd = CMD_WREN;
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, &wren_cmd, 1, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Block Erase
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, cmd, 4, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);

    // Wait for erase to complete
    uint8_t status;
    do {
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
        uint8_t rdsr_cmd = CMD_RDSR;
        HAL_SPI_Transmit(&hspi2, &rdsr_cmd, 1, HAL_MAX_DELAY);
        HAL_SPI_Receive(&hspi2, &status, 1, HAL_MAX_DELAY);
        HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_SET);
    } while (status & STATUS_WIP);
}

int mx25l6433f_erase_verify(uint32_t address24, uint32_t length)
{
    uint8_t buffer[256];
    while (length > 0) {
        uint32_t bytes_to_read = (length > sizeof(buffer)) ? sizeof(buffer) : length;
        DataReader_ReadData(address24, buffer, bytes_to_read);
        for (uint32_t i = 0; i < bytes_to_read; i++) {
            if (buffer[i] != 0xFF) {
                // Handle erase verify failure (e.g., log error, retry erase, etc.)
                return -1; // Return error code on failure
            }
        }
        address24 += bytes_to_read;
        length -= bytes_to_read;
    }

    return 0; // Erase verify successful
}

void mx25l6433f_read_data(uint32_t address24, uint8_t* buffer, uint32_t length)
{
    uint8_t cmd[4];
    cmd[0] = CMD_READ;
    cmd[1] = (address24 >> 16) & 0xFF;
    cmd[2] = (address24 >> 8) & 0xFF;
    cmd[3] = address24 & 0xFF;

    HAL_GPIO_WritePin(FLASH_CS_GPIO_Port, FLASH_CS_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi2, cmd, 4, HAL_MAX_DELAY);
    HAL_SPI_Receive_DMA(&hspi2, buffer, length);
}

// 跨页编程需要特殊处理，不能直接调用page program命令
void mx25l6433f_write_data(uint32_t address24, uint8_t* data, uint32_t length)
{
    while (length > 0) {  // 循环直到所有数据写入完成
        // 计算当前地址在页内的偏移量
        uint32_t page_offset = address24 % PAGE_SIZE;
        
        // 计算本页剩余可写入字节数
        uint32_t bytes_to_write = PAGE_SIZE - page_offset;
        
        // 如果剩余数据少于本页剩余空间，只写入剩余数据
        if (bytes_to_write > length) {
            bytes_to_write = length;
        }

        // 执行单次页编程（不跨页）
        mx25l6433f_page_program(address24, data, bytes_to_write);

        // 更新地址、数据指针和剩余长度
        address24 += bytes_to_write;
        data += bytes_to_write;
        length -= bytes_to_write;
    }
}
