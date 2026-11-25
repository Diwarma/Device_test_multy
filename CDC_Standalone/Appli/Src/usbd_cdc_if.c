/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : usbd_cdc_if.c
  * @author         : MCD Application Team
  * @brief          : Usb device for Virtual Com Port.
  ******************************************************************************
  */
/* USER CODE END Header */

/* Includes ------------------------------------------------------------------*/
#include "usbd_cdc_if.h"

/* USER CODE BEGIN INCLUDE */
#include <string.h>
/* USER CODE END INCLUDE */

/* Private typedef -----------------------------------------------------------*/
/* Private define ------------------------------------------------------------*/
/* Private macro -------------------------------------------------------------*/

/* USER CODE BEGIN PV */
#define APP_RX_DATA_SIZE  2048
#define APP_TX_DATA_SIZE  2048

static uint8_t UserRxBuffer[APP_RX_DATA_SIZE];
static uint8_t UserTxBuffer[APP_TX_DATA_SIZE];

uint32_t rxDataLength;
 uint8_t rxDataReady;
extern USBD_HandleTypeDef hUsbDeviceHS;
/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
static int8_t CDC_Init_HS(void);
static int8_t CDC_DeInit_HS(void);
static int8_t CDC_Control_HS(uint8_t cmd, uint8_t* pbuf, uint16_t length);
static int8_t CDC_Receive_HS(uint8_t* pbuf, uint32_t *Len);
static int8_t CDC_TransmitCplt_HS(uint8_t *pbuf, uint32_t *Len, uint8_t epnum);

/* USER CODE BEGIN PRIVATE_FUNCTIONS_DECLARATION */

/* USER CODE END PRIVATE_FUNCTIONS_DECLARATION */

USBD_CDC_ItfTypeDef USBD_Interface_fops_HS =
{
  CDC_Init_HS,
  CDC_DeInit_HS,
  CDC_Control_HS,
  CDC_Receive_HS,
  CDC_TransmitCplt_HS
};

/* Private functions ---------------------------------------------------------*/

static int8_t CDC_Init_HS(void)
{
  /* USER CODE BEGIN 8 */
rxDataReady = 0;
rxDataLength = 0;
  USBD_CDC_SetRxBuffer(&hUsbDeviceHS, &UserRxBuffer[0]);
  USBD_CDC_ReceivePacket(&hUsbDeviceHS);
  return USBD_OK;
  /* USER CODE END 8 */
}

static int8_t CDC_DeInit_HS(void)
{
  /* USER CODE BEGIN 9 */
  return USBD_OK;
  /* USER CODE END 9 */
}

static int8_t CDC_Control_HS(uint8_t cmd, uint8_t* pbuf, uint16_t length)
{
  /* USER CODE BEGIN 10 */
  switch(cmd)
  {
    case CDC_SEND_ENCAPSULATED_COMMAND:
      break;

    case CDC_GET_ENCAPSULATED_RESPONSE:
      break;

    case CDC_SET_COMM_FEATURE:
      break;

    case CDC_GET_COMM_FEATURE:
      break;

    case CDC_CLEAR_COMM_FEATURE:
      break;

    case CDC_SET_LINE_CODING:
      break;

    case CDC_GET_LINE_CODING:
      break;

    case CDC_SET_CONTROL_LINE_STATE:
      break;

    case CDC_SEND_BREAK:
      break;

    default:
      break;
  }

  return USBD_OK;
  /* USER CODE END 10 */
}

static int8_t CDC_Receive_HS(uint8_t* Buf, uint32_t *Len)
{
    /* USER CODE BEGIN 11 */
    if(*Len > 0 && *Len <= APP_RX_DATA_SIZE) {
        // Копируем данные в глобальный буфер
        memcpy((void*)UserRxBuffer, Buf, *Len);
        rxDataLength = *Len;
        rxDataReady = 1;

    }

    // Подготавливаем прием следующего пакета
    USBD_CDC_SetRxBuffer(&hUsbDeviceHS, &UserRxBuffer[0]);
    USBD_CDC_ReceivePacket(&hUsbDeviceHS);
    return USBD_OK;
    /* USER CODE END 11 */
}

uint8_t CDC_Transmit_HS(uint8_t* Buf, uint16_t Len)
{
  /* USER CODE BEGIN 12 */

  USBD_CDC_HandleTypeDef *hcdc = (USBD_CDC_HandleTypeDef*)hUsbDeviceHS.pClassData;

  if (hcdc->TxState != 0) {
    return USBD_BUSY;
  }

  USBD_CDC_SetTxBuffer(&hUsbDeviceHS, Buf, Len);
  return USBD_CDC_TransmitPacket(&hUsbDeviceHS);
  /* USER CODE END 12 */
}

static int8_t CDC_TransmitCplt_HS(uint8_t *Buf, uint32_t *Len, uint8_t epnum)
{
  /* USER CODE BEGIN 14 */
  UNUSED(Buf);
  UNUSED(Len);
  UNUSED(epnum);

  extern volatile uint8_t tx_complete_flag;  // Объявляем внешнюю переменную
  tx_complete_flag = 1;  // Сигнализируем о завершении передачи

  return USBD_OK;
  /* USER CODE END 14 */
}

/* USER CODE BEGIN PRIVATE_FUNCTIONS_IMPLEMENTATION */
int8_t CDC_Receive_HS_User (uint8_t* Buf, uint32_t *Len)
{
    // СИГНАЛ: функция вызвана

    if(rxDataReady) {
        rxDataReady = 0;
        uint32_t copy_len = rxDataLength;

        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
        memcpy(Buf, UserRxBuffer, copy_len);
        *Len = copy_len;

        // СИГНАЛ: данные переданы пользователю!
        for(int i = 0; i < 3; i++) {
        	 HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
                HAL_Delay(200);
            }
        return USBD_OK;
    }

    *Len = 0;
    return USBD_FAIL;
}

// Новая функция для получения данных
uint8_t* CDC_Get_Rx_Buffer(void)
{
    return UserRxBuffer;
}
/* USER CODE END PRIVATE_FUNCTIONS_IMPLEMENTATION */
