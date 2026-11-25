/* USER CODE BEGIN Header */
/**
  ******************************************************************************
  * @file           : main.c
  * @brief          : Main program body
  ******************************************************************************
  * @attention
  *
  * Copyright (c) 2024 STMicroelectronics.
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
#include "main.h"
#include "usbpd.h"
#include "usb_device.h"

/* Private includes ----------------------------------------------------------*/
/* USER CODE BEGIN Includes */
#include "usbd_cdc_if.h"
#include <string.h>
#include <stdio.h>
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

TIM_HandleTypeDef htim3;

UART_HandleTypeDef huart3;
DMA_HandleTypeDef handle_GPDMA1_Channel0;

/* USER CODE BEGIN PV */

/* USER CODE END PV */

/* Private function prototypes -----------------------------------------------*/
static void MX_GPIO_Init(void);
static void MX_GPDMA1_Init(void);
static void MX_UCPD1_Init(void);
/* USER CODE BEGIN PFP */

/* USER CODE END PFP */

/* Private user code ---------------------------------------------------------*/
/* USER CODE BEGIN 0 */

/* USER CODE END 0 */

/**
  * @brief  The application entry point.
  * @retval int
  */

extern USBD_HandleTypeDef hUsbDeviceHS;
extern PCD_HandleTypeDef hpcd_USB_OTG_HS;

// Буфер для теста скорости
#define TEST_BUFFER_SIZE  (64 * 1024)  // 64 KB
static uint8_t testBuffer[TEST_BUFFER_SIZE];
static uint32_t lastTick = 0;
static uint32_t totalBytes = 0;
static uint8_t speedTestActive = 0;
static uint32_t testCounter = 0;

volatile uint8_t tx_complete_flag = 0;
/* USER CODE END PV */



/*
int main(void) {
    SCB_EnableICache();
    SCB_EnableDCache();

    HAL_Init();
    SystemCoreClockUpdate();

    // USER CODE BEGIN Init
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_10 | GPIO_PIN_13;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOD, &g);

    g.Pin = GPIO_PIN_7;
    HAL_GPIO_Init(GPIOB, &g);

    for(int i = 0; i < 3; i++) {
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10 | GPIO_PIN_13, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
        HAL_Delay(200);
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10 | GPIO_PIN_13, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET);
        HAL_Delay(200);
    }

    // ========== USB HS (ВНУТРЕННИЙ PHY) ==========
    __HAL_RCC_USB_OTG_HS_CLK_ENABLE();

    __HAL_RCC_USB_OTG_HS_FORCE_RESET();
    HAL_Delay(10);
    __HAL_RCC_USB_OTG_HS_RELEASE_RESET();
    HAL_Delay(10);

    HAL_PWREx_EnableUSBVoltageDetector();
    HAL_Delay(10);
    // USER CODE END Init

    MX_GPIO_Init();
    MX_USB_DEVICE_Init();

    // USER CODE BEGIN 2

    // ====== ИНИЦИАЛИЗАЦИЯ ТАЙМЕРА ДЛЯ МИКРОСЕКУНД ======
    __HAL_RCC_TIM2_CLK_ENABLE();
    TIM_HandleTypeDef htim2 = {0};
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = (SystemCoreClock / 1000000) - 1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFFFFFF;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_Base_Init(&htim2);
    HAL_TIM_Base_Start(&htim2);

    #define micros() TIM2->CNT
    #define micros_elapsed(start) ((TIM2->CNT >= start) ? (TIM2->CNT - start) : (0xFFFFFFFF - start + TIM2->CNT))

    HAL_Delay(500);

    // Ждем конфигурации USB
    uint32_t timeout = 0;
    char debug[512];

    while (hUsbDeviceHS.dev_state != USBD_STATE_CONFIGURED && timeout < 10000) {
        HAL_Delay(100);
        timeout += 100;
        if (timeout % 1000 == 0) {
            sprintf(debug, "Waiting USB... State: %d\r\n", hUsbDeviceHS.dev_state);
            CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
        }
    }

    if (hUsbDeviceHS.dev_state != USBD_STATE_CONFIGURED) {
        uint8_t msg[] = "USB NOT CONFIGURED!\r\n";
        CDC_Transmit_HS(msg, sizeof(msg) - 1);
        while(1) {
            HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
            HAL_Delay(500);
        }
    }

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_SET);
    uint8_t msg[] = "USB CONFIGURED! Starting Echo Test...\r\n";
    CDC_Transmit_HS(msg, sizeof(msg) - 1);
    HAL_Delay(100);



    // Размеры пакетов для теста
    const uint32_t packet_sizes[] = {16, 32, 64, 128, 256, 512, 1024};
    const uint32_t num_sizes = sizeof(packet_sizes) / sizeof(packet_sizes[0]);
    const uint32_t ITERATIONS_PER_SIZE = 50;

    uint8_t *tx_buffer = NULL;
    uint8_t *rx_buffer = NULL;
    uint32_t bytes_received = 0;
    uint32_t start_time, end_time;
    uint32_t total_time, min_time, max_time;
    uint32_t success_count;
    uint32_t echo_errors = 0;

    // Заголовок таблицы результатов
    sprintf(debug, "\r\n=== USB ECHO TEST ===\r\n");
    sprintf(debug + strlen(debug), "System Clock: %lu Hz\r\n", SystemCoreClock);
    sprintf(debug + strlen(debug), "Iterations per size: %lu\r\n", ITERATIONS_PER_SIZE);
    sprintf(debug + strlen(debug), "\r\nSize(B)\tAvg(us)\tMin(us)\tMax(us)\tErrors\tThroughput(KB/s)\r\n");
    CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
    HAL_Delay(100);

    // Тест для каждого размера
    for(uint32_t size_idx = 0; size_idx < num_sizes; size_idx++) {
        uint32_t packet_size = packet_sizes[size_idx];

        // Выделяем память
        if(tx_buffer != NULL) {
            free(tx_buffer);
            tx_buffer = NULL;
        }
        if(rx_buffer != NULL) {
            free(rx_buffer);
            rx_buffer = NULL;
        }

        tx_buffer = (uint8_t*)malloc(packet_size);
        rx_buffer = (uint8_t*)malloc(packet_size);

        if(tx_buffer == NULL || rx_buffer == NULL) {
            sprintf(debug, "Memory allocation failed for %lu bytes!\r\n", packet_size);
            CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
            continue;
        }

        // Заполняем тестовыми данными с уникальным паттерном
        for(uint32_t i = 0; i < packet_size; i++) {
            tx_buffer[i] = (uint8_t)((i + size_idx * 7) % 256);
        }

        // Прогрев (10 циклов)
        for(int i = 0; i < 10; i++) {
            // Отправляем
            if(CDC_Transmit_HS(tx_buffer, packet_size) == USBD_OK) {
                // Ждем ответ
                uint32_t wait_timeout = 0;
                while(wait_timeout < 5000) { // 5 мс таймаут
                    // ВАЖНО: проверяем, есть ли данные
                    if(CDC_Receive_HS_User(rx_buffer, &bytes_received) == USBD_OK && bytes_received > 0) {
                        // Проверяем эхо
                        if(bytes_received == packet_size &&
                           memcmp(tx_buffer, rx_buffer, packet_size) == 0) {
                            break;
                        }
                    }
                    HAL_Delay(1);
                    wait_timeout++;
                }
            }
            HAL_Delay(5);
        }
        HAL_Delay(10);

        // Основной тест
        total_time = 0;
        min_time = 0xFFFFFFFF;
        max_time = 0;
        success_count = 0;
        echo_errors = 0;

        for(uint32_t i = 0; i < ITERATIONS_PER_SIZE; i++) {
            // Начинаем измерение
            start_time = micros();

            // 1. Отправляем пакет
            if(CDC_Transmit_HS(tx_buffer, packet_size) != USBD_OK) {
                HAL_Delay(1);
                i--;
                continue;
            }

            // 2. Ждем эхо-ответ от хоста
            uint8_t echo_received = 0;
            uint32_t wait_timeout = 0;
            bytes_received = 0;

            while(wait_timeout < 10000) { // 10 мс таймаут
                // Пытаемся получить данные
                if(CDC_Receive_HS_User(rx_buffer, &bytes_received) == USBD_OK && bytes_received > 0) {
                    // Проверяем, что получили правильный ответ
                    if(bytes_received == packet_size) {
                        if(memcmp(tx_buffer, rx_buffer, packet_size) == 0) {
                            echo_received = 1;
                            break;
                        } else {
                            // Данные не совпадают - ошибка эха
                            echo_errors++;
                            // Продолжаем ждать правильный пакет
                            bytes_received = 0;
                        }
                    }
                }
                HAL_Delay(1);
                wait_timeout++;
            }

            if(echo_received) {
                end_time = micros_elapsed(start_time);

                total_time += end_time;
                if(end_time < min_time) min_time = end_time;
                if(end_time > max_time) max_time = end_time;
                success_count++;
            } else {
                // Таймаут - пакет потерян
                echo_errors++;

                // Сбрасываем RX буфер
                bytes_received = 0;
                memset(rx_buffer, 0, packet_size);

                // Если слишком много ошибок, выходим
                if(echo_errors > 10) {
                    sprintf(debug, "Too many errors (%lu), stopping test for size %lu\r\n",
                            echo_errors, packet_size);
                    CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
                    break;
                }
            }
        }

        // Выводим результаты для этого размера
        if(success_count > 0) {
            uint32_t avg_time = total_time / success_count;
            float throughput = 0;
            if(avg_time > 0) {
                throughput = (float)(packet_size * 1000000.0) / (float)(avg_time * 1024.0);
            }

            sprintf(debug, "%lu\t\t%lu\t%lu\t%lu\t%lu\t%.2f\r\n",
                    packet_size, avg_time, min_time, max_time, echo_errors, throughput);
            CDC_Transmit_HS((uint8_t*)debug, strlen(debug));

            // Мигаем светодиодом для индикации прогресса
            HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
        } else {
            sprintf(debug, "%lu\t\tFAILED\t-\t-\t%lu\t-\r\n", packet_size, echo_errors);
            CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
        }

        HAL_Delay(50);
    }

    // Освобождаем память
    if(tx_buffer != NULL) {
        free(tx_buffer);
        tx_buffer = NULL;
    }
    if(rx_buffer != NULL) {
        free(rx_buffer);
        rx_buffer = NULL;
    }

    // Финальное сообщение
    sprintf(debug, "\r\n=== ECHO TEST COMPLETED ===\r\n");
    sprintf(debug + strlen(debug), "Test finished successfully!\r\n");
    CDC_Transmit_HS((uint8_t*)debug, strlen(debug));

    // Мигаем для индикации завершения
    while(1) {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
        HAL_Delay(500);

        // Периодически отправляем heartbeat
        uint8_t heartbeat[] = "Heartbeat: Echo test ready\r\n";
        CDC_Transmit_HS(heartbeat, sizeof(heartbeat) - 1);
    }

    // USER CODE END 2
}
*/
#define PKT_START_MARKER 0xAA
#define PKT_END_MARKER   0xBB
int main(void) {
    SCB_EnableICache();
    SCB_EnableDCache();

    HAL_Init();
    SystemCoreClockUpdate();

    // USER CODE BEGIN Init
    __HAL_RCC_GPIOD_CLK_ENABLE();
    __HAL_RCC_GPIOB_CLK_ENABLE();

    GPIO_InitTypeDef g = {0};
    g.Pin = GPIO_PIN_10 | GPIO_PIN_13;
    g.Mode = GPIO_MODE_OUTPUT_PP;
    g.Pull = GPIO_NOPULL;
    g.Speed = GPIO_SPEED_FREQ_LOW;
    HAL_GPIO_Init(GPIOD, &g);

    g.Pin = GPIO_PIN_7;
    HAL_GPIO_Init(GPIOB, &g);

    for(int i = 0; i < 5; i++) {
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10 | GPIO_PIN_13, GPIO_PIN_SET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_SET);
        HAL_Delay(2000);
        HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10 | GPIO_PIN_13, GPIO_PIN_RESET);
        HAL_GPIO_WritePin(GPIOB, GPIO_PIN_7, GPIO_PIN_RESET);
        HAL_Delay(200);
    }

    // ========== USB HS (ВНУТРЕННИЙ PHY) ==========
    __HAL_RCC_USB_OTG_HS_CLK_ENABLE();
    __HAL_RCC_USB_OTG_HS_FORCE_RESET();
    HAL_Delay(10);
    __HAL_RCC_USB_OTG_HS_RELEASE_RESET();
    HAL_Delay(10);
    HAL_PWREx_EnableUSBVoltageDetector();
    HAL_Delay(10);
    // USER CODE END Init

    MX_GPIO_Init();
    MX_USB_DEVICE_Init();
    HAL_Delay(1000);

    char speed_msg[128];

    if (hUsbDeviceHS.dev_speed == USBD_SPEED_HIGH) {
        sprintf(speed_msg, "USB SPEED: HIGH-SPEED (480 Mbps) [%d]\r\n", hUsbDeviceHS.dev_speed);
    } else if (hUsbDeviceHS.dev_speed == USBD_SPEED_FULL) {
        sprintf(speed_msg, "USB SPEED: FULL-SPEED (12 Mbps) [%d] !!!\r\n", hUsbDeviceHS.dev_speed);
    } else {
        sprintf(speed_msg, "USB SPEED: UNKNOWN (%d)\r\n", hUsbDeviceHS.dev_speed);
    }
    CDC_Transmit_HS((uint8_t*)speed_msg, strlen(speed_msg));
    HAL_Delay(100);

    char debug[512];
    uint32_t usb_clock = HAL_RCC_GetPCLK2Freq();
    sprintf(debug, "USB Clock: %lu Hz\r\n", usb_clock);
    CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
    HAL_Delay(100);

    // USER CODE BEGIN 2

    // ====== ИНИЦИАЛИЗАЦИЯ ТАЙМЕРА ДЛЯ МИКРОСЕКУНД ======
    __HAL_RCC_TIM2_CLK_ENABLE();
    TIM_HandleTypeDef htim2 = {0};
    htim2.Instance = TIM2;
    htim2.Init.Prescaler = (SystemCoreClock / 1000000) - 1;
    htim2.Init.CounterMode = TIM_COUNTERMODE_UP;
    htim2.Init.Period = 0xFFFFFFFF;
    htim2.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
    htim2.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
    HAL_TIM_Base_Init(&htim2);
    HAL_TIM_Base_Start(&htim2);

    #define micros() TIM2->CNT
    #define micros_elapsed(start) ((TIM2->CNT >= start) ? (TIM2->CNT - start) : (0xFFFFFFFF - start + TIM2->CNT))

    HAL_Delay(500);

    // Ждем конфигурации USB
    uint32_t timeout = 0;

    while (hUsbDeviceHS.dev_state != USBD_STATE_CONFIGURED && timeout < 10000) {
        HAL_Delay(100);
        timeout += 100;
        if (timeout % 1000 == 0) {
            sprintf(debug, "Waiting USB... State: %d\r\n", hUsbDeviceHS.dev_state);
            CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
        }
    }

    if (hUsbDeviceHS.dev_state != USBD_STATE_CONFIGURED) {
        uint8_t msg[] = "USB NOT CONFIGURED!\r\n";
        CDC_Transmit_HS(msg, sizeof(msg) - 1);
        while(1) {
            HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
            HAL_Delay(500);
        }
    }

    HAL_GPIO_WritePin(GPIOD, GPIO_PIN_10, GPIO_PIN_SET);
    uint8_t msg[] = "USB CONFIGURED! Speed: HS (480 Mbit/s)\r\n";
    CDC_Transmit_HS(msg, sizeof(msg) - 1);
    HAL_Delay(100);

    // ====== ТЕСТ ======
    uint8_t test_start[] = "\r\n=== STARTING TESTS ===\r\n\r\n";
    CDC_Transmit_HS(test_start, sizeof(test_start) - 1);
    HAL_Delay(50);

    const uint32_t packet_size = 4094;
    const uint32_t ITERATIONS = 50;

    uint8_t *tx_buffer = NULL;
    uint8_t *rx_buffer = NULL;
    uint32_t bytes_received = 0;
    uint32_t start_time, end_time;
    uint32_t total_time = 0;
    uint32_t min_time = 0xFFFFFFFF;
    uint32_t max_time = 0;
    uint32_t success_count = 0;
    uint32_t error_count = 0;

    uint8_t echo_received = 0;
    uint32_t wait_timeout = 0;
    bytes_received = packet_size;

    // Выделяем память
    tx_buffer = (uint8_t*)malloc(packet_size);
    rx_buffer = (uint8_t*)malloc(packet_size);

    if(tx_buffer == NULL || rx_buffer == NULL) {
        uint8_t msg[] = "Memory allocation failed!\r\n";
        CDC_Transmit_HS(msg, sizeof(msg) - 1);
        while(1) {
            HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
            HAL_Delay(500);
        }
    }

    // Заполняем тестовыми данными
    for(uint32_t i = 0; i < packet_size; i++) {
        tx_buffer[i] = (uint8_t)(i % 256);
    }
    char version_msg[] = "VERSION 2.0 - NEW CODE\r\n";
    CDC_Transmit_HS((uint8_t*)version_msg, strlen(version_msg));
    HAL_Delay(100);

    sprintf(debug, "Packet size: %lu bytes\r\n", packet_size);
    sprintf(debug + strlen(debug), "Iterations: %lu\r\n", ITERATIONS);
    sprintf(debug + strlen(debug), "USB Speed: %s\r\n",
            hUsbDeviceHS.dev_speed == USBD_SPEED_HIGH ? "High-Speed (480 Mbps)" : "Full-Speed (12 Mbps)");
    CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
    HAL_Delay(100);

    // ============================================================
    // ОСНОВНОЙ ЦИКЛ ТЕСТА - ОПТИМИЗИРОВАННЫЙ
    // ============================================================
    for(uint32_t i = 0; i < ITERATIONS; i++) {
        tx_complete_flag = 0;
        echo_received = 0;

        // Замеряем время отправки
        start_time = micros();

        // Отправляем данные
        CDC_Transmit_HS(tx_buffer, packet_size);

        // ====== ОЖИДАНИЕ ЗАВЕРШЕНИЯ ПЕРЕДАЧИ ======
        while(tx_complete_flag == 0) {
            // Минимальная задержка, чтобы не нагружать CPU
            __NOP();
        }

        while(1) {
            if(rxDataReady) {
                echo_received = 1;
                bytes_received = rxDataLength;
                rxDataReady = 0;
                break;
            }
            __NOP();
        }

        end_time = micros_elapsed(start_time);
        /*
        // ========== ОТПРАВЛЯЕМ PKT ==========
        char pkt_msg[128];
        float kb_speed = (float)(packet_size * 1000000.0) / (float)(end_time * 1024.0);
        float mb_speed = (float)(packet_size * 1000000.0 * 8) / (float)(end_time * 1000000.0);

        snprintf(pkt_msg, sizeof(pkt_msg),
                 "[PKT] %lu,%lu,%.2f,%.2f\r\n",
                 packet_size, end_time, kb_speed, mb_speed);
        CDC_Transmit_HS((uint8_t*)pkt_msg, strlen(pkt_msg));

        if(echo_received) {
            total_time += end_time;
            if(end_time < min_time) min_time = end_time;
            if(end_time > max_time) max_time = end_time;
            success_count++;
        } else {
            error_count++;
            // Сообщение об ошибке - только если действительно ошибка
            // sprintf(debug, "No echo at iteration %lu\r\n", i + 1);
            // CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
        }

        // Прогресс - только каждые 50 итераций для уменьшения нагрузки
        if((i + 1) % 50 == 0) {
            sprintf(debug, "Progress: %lu/%lu\r\n", i + 1, ITERATIONS);
            CDC_Transmit_HS((uint8_t*)debug, strlen(debug));
        }

        // Минимальная задержка между итерациями
        HAL_Delay(1);

    */
    }
    // ====== ВЫВОД ИТОГОВОЙ СТАТИСТИКИ ======
    /*
    char summary[512];
    sprintf(summary, "\r\n=== TEST COMPLETE ===\r\n");
    sprintf(summary + strlen(summary), "Success: %lu, Errors: %lu\r\n", success_count, error_count);
    if(success_count > 0) {
        uint32_t avg_time = total_time / success_count;
        float avg_kb = (float)(packet_size * 1000000.0) / (float)(avg_time * 1024.0);
        float avg_mb = (float)(packet_size * 1000000.0 * 8) / (float)(avg_time * 1000000.0);
        sprintf(summary + strlen(summary), "Average time: %lu us\r\n", avg_time);
        sprintf(summary + strlen(summary), "Min time: %lu us\r\n", min_time);
        sprintf(summary + strlen(summary), "Max time: %lu us\r\n", max_time);
        sprintf(summary + strlen(summary), "Average speed: %.2f KB/s, %.2f Mbps\r\n", avg_kb, avg_mb);
    }
    CDC_Transmit_HS((uint8_t*)summary, strlen(summary));

    */
    HAL_Delay(100);

    free(tx_buffer);

    // Мигаем для индикации завершения
    while(1) {
        HAL_GPIO_TogglePin(GPIOD, GPIO_PIN_13);
        HAL_Delay(1000);
    }
    // USER CODE END 2
}

/**
  * @brief GPDMA1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPDMA1_Init(void)
{

  /* USER CODE BEGIN GPDMA1_Init 0 */

  /* USER CODE END GPDMA1_Init 0 */

  /* Peripheral clock enable */
  __HAL_RCC_GPDMA1_CLK_ENABLE();

  /* GPDMA1 interrupt Init */
    HAL_NVIC_SetPriority(GPDMA1_Channel0_IRQn, 6, 0);
    HAL_NVIC_EnableIRQ(GPDMA1_Channel0_IRQn);
    HAL_NVIC_SetPriority(GPDMA1_Channel1_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(GPDMA1_Channel1_IRQn);
    HAL_NVIC_SetPriority(GPDMA1_Channel2_IRQn, 0, 0);
    HAL_NVIC_EnableIRQ(GPDMA1_Channel2_IRQn);

  /* USER CODE BEGIN GPDMA1_Init 1 */

  /* USER CODE END GPDMA1_Init 1 */
  /* USER CODE BEGIN GPDMA1_Init 2 */

  /* USER CODE END GPDMA1_Init 2 */

}

/**
  * @brief TIM3 Initialization Function
  * @param None
  * @retval None
  */
void MX_TIM3_Init(void)
{

  /* USER CODE BEGIN TIM3_Init 0 */

  /* USER CODE END TIM3_Init 0 */

  TIM_SlaveConfigTypeDef sSlaveConfig = {0};
  TIM_MasterConfigTypeDef sMasterConfig = {0};

  /* USER CODE BEGIN TIM3_Init 1 */

  /* USER CODE END TIM3_Init 1 */
  htim3.Instance = TIM3;
  htim3.Init.Prescaler = 3199;
  htim3.Init.CounterMode = TIM_COUNTERMODE_UP;
  htim3.Init.Period = 4999;
  htim3.Init.ClockDivision = TIM_CLOCKDIVISION_DIV1;
  htim3.Init.AutoReloadPreload = TIM_AUTORELOAD_PRELOAD_DISABLE;
  if (HAL_TIM_Base_Init(&htim3) != HAL_OK)
  {
    Error_Handler();
  }
  sSlaveConfig.SlaveMode = TIM_SLAVEMODE_DISABLE;
  sSlaveConfig.InputTrigger = TIM_TS_ITR0;
  if (HAL_TIM_SlaveConfigSynchro(&htim3, &sSlaveConfig) != HAL_OK)
  {
    Error_Handler();
  }
  sMasterConfig.MasterOutputTrigger = TIM_TRGO_RESET;
  sMasterConfig.MasterSlaveMode = TIM_MASTERSLAVEMODE_DISABLE;
  if (HAL_TIMEx_MasterConfigSynchronization(&htim3, &sMasterConfig) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN TIM3_Init 2 */

  /* USER CODE END TIM3_Init 2 */

}

/**
  * @brief UCPD1 Initialization Function
  * @param None
  * @retval None
  */
static void MX_UCPD1_Init(void)
{

  /* USER CODE BEGIN UCPD1_Init 0 */

  /* USER CODE END UCPD1_Init 0 */

  LL_GPIO_InitTypeDef GPIO_InitStruct = {0};
  LL_DMA_InitTypeDef DMA_InitStruct = {0};

  /* Peripheral clock enable */
  LL_APB1_GRP2_EnableClock(LL_APB1_GRP2_PERIPH_UCPD1);

  LL_AHB4_GRP1_EnableClock(LL_AHB4_GRP1_PERIPH_GPIOM);
  /**UCPD1 GPIO Configuration
  PM1   ------> UCPD1_CC2
  PM0   ------> UCPD1_CC1
  */
  GPIO_InitStruct.Pin = LL_GPIO_PIN_1|LL_GPIO_PIN_0;
  GPIO_InitStruct.Mode = LL_GPIO_MODE_ANALOG;
  GPIO_InitStruct.Pull = LL_GPIO_PULL_NO;
  LL_GPIO_Init(GPIOM, &GPIO_InitStruct);

  /* UCPD1 DMA Init */

  /* GPDMA1_REQUEST_UCPD1_RX Init */
  DMA_InitStruct.SrcAddress = 0x00000000U;
  DMA_InitStruct.DestAddress = 0x00000000U;
  DMA_InitStruct.Direction = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  DMA_InitStruct.BlkHWRequest = LL_DMA_HWREQUEST_SINGLEBURST;
  DMA_InitStruct.DataAlignment = LL_DMA_DATA_ALIGN_ZEROPADD;
  DMA_InitStruct.SrcBurstLength = 1;
  DMA_InitStruct.DestBurstLength = 1;
  DMA_InitStruct.SrcDataWidth = LL_DMA_SRC_DATAWIDTH_BYTE;
  DMA_InitStruct.DestDataWidth = LL_DMA_DEST_DATAWIDTH_BYTE;
  DMA_InitStruct.SrcIncMode = LL_DMA_SRC_FIXED;
  DMA_InitStruct.DestIncMode = LL_DMA_DEST_FIXED;
  DMA_InitStruct.Priority = LL_DMA_LOW_PRIORITY_LOW_WEIGHT;
  DMA_InitStruct.BlkDataLength = 0x00000000U;
  DMA_InitStruct.TriggerMode = LL_DMA_TRIGM_BLK_TRANSFER;
  DMA_InitStruct.TriggerPolarity = LL_DMA_TRIG_POLARITY_MASKED;
  DMA_InitStruct.TriggerSelection = 0x00000000U;
  DMA_InitStruct.Request = LL_GPDMA1_REQUEST_UCPD1_RX;
  DMA_InitStruct.TransferEventMode = LL_DMA_TCEM_BLK_TRANSFER;
  DMA_InitStruct.SrcAllocatedPort = LL_DMA_SRC_ALLOCATED_PORT0;
  DMA_InitStruct.DestAllocatedPort = LL_DMA_DEST_ALLOCATED_PORT0;
  DMA_InitStruct.LinkAllocatedPort = LL_DMA_LINK_ALLOCATED_PORT1;
  DMA_InitStruct.LinkStepMode = LL_DMA_LSM_FULL_EXECUTION;
  DMA_InitStruct.LinkedListBaseAddr = 0x00000000U;
  DMA_InitStruct.LinkedListAddrOffset = 0x00000000U;
  LL_DMA_Init(GPDMA1, LL_DMA_CHANNEL_2, &DMA_InitStruct);

  /* GPDMA1_REQUEST_UCPD1_TX Init */
  DMA_InitStruct.SrcAddress = 0x00000000U;
  DMA_InitStruct.DestAddress = 0x00000000U;
  DMA_InitStruct.Direction = LL_DMA_DIRECTION_PERIPH_TO_MEMORY;
  DMA_InitStruct.BlkHWRequest = LL_DMA_HWREQUEST_SINGLEBURST;
  DMA_InitStruct.DataAlignment = LL_DMA_DATA_ALIGN_ZEROPADD;
  DMA_InitStruct.SrcBurstLength = 1;
  DMA_InitStruct.DestBurstLength = 1;
  DMA_InitStruct.SrcDataWidth = LL_DMA_SRC_DATAWIDTH_BYTE;
  DMA_InitStruct.DestDataWidth = LL_DMA_DEST_DATAWIDTH_BYTE;
  DMA_InitStruct.SrcIncMode = LL_DMA_SRC_FIXED;
  DMA_InitStruct.DestIncMode = LL_DMA_DEST_FIXED;
  DMA_InitStruct.Priority = LL_DMA_LOW_PRIORITY_LOW_WEIGHT;
  DMA_InitStruct.BlkDataLength = 0x00000000U;
  DMA_InitStruct.TriggerMode = LL_DMA_TRIGM_BLK_TRANSFER;
  DMA_InitStruct.TriggerPolarity = LL_DMA_TRIG_POLARITY_MASKED;
  DMA_InitStruct.TriggerSelection = 0x00000000U;
  DMA_InitStruct.Request = LL_GPDMA1_REQUEST_UCPD1_TX;
  DMA_InitStruct.TransferEventMode = LL_DMA_TCEM_BLK_TRANSFER;
  DMA_InitStruct.SrcAllocatedPort = LL_DMA_SRC_ALLOCATED_PORT0;
  DMA_InitStruct.DestAllocatedPort = LL_DMA_DEST_ALLOCATED_PORT0;
  DMA_InitStruct.LinkAllocatedPort = LL_DMA_LINK_ALLOCATED_PORT1;
  DMA_InitStruct.LinkStepMode = LL_DMA_LSM_FULL_EXECUTION;
  DMA_InitStruct.LinkedListBaseAddr = 0x00000000U;
  DMA_InitStruct.LinkedListAddrOffset = 0x00000000U;
  LL_DMA_Init(GPDMA1, LL_DMA_CHANNEL_1, &DMA_InitStruct);

  /* UCPD1 interrupt Init */
  NVIC_SetPriority(UCPD1_IRQn, NVIC_EncodePriority(NVIC_GetPriorityGrouping(),0, 0));
  NVIC_EnableIRQ(UCPD1_IRQn);

  /* USER CODE BEGIN UCPD1_Init 1 */

  /* USER CODE END UCPD1_Init 1 */
  /* USER CODE BEGIN UCPD1_Init 2 */

  /* USER CODE END UCPD1_Init 2 */

}

/**
  * @brief USART3 Initialization Function
  * @param None
  * @retval None
  */
void MX_USART3_UART_Init(void)
{

  /* USER CODE BEGIN USART3_Init 0 */

  /* USER CODE END USART3_Init 0 */

  /* USER CODE BEGIN USART3_Init 1 */

  /* USER CODE END USART3_Init 1 */
  huart3.Instance = USART3;
  huart3.Init.BaudRate = 115200;
  huart3.Init.WordLength = UART_WORDLENGTH_8B;
  huart3.Init.StopBits = UART_STOPBITS_1;
  huart3.Init.Parity = UART_PARITY_NONE;
  huart3.Init.Mode = UART_MODE_TX_RX;
  huart3.Init.HwFlowCtl = UART_HWCONTROL_NONE;
  huart3.Init.OverSampling = UART_OVERSAMPLING_16;
  huart3.Init.OneBitSampling = UART_ONE_BIT_SAMPLE_DISABLE;
  huart3.Init.ClockPrescaler = UART_PRESCALER_DIV1;
  huart3.AdvancedInit.AdvFeatureInit = UART_ADVFEATURE_NO_INIT;
  if (HAL_UART_Init(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetTxFifoThreshold(&huart3, UART_TXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_SetRxFifoThreshold(&huart3, UART_RXFIFO_THRESHOLD_1_8) != HAL_OK)
  {
    Error_Handler();
  }
  if (HAL_UARTEx_DisableFifoMode(&huart3) != HAL_OK)
  {
    Error_Handler();
  }
  /* USER CODE BEGIN USART3_Init 2 */

  /* USER CODE END USART3_Init 2 */

}

/**
  * @brief GPIO Initialization Function
  * @param None
  * @retval None
  */
static void MX_GPIO_Init(void)
{
  /* USER CODE BEGIN MX_GPIO_Init_1 */

  /* USER CODE END MX_GPIO_Init_1 */

  /* GPIO Ports Clock Enable */
  __HAL_RCC_GPIOM_CLK_ENABLE();
  __HAL_RCC_GPIOF_CLK_ENABLE();
  __HAL_RCC_GPIOA_CLK_ENABLE();
  __HAL_RCC_GPIOD_CLK_ENABLE();

  /* USER CODE BEGIN MX_GPIO_Init_2 */

  /* USER CODE END MX_GPIO_Init_2 */
}

/* USER CODE BEGIN 4 */

/* USER CODE END 4 */

/**
  * @brief  This function is executed in case of error occurrence.
  * @retval None
  */
void Error_Handler(void)
{
  /* USER CODE BEGIN Error_Handler_Debug */
  /* User can add his own implementation to report the HAL error return state */
  __disable_irq();
  while (1)
  {
  }
  /* USER CODE END Error_Handler_Debug */
}
#ifdef USE_FULL_ASSERT
/**
  * @brief  Reports the name of the source file and the source line number
  *         where the assert_param error has occurred.
  * @param  file: pointer to the source file name
  * @param  line: assert_param error line source number
  * @retval None
  */
void assert_failed(uint8_t *file, uint32_t line)
{
  /* USER CODE BEGIN 6 */
  /* User can add his own implementation to report the file name and line number,
     ex: printf("Wrong parameters value: file %s on line %d\r\n", file, line) */
  /* USER CODE END 6 */
}
#endif /* USE_FULL_ASSERT */
