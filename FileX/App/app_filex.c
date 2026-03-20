/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file    app_filex.c
  * @author  MCD Application Team
  * @brief   FileX applicative file
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2026 STMicroelectronics.
  * All rights reserved.
  *
  * This software is licensed under terms that can be found in the LICENSE file
  * in the root directory of this software component.
  * If no LICENSE file comes with this software, it is provided AS-IS.
  *
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "app_filex.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "nor_flash_circuit.h"
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* Main thread stack size */
#define FX_APP_THREAD_STACK_SIZE         512
/* Main thread priority */
#define FX_APP_THREAD_PRIO               10
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* Main thread global data structures.  */
TX_THREAD       fx_app_thread;

/* USER CODE BEGIN PV */
UINT            status;
FX_MEDIA        media;
// FX_FILE         file;
unsigned char   media_memory[512];
CHAR            next_name[FX_MAX_LONG_NAME_LEN];
// LX_NOR_FLASH    nor_flash;
CHAR            *current_default_dir;
CHAR            current_default_dir_buf[100];

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/

/* Main thread entry function.  */
void fx_app_thread_entry(ULONG thread_input);

/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/**
  * @brief  Application FileX Initialization.
  * @param memory_ptr: memory pointer
  * @retval int
*/
UINT MX_FileX_Init(VOID *memory_ptr)
{
  UINT ret = FX_SUCCESS;
  TX_BYTE_POOL *byte_pool = (TX_BYTE_POOL*)memory_ptr;
  VOID *pointer;

/* USER CODE BEGIN MX_FileX_MEM_POOL */

/* USER CODE END MX_FileX_MEM_POOL */

/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/*Allocate memory for the main thread's stack*/
  ret = tx_byte_allocate(byte_pool, &pointer, FX_APP_THREAD_STACK_SIZE, TX_NO_WAIT);

/* Check FX_APP_THREAD_STACK_SIZE allocation*/
  if (ret != FX_SUCCESS)
  {
    return TX_POOL_ERROR;
  }

/* Create the main thread.  */
  ret = tx_thread_create(&fx_app_thread, FX_APP_THREAD_NAME, fx_app_thread_entry, 0, pointer, FX_APP_THREAD_STACK_SIZE,
                         FX_APP_THREAD_PRIO, FX_APP_PREEMPTION_THRESHOLD, FX_APP_THREAD_TIME_SLICE, FX_APP_THREAD_AUTO_START);

/* Check main thread creation */
  if (ret != FX_SUCCESS)
  {
    return TX_THREAD_ERROR;
  }

/* USER CODE BEGIN MX_FileX_Init */

/* USER CODE END MX_FileX_Init */

/* Initialize FileX.  */
  fx_system_initialize();

/* USER CODE BEGIN MX_FileX_Init 1*/
  // mx25l6433f_chip_erase();

  // status = fx_media_format(&media, fx_stm32_levelx_nor_driver, (void *)NOR_CUSTOM_DRIVER_ID, 
  //                          media_memory, sizeof(media_memory),
  //                          "NOR_DISK",1,32,
  //                          0,8064,512,
  //                          4,1,1);
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }
 
  // status = fx_media_open(&media, "NOR_DISK", fx_stm32_levelx_nor_driver, 
  //                        (void *)NOR_CUSTOM_DRIVER_ID, media_memory, 
  //                        sizeof(media_memory));
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_get(&media, &current_default_dir);
  // snprintf(current_default_dir_buf, sizeof(current_default_dir_buf), "%s", current_default_dir);
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_create(&media, "dir1");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_file_create(&media, "file1.txt");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_set(&media, "\\dir1");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_get(&media, &current_default_dir);
  // snprintf(current_default_dir_buf, sizeof(current_default_dir_buf), "%s", current_default_dir);
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_create(&media, "dir2");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_file_create(&media, "file2.txt");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_set(&media, "\\dir1\\dir2");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_get(&media, &current_default_dir);
  // snprintf(current_default_dir_buf, sizeof(current_default_dir_buf), "%s", current_default_dir);
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_file_create(&media, "file3.txt");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_set(&media, "\\");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_get(&media, &current_default_dir);
  // snprintf(current_default_dir_buf, sizeof(current_default_dir_buf), "%s", current_default_dir);
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_first_entry_find(&media, next_name);
  // if (status == FX_NO_MORE_ENTRIES) 
  // {
  //    ; // 遍历完成
  // } else if (status != FX_SUCCESS) 
  // {
  //     while(1);
  // }

  // while(1) {
  //   status = fx_directory_next_entry_find(&media, next_name);
  //   if (status == FX_NO_MORE_ENTRIES) {
  //       break;  // 遍历完成
  //   } else if (status != FX_SUCCESS) {
  //       // 错误处理
  //       while(1);
  //   }
  //   // 处理找到的条目：printf("%s\n", next_name);
  // }
  
  // status = fx_directory_default_set(&media, "\\dir1");
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_default_get(&media, &current_default_dir);
  // snprintf(current_default_dir_buf, sizeof(current_default_dir_buf), "%s", current_default_dir);
  // if (status != FX_SUCCESS)
  // {
  //   while(1);
  // }

  // status = fx_directory_first_entry_find(&media, next_name);
  // if (status == FX_NO_MORE_ENTRIES) 
  // {
  //    ; // 遍历完成
  // } else if (status != FX_SUCCESS) 
  // {
  //     while(1);
  // }

  // while(1) {
  //   status = fx_directory_next_entry_find(&media, next_name);
  //   if (status == FX_NO_MORE_ENTRIES) {
  //       break;  // 遍历完成
  //   } else if (status != FX_SUCCESS) {
  //       // 错误处理
  //       while(1);
  //   }
  //   // 处理找到的条目：printf("%s\n", next_name);
  // }

  // status = fx_media_close(&media);
  // if (status != FX_SUCCESS)  {
  //   while(1);
  // }
/* USER CODE END MX_FileX_Init 1*/

  return ret;
}

/**
 * @brief  Main thread entry.
 * @param thread_input: ULONG user argument used by the thread entry
 * @retval none
*/
 void fx_app_thread_entry(ULONG thread_input)
 {

/* USER CODE BEGIN fx_app_thread_entry 0*/
  status = fx_media_open(&media, "NOR_DISK", fx_stm32_levelx_nor_driver, 
                         (void *)NOR_CUSTOM_DRIVER_ID, media_memory, 
                         sizeof(media_memory));
  if (status != FX_SUCCESS)
  {
    while(1);
  }
/* USER CODE END fx_app_thread_entry 0*/

/* USER CODE BEGIN fx_app_thread_entry 1*/
  tx_thread_delete(tx_thread_identify());
/* USER CODE END fx_app_thread_entry 1*/
}

/* USER CODE BEGIN 1 */

/* USER CODE END 1 */
