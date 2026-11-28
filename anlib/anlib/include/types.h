#pragma once

typedef unsigned int ERR_CODE;
typedef unsigned short WORD;
typedef unsigned short ADDR;
typedef unsigned char BYTE;
typedef unsigned char BIT;

struct AN_DeviceInfo {
	char SerialNumber[32];
	unsigned long ID;
	ADDR MemSize;
	short Number;
};

#define		AN_INTERRUPT_MASK			0x00
#define		AN_CONFIG1					0x01
#define		AN_CONFIG2					0x02
#define		AN_COMMAND					0x03
#define		AN_COMMAND_STACK_POINTER	0x03
#define		AN_CONTROL_WORD				0x04
#define		AN_TIME_TAG					0x05
#define		AN_INTERRUPT_STATUS			0x06
#define		AN_CONFIG3					0x07
#define		AN_CONFIG4					0x08
#define		AN_CONFIG5					0x09
#define		AN_DATA_STACK_ADDRESS		0x0A
#define		AN_FRAME_TIME_REMAINING		0x0B
#define		AN_MESSAGE_TIME_REMAINING	0x0C
#define		AN_BC_FRAME_TIME			0x0D
#define		AN_RT_LAST_COMMAND			0x0D
#define		AN_MT_TRIGGER				0x0D
#define		AN_RT_STATUS_WORD			0x0E
#define		AN_RT_BIT_WORD				0x0F
#define		AN_MRT_ADDRESS				0x10
#define		AN_MRT_CONFIG1				0x11
#define		AN_MRT_STATUS				0x15
#define		AN_MRT_INTERRUPT_STATUS		0x16
//lve new config
#define		AN_CONFIG6					0x18
#define		AN_WD_TIMER_CPU				0x19
#define		AN_MRT_COMMAND_WORD			0x1D
#define		AN_MRT_STATUS_WORD			0x1E
//Test mode registers 0x10-0x17 are not defined here
//but still accessible
#define		AN_EXTERNAL_CONFIG			0x20
#define		AN_EXTERNAL_RT_ADDRESS		0x21
#define		AN_EXTERNAL_CDIVIDER		0x22
#define		AN_EXTERNAL_FLOG_ID			0x23
// USB
#define		AN_EXTERNAL_USB_POWER				0x24
#define		AN_EXTERNAL_USB_FIRMWARE_VERSION	0x25
#define		AN_EXTERNAL_USB_COMMAND				0x26
// Делитель тактовой частоты
#define		AN_CLOCK_12MHz1		1
#define		AN_CLOCK_16MHz1		0
#define		AN_CLOCK_24MHz1		2
#define		AN_CLOCK_48MHz1		3