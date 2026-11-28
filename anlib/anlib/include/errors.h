#pragma once
#include "types.h"

#ifdef __cplusplus
extern "C" {
#endif

ERR_CODE GetSubsystemError();
void SetSubsystemError(ERR_CODE errcode);

#define NOERROR							0
#define ERROR_SYSTEM_ERROR				1
#define ERROR_NO_HOST_MEMORY			2
#define ERROR_INTERNAL_INTEGRITY_ERROR	3
#define ERROR_USB_FTDI_ERROR			4
#define ERROR_DEVICES_NOT_FOUND			5
#define ERROR_ADDRESS_OUT_OF_RAM			6
#define ERROR_INVALID_DEV_SLOT				7

#ifdef __cplusplus
}
#endif