
#include "command_protocol.h"
#include <string.h>

/* Виртуальная адресная область ПЛИС */

#define REGISTER_COUNT 65536U

static uint16_t virtualRegisters[REGISTER_COUNT];

/* Чтение 16-битного значения Little Endian */

static uint16_t ReadLE16(const uint8_t *data)
{
    return (uint16_t)(
        (uint16_t)data[0] |
        ((uint16_t)data[1] << 8)
    );
}

/* Запись 16-битного значения Little Endian */

static void WriteLE16(uint8_t *data, uint16_t value)
{
    data[0] = (uint8_t)(value & 0xFFU);
    data[1] = (uint8_t)(value >> 8);
}

/* Инициализация виртуальных регистров */

void Protocol_Init(void)
{
    memset(virtualRegisters, 0,
           sizeof(virtualRegisters));
}

/* Определение размера команды */

uint16_t Protocol_GetRequestSize(
    const uint8_t *header)
{
    if (header[0] != CMD_HEADER)
    {
        return 0;
    }

    if ((header[1] & 0x40U) != 0U)
    {
        return 0;
    }

    uint8_t count = header[1] & CMD_COUNT_MASK;

    if (count == 0U || count > CMD_MAX_WORDS)
    {
        return 0;
    }

    if (header[1] & CMD_WRITE_MASK)
    {
        return CMD_HEADER_SIZE + count * 2U;
    }

    return CMD_HEADER_SIZE;
}

/* Обработка команды */

uint16_t Protocol_Process(
    const uint8_t *request,
    uint16_t requestSize,
    uint8_t *response)
{
    if (requestSize < CMD_HEADER_SIZE)
    {
        return 0;
    }

    uint16_t expectedSize =
        Protocol_GetRequestSize(request);

    if (expectedSize == 0U ||
        requestSize != expectedSize)
    {
        return 0;
    }

    uint8_t count = request[1] & CMD_COUNT_MASK;

    uint16_t address = ReadLE16(&request[2]);

    /* Проверка границ адресной области */

    if ((uint32_t)address + count > REGISTER_COUNT)
    {
        return 0;
    }

    /* Копирование заголовка в ответ */

    memcpy(response, request, CMD_HEADER_SIZE);

    /* Команда записи */

    if (request[1] & CMD_WRITE_MASK)
    {
        for (uint16_t i = 0; i < count; i++)
        {
            virtualRegisters[address + i] =
                ReadLE16(&request[4 + i * 2U]);
        }

        return CMD_HEADER_SIZE;
    }

    /* Команда чтения */

    for (uint16_t i = 0; i < count; i++)
    {
        WriteLE16(
            &response[4 + i * 2U],
            virtualRegisters[address + i]
        );
    }

    return CMD_HEADER_SIZE + count * 2U;
}
