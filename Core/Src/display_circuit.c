#include "display_circuit.h"
#include "main.h"

#define DCS_EXIT_SLEEP_MODE      0x11
#define DCS_ENTER_NORMAL_MODE    0x13
#define DCS_SET_ADDRESS_MODE     0x36
#define DCS_SET_PIXEL_FORMAT     0x3A
#define DCS_SET_TEAR_ON          0x35
#define DCS_SET_DISPLAY_OFF      0x28
#define DCS_SET_DISPLAY_ON       0x29
#define DCS_SET_TEAR_SCANLINE    0x44
#define DCS_SET_COLUMN_ADDRESS   0x2A
#define DCS_SET_PAGE_ADDRESS     0x2B
#define DCS_WRITE_MEMORY_START   0x2C
#define DCS_READ_ID_3 0xDC
#define DCS_FRMCTR1              0xB1U   /* Frame Rate Control (In Normal Mode) */
#define DCS_DISPLAY_HEIGHT       320

extern SPI_HandleTypeDef hspi1;
extern DMA_HandleTypeDef hdma_spi1_tx;
extern void setVSYNC(void);
extern void clearVSYNC(void);

volatile uint8_t IsTransmittingBlock_ = 0;
uint32_t tearingEffectCount = 0;

static uint8_t parameter[10] = {0};
static uint8_t data[10] = {0};

static void send_cmd(uint8_t cmd, uint8_t * parameter, uint16_t size);
static void send_data(uint16_t * data, uint16_t size);
static void read_information(uint8_t cmd, uint8_t * data, uint16_t size);
extern void Display_Bitmap(const uint16_t *bitmap, uint16_t posx, uint16_t posy, uint16_t sizex, uint16_t sizey);

void touchgfxDisplayDriverTransmitBlock(const uint8_t* pixels, uint16_t x, uint16_t y, uint16_t w, uint16_t h)
{
    static uint16_t old_x0=0xFFFF, old_x1=0xFFFF, old_y0=0xFFFF, old_y1=0xFFFF;
    IsTransmittingBlock_ = 1;
    
    uint16_t x1 = x + w - 1;
    uint16_t y1 = y + h - 1;

    // Set columns, if changed
    if (x != old_x0 || x1 != old_x1)
    {
        parameter[0] = (x >> 8) & 0xFF;
        parameter[1] = x & 0xFF;
        parameter[2] = (x1 >> 8) & 0xFF;
        parameter[3] = x1 & 0xFF;
        send_cmd(DCS_SET_COLUMN_ADDRESS, parameter, 4);

        old_x0 = x;
        old_x1 = x1;
    }

    // Set rows, if changed
    if (y != old_y0 || y1 != old_y1)
    {
        parameter[0] = (y >> 8) & 0xFF;
        parameter[1] = y & 0xFF;
        parameter[2] = (y1 >> 8) & 0xFF;
        parameter[3] = y1 & 0xFF;
        send_cmd(DCS_SET_PAGE_ADDRESS, parameter, 4);

        old_y0 = y;
        old_y1 = y1;
    }

    send_cmd(DCS_WRITE_MEMORY_START, NULL, 0);
    send_data((uint16_t*)pixels, w * h);
}

int touchgfxDisplayDriverTransmitActive(void)
{
    return IsTransmittingBlock_;
}

void HAL_GPIO_EXTI_Rising_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == DISP_TE_Pin)
    {
        tearingEffectCount++;
        touchgfxSignalVSync();
        setVSYNC();
    }
}

void HAL_GPIO_EXTI_Falling_Callback(uint16_t GPIO_Pin)
{
    if (GPIO_Pin == DISP_TE_Pin)
    {
        clearVSYNC();
    }
}

static void send_cmd(uint8_t cmd, uint8_t * parameter, uint16_t size)
{
    HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DISP_DCX_GPIO_Port, DISP_DCX_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);

    if (parameter != NULL && size > 0)
    {
        HAL_GPIO_WritePin(DISP_DCX_GPIO_Port, DISP_DCX_Pin, GPIO_PIN_SET);
        HAL_SPI_Transmit(&hspi1, parameter, size, HAL_MAX_DELAY);
    }

    HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, GPIO_PIN_SET);
    HAL_GPIO_WritePin(DISP_DCX_GPIO_Port, DISP_DCX_Pin, GPIO_PIN_SET);
}

static void send_data(uint16_t * data, uint16_t size)
{
    //切换为16位数据传输
    hspi1.Init.DataSize = SPI_DATASIZE_16BIT;
    if (HAL_SPI_Init(&hspi1) != HAL_OK)
    {
        Error_Handler();
    }

    HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DISP_DCX_GPIO_Port, DISP_DCX_Pin, GPIO_PIN_SET);
    HAL_SPI_Transmit_DMA(&hspi1, (const uint8_t *)data, size);    
}

static void read_information(uint8_t cmd, uint8_t * data, uint16_t size)
{
    HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, GPIO_PIN_RESET);
    HAL_GPIO_WritePin(DISP_DCX_GPIO_Port, DISP_DCX_Pin, GPIO_PIN_RESET);
    HAL_SPI_Transmit(&hspi1, &cmd, 1, HAL_MAX_DELAY);
    HAL_SPI_Receive(&hspi1, data, size, HAL_MAX_DELAY);
    HAL_GPIO_WritePin(DISP_CS_GPIO_Port, DISP_CS_Pin, GPIO_PIN_SET);
}

void ili9341_set_initial_state(void)
{
    send_cmd(DCS_EXIT_SLEEP_MODE, NULL, 0);
    HAL_Delay(100);

    send_cmd(DCS_ENTER_NORMAL_MODE, NULL, 0);
    HAL_Delay(100);

    read_information(DCS_READ_ID_3, data, 2);
    if (data[0] == 0x00)
    {
        parameter[0] = 0x48;
        send_cmd(DCS_SET_ADDRESS_MODE, parameter, 1);
        HAL_Delay(100);

        parameter[0] = 0x00;
        parameter[1] = 0x1F;
        send_cmd(DCS_FRMCTR1, parameter, 2);
        HAL_Delay(100);
    }

    parameter[0] = 0x05;
    send_cmd(DCS_SET_PIXEL_FORMAT, parameter, 1);
    HAL_Delay(100);

    parameter[0] = 0x00;
    send_cmd(DCS_SET_TEAR_ON, parameter, 1);
    HAL_Delay(100);

    parameter[0] = 0x00;
    parameter[1] = 0x00;
    send_cmd(DCS_SET_TEAR_SCANLINE, parameter, 2);
    HAL_Delay(100);
}

void ili9341_display_on(void)
{
    // Display ON
    send_cmd(DCS_SET_DISPLAY_ON, NULL, 0);
    HAL_Delay(100);
}

void ili9341_display_reset(void)
{
    HAL_GPIO_WritePin(DISP_RESX_GPIO_Port, DISP_RESX_Pin, GPIO_PIN_RESET);
    HAL_Delay(100);
    HAL_GPIO_WritePin(DISP_RESX_GPIO_Port, DISP_RESX_Pin, GPIO_PIN_SET);
    HAL_Delay(100);
}
