/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * File Name          : freertos.c
  * Description        : Code for freertos applications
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
#include "FreeRTOS.h"
#include "task.h"
#include "main.h"
#include "FreeRTOS.h"
#include "cmsis_os2.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usb_device.h"
#include "usbd_cdc_if.h"
#include "command_protocol.h"
#include <string.h>
/* USER CODE END Includes */

/* Private typedef -----------------------------------------------------------*/
/* USER CODE BEGIN PTD */

/* USER CODE END PTD */

/* Private define ------------------------------------------------------------*/
/* USER CODE BEGIN PD */

/* USER CODE END PD */

/* Private macro -------------------------------------------------------------*/
/* USER CODE BEGIN PM */

/* USER CODE END PM */

/* Private variables ---------------------------------------------------------*/
/* USER CODE BEGIN Variables */
volatile uint32_t rtosErrorCode = 0;
const char * volatile rtosErrorTask = NULL;

static uint8_t commandBuffer[CMD_MAX_SIZE];
static uint8_t responseBuffer[CMD_MAX_SIZE];

volatile uint32_t usbRxBytes = 0;
volatile uint32_t usbTxBytes = 0;

volatile uint32_t usbCommandCount = 0;
volatile uint32_t usbReadCount = 0;
volatile uint32_t usbWriteCount = 0;
volatile uint32_t usbProtocolErrors = 0;
volatile uint32_t usbTxErrors = 0;

extern USBD_HandleTypeDef hUsbDeviceHS;

volatile uint32_t usbTaskCounter = 0;
volatile uint32_t fpgaTaskCounter = 0;

/* USER CODE END Variables */
/* Definitions for USBTask */
osThreadId_t USBTaskHandle;
const osThreadAttr_t USBTask_attributes = {
  .name = "USBTask",
  .stack_size = 1024 * 4,
  .priority = (osPriority_t) osPriorityAboveNormal,
};
/* Definitions for FPGATask */
osThreadId_t FPGATaskHandle;
const osThreadAttr_t FPGATask_attributes = {
  .name = "FPGATask",
  .stack_size = 512 * 4,
  .priority = (osPriority_t) osPriorityNormal,
};
/* Definitions for fpgaMutex */
osMutexId_t fpgaMutexHandle;
const osMutexAttr_t fpgaMutex_attributes = {
  .name = "fpgaMutex"
};
/* Definitions for usbRxSemaphore */
osSemaphoreId_t usbRxSemaphoreHandle;
const osSemaphoreAttr_t usbRxSemaphore_attributes = {
  .name = "usbRxSemaphore"
};
/* Definitions for usbTxSemaphore */
osSemaphoreId_t usbTxSemaphoreHandle;
const osSemaphoreAttr_t usbTxSemaphore_attributes = {
  .name = "usbTxSemaphore"
};

/* Private function prototypes -----------------------------------------------*/
/* USER CODE BEGIN FunctionPrototypes */
static uint8_t USB_SendResponse(
    uint8_t *data,
    uint16_t size
);
/* USER CODE END FunctionPrototypes */

void StartUSBTask(void *argument);
void StartFPGATask(void *argument);

void MX_FREERTOS_Init(void); /* (MISRA C 2004 rule 8.1) */

/* Hook prototypes */
void vApplicationStackOverflowHook(xTaskHandle xTask, char *pcTaskName);
void vApplicationMallocFailedHook(void);

/* USER CODE BEGIN 4 */
void vApplicationStackOverflowHook(
    TaskHandle_t xTask,
    char *pcTaskName)
{
    rtosErrorCode = 1;
    rtosErrorTask = pcTaskName;

    Error_Handler();
}
/* USER CODE END 4 */

/* USER CODE BEGIN 5 */
void vApplicationMallocFailedHook(void)
{
	rtosErrorCode = 2;

    Error_Handler();
}
/* USER CODE END 5 */

/**
  * @brief  FreeRTOS initialization
  * @param  None
  * @retval None
  */
void MX_FREERTOS_Init(void) {
  /* USER CODE BEGIN Init */

  /* USER CODE END Init */
  /* Create the mutex(es) */
  /* creation of fpgaMutex */
  fpgaMutexHandle = osMutexNew(&fpgaMutex_attributes);

  /* USER CODE BEGIN RTOS_MUTEX */
  /* add mutexes, ... */
  /* USER CODE END RTOS_MUTEX */

  /* Create the semaphores(s) */
  /* creation of usbRxSemaphore */
  usbRxSemaphoreHandle = osSemaphoreNew(1, 0, &usbRxSemaphore_attributes);

  /* creation of usbTxSemaphore */
  usbTxSemaphoreHandle = osSemaphoreNew(1, 0, &usbTxSemaphore_attributes);

  /* USER CODE BEGIN RTOS_SEMAPHORES */
  /* add semaphores, ... */
  /* USER CODE END RTOS_SEMAPHORES */

  /* USER CODE BEGIN RTOS_TIMERS */
  /* start timers, add new ones, ... */
  /* USER CODE END RTOS_TIMERS */

  /* USER CODE BEGIN RTOS_QUEUES */
  /* add queues, ... */
  /* USER CODE END RTOS_QUEUES */

  /* Create the thread(s) */
  /* creation of USBTask */
  USBTaskHandle = osThreadNew(StartUSBTask, NULL, &USBTask_attributes);

  /* creation of FPGATask */
  FPGATaskHandle = osThreadNew(StartFPGATask, NULL, &FPGATask_attributes);

  /* USER CODE BEGIN RTOS_THREADS */
  if (USBTaskHandle == NULL ||
      FPGATaskHandle == NULL ||
      fpgaMutexHandle == NULL ||
      usbRxSemaphoreHandle == NULL ||
      usbTxSemaphoreHandle == NULL)
  {
      Error_Handler();
  }
  /* USER CODE END RTOS_THREADS */

  /* USER CODE BEGIN RTOS_EVENTS */
  /* add events, ... */
  /* USER CODE END RTOS_EVENTS */

}

/* USER CODE BEGIN Header_StartUSBTask */
/**
  * @brief  Function implementing the USBTask thread.
  * @param  argument: Not used
  * @retval None
  */
/* USER CODE END Header_StartUSBTask */

void StartUSBTask(void *argument)
{
    /* USER CODE BEGIN StartUSBTask */

    (void)argument;

    uint16_t commandLength = 0;
    uint16_t expectedLength = 0;

    uint8_t rxByte;

    Protocol_Init();

    if (USB_CDC_BufferInit() != USBD_OK)
    {
        Error_Handler();
    }

    MX_USB_DEVICE_Init();

    for (;;)
    {
        usbTaskCounter++;

        /* Ожидание подключения USB */

        if (hUsbDeviceHS.dev_state !=
            USBD_STATE_CONFIGURED)
        {
            commandLength = 0;
            expectedLength = 0;

            osDelay(10);
            continue;
        }

        /* Получение очередного байта */

        uint32_t received = USB_CDC_Read(
            &rxByte,
            1,
            100
        );

        if (received == 0U)
        {
            if (commandLength != 0U)
            {
                usbProtocolErrors++;

                commandLength = 0;
                expectedLength = 0;
            }

            continue;
        }

        usbRxBytes++;

        /* Поиск начала команды */

        if (commandLength == 0U &&
            rxByte != CMD_HEADER)
        {
            usbProtocolErrors++;
            continue;
        }

        /* Накопление команды */

        commandBuffer[commandLength++] = rxByte;

        /* Получен полный заголовок */

        if (commandLength == CMD_HEADER_SIZE)
        {
            expectedLength =
                Protocol_GetRequestSize(commandBuffer);

            if (expectedLength == 0U)
            {
                usbProtocolErrors++;

                commandLength = 0;
                continue;
            }
        }

        /* Ожидание полной команды */

        if (expectedLength == 0U ||
            commandLength < expectedLength)
        {
            continue;
        }

        /* Обработка команды */

        uint16_t responseLength = Protocol_Process(
            commandBuffer,
            commandLength,
            responseBuffer
        );

        if (responseLength > 0U)
        {
            usbCommandCount++;

            if (commandBuffer[1] & CMD_WRITE_MASK)
            {
                usbWriteCount++;
            }
            else
            {
                usbReadCount++;
            }

            /* Отправка ответа */

            if (USB_SendResponse(
                    responseBuffer,
                    responseLength))
            {
                HAL_GPIO_TogglePin(
                    GPIOD,
                    GPIO_PIN_10
                );
            }
        }
        else
        {
            usbProtocolErrors++;
        }

        /* Подготовка к следующей команде */

        commandLength = 0;
        expectedLength = 0;
    }

    /* USER CODE END StartUSBTask */
}


/* USER CODE BEGIN Header_StartFPGATask */
/**
* @brief Function implementing the FPGATask thread.
* @param argument: Not used
* @retval None
*/
/* USER CODE END Header_StartFPGATask */
void StartFPGATask(void *argument)
{
  /* USER CODE BEGIN StartFPGATask */
  /* Infinite loop */
    (void)argument;

    for (;;)
    {
        fpgaTaskCounter++;
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
        osDelay(200);
    }
  /* USER CODE END StartFPGATask */
}

/* Private application code --------------------------------------------------*/
/* USER CODE BEGIN Application */

static uint8_t USB_SendResponse(
    uint8_t *data,
    uint16_t size)
{
    /* Очистка семафора */

    while (osSemaphoreAcquire(
               usbTxSemaphoreHandle, 0) == osOK)
    {
    }

    /* Запуск передачи */

    if (CDC_Transmit_HS(data, size) != USBD_OK)
    {
        usbTxErrors++;
        return 0;
    }

    /* Ожидание завершения передачи */

    if (osSemaphoreAcquire(
            usbTxSemaphoreHandle, 1000) != osOK)
    {
        usbTxErrors++;

        /* Не допускаем перезаписи активного буфера */
        Error_Handler();

        return 0;
    }

    usbTxBytes += size;

    return 1;
}

/* USER CODE END Application */

