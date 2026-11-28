#pragma once

#include "types.h"
#include "ftd2xx.h"

#ifdef __cplusplus
extern "C" {
#endif

struct __UsbBus {
	DWORD devCount;
	FT_DEVICE_LIST_INFO_NODE *devInfo;
	FT_HANDLE *ftHandle;
};

typedef struct UsbDeviceInfo {
	BIT identified;
	BIT an;
	char SerialNumber[32];
	unsigned long ID;
	short Slot;
} UsbDeviceInfo;

typedef struct __UsbBus UsbBus;

ERR_CODE usbBusInit(UsbBus** bus);
ERR_CODE usbBusCleanup(UsbBus* bus);

int usbDeviceCount(UsbBus* bus);
ERR_CODE usbDeviceInfo(UsbBus* bus, int n, UsbDeviceInfo* info);
ERR_CODE usbUpdateDeviceInfo(UsbBus* bus, int n, UsbDeviceInfo* info);

ERR_CODE usbDeviceOpen(UsbBus* bus, int n);
ERR_CODE usbDeviceClose(UsbBus* bus, int n);

ERR_CODE usbDeviceRead(UsbBus* bus, int n, unsigned char* buf, int size, int *actSize);
ERR_CODE usbDeviceWrite(UsbBus* bus, int n, unsigned char* buf, int size);

ERR_CODE usbSetEvent(UsbBus* bus, int n, PVOID Handle);

#ifdef __cplusplus
}
#endif