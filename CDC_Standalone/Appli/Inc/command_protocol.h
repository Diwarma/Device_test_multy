
#ifndef COMMAND_PROTOCOL_H
#define COMMAND_PROTOCOL_H

#include <stdint.h>

#define CMD_HEADER       0xA5U
#define CMD_WRITE_MASK   0x80U
#define CMD_COUNT_MASK   0x3FU

#define CMD_MAX_WORDS    62U
#define CMD_HEADER_SIZE  4U
#define CMD_MAX_SIZE     128U

void Protocol_Init(void);

uint16_t Protocol_GetRequestSize(
    const uint8_t *header
);

uint16_t Protocol_Process(
    const uint8_t *request,
    uint16_t requestSize,
    uint8_t *response
);

#endif
