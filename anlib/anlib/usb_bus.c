#define _CRT_SECURE_NO_DEPRECATE
#if defined(WIN32) || defined(_WIN64)
#include <windows.h>
#endif
#include <assert.h>

#define _MSP_INTERNAL_

#include "usb_bus.h"
#include "errors.h"
#include "ftd2xx_wrapper.h"
#include <stdlib.h>
#include <string.h>

ERR_CODE usbBusInit(UsbBus** usbBus)
{
    FT_STATUS ftStatus;
    FT_DEVICE_LIST_INFO_NODE *devInfo;
    FT_HANDLE *ftHandle;
    UsbBus* bus;
    DWORD devCount = 0;

    if (InitFtd2xxApi() != 1) {
        // LoadLibrary или GetProcAddress завершились с ошибкой
        return ERROR_SYSTEM_ERROR;
    }

    ftStatus = FT_CreateDeviceInfoList(&devCount);
    if(ftStatus != FT_OK) {
        SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

    if (!devCount) {
        return ERROR_DEVICES_NOT_FOUND;
    }

    devInfo = (FT_DEVICE_LIST_INFO_NODE*) malloc (sizeof(FT_DEVICE_LIST_INFO_NODE)*devCount);
    if (devInfo == NULL) {
        return ERROR_NO_HOST_MEMORY;
    }

    ftStatus = FT_GetDeviceInfoList(devInfo, &devCount);
    if(ftStatus != FT_OK) {
		SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

    ftHandle = (FT_HANDLE*) malloc (sizeof(FT_HANDLE)*devCount);
    if (ftHandle == NULL) {
        free(devInfo);
        return ERROR_NO_HOST_MEMORY;
    }
    memset(ftHandle, 0, sizeof(FT_HANDLE)*devCount);

    bus = (UsbBus*) malloc (sizeof(UsbBus));
    if (bus == NULL) {
        free(ftHandle);
        free(devInfo);
        return ERROR_NO_HOST_MEMORY;
    }
    memset(bus, 0, sizeof(UsbBus));

    bus->devCount = devCount;
    bus->devInfo = devInfo;
    bus->ftHandle = ftHandle;

    *usbBus = bus;

    return NOERROR;
}

ERR_CODE usbBusCleanup(UsbBus* bus)
{
    DWORD i;

    for (i = 0; i < bus->devCount; i++) {
        usbDeviceClose(bus, i);
    }

	CloseFtd2xxApi();
    bus->devCount = 0;
    free(bus->devInfo);
    bus->devInfo = NULL;
    free(bus->ftHandle);
    bus->ftHandle = NULL;

    return NOERROR;
}

int usbDeviceCount(UsbBus* bus)
{
    return bus->devCount;
}

ERR_CODE usbDeviceInfo(UsbBus* bus, int n, UsbDeviceInfo* info)
{
    int size = sizeof(bus->devInfo[n].SerialNumber);

    assert(sizeof(bus->devInfo[n].SerialNumber) < sizeof(info->SerialNumber));

	if (strlen(bus->devInfo[n].SerialNumber) > 0)
		strncpy(info->SerialNumber, bus->devInfo[n].SerialNumber, size);
	else
		strncpy(info->SerialNumber, "00000000", 9);

	info->identified = strlen(bus->devInfo[n].Description) > 0;
	info->an = ((strcmp(bus->devInfo[n].Description, "USB-AN") == 0) || (strcmp(bus->devInfo[n].Description, "USB <-> MIL1553") == 0)) && (bus->devInfo[n].ID == 0x04036001);
	info->ID = bus->devInfo[n].ID;
	info->Slot = n;
    return NOERROR;
}

ERR_CODE usbUpdateAllDeviceInfo(UsbBus* bus);

ERR_CODE usbUpdateDeviceInfo(UsbBus* bus, int n, UsbDeviceInfo* info)
{
	if (strlen(bus->devInfo[n].Description) == 0)
		usbUpdateAllDeviceInfo(bus);
	return usbDeviceInfo(bus, n, info);
}

ERR_CODE usbUpdateAllDeviceInfo(UsbBus* bus)
{
	FT_STATUS ftStatus;
	FT_DEVICE_LIST_INFO_NODE *devInfo;
	DWORD devCount, devNo;

	ftStatus = FT_CreateDeviceInfoList(&devCount);
	if(ftStatus != FT_OK) {
		SetSubsystemError(ftStatus);
		return ERROR_USB_FTDI_ERROR;
	}

	if (devCount == 0)
		return NOERROR;

	if (devCount != bus->devCount)
		return NOERROR;

	devInfo = (FT_DEVICE_LIST_INFO_NODE*) malloc (sizeof(FT_DEVICE_LIST_INFO_NODE)*devCount);
	if (devInfo == NULL) {
		return ERROR_NO_HOST_MEMORY;
	}

	ftStatus = FT_GetDeviceInfoList(devInfo, &devCount);
	if(ftStatus != FT_OK) {
		SetSubsystemError(ftStatus);
		return ERROR_USB_FTDI_ERROR;
	}

	for (devNo = 0; devNo < devCount; devNo++)
	{
		if (strlen(bus->devInfo[devNo].Description)==0 &&
			strlen(devInfo[devNo].Description)!=0)
		{
			strcpy(bus->devInfo[devNo].Description, devInfo[devNo].Description);
			strcpy(bus->devInfo[devNo].SerialNumber, devInfo[devNo].SerialNumber);
		}
	}

	free(devInfo);
	return NOERROR;
}

ERR_CODE usbDeviceOpen(UsbBus* bus, int n)
{
    FT_STATUS ftStatus;
    FT_HANDLE ftHandle;

    ftStatus = FT_Open(n, &ftHandle);
    if(ftStatus != FT_OK) {
        SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

    ftStatus = FT_SetTimeouts(ftHandle, 0, 0);
    if(ftStatus != FT_OK) {
        FT_Close(ftHandle);
        SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

	ftStatus = FT_SetLatencyTimer(ftHandle, 2);
    if(ftStatus != FT_OK) {
        FT_Close(ftHandle);
        SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

    bus->ftHandle[n] = ftHandle;

    return NOERROR;
}

ERR_CODE usbDeviceClose(UsbBus* bus, int n)
{
    FT_STATUS ftStatus;

	ftStatus = FT_Close(bus->ftHandle[n]);
    bus->ftHandle[n] = NULL;

    if(ftStatus != FT_OK) {
        SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

    return NOERROR;
}

FT_STATUS __usbDeviceWrite(FT_HANDLE ftHandle, unsigned char* buf, DWORD size)
{
    FT_STATUS ftStatus;
    DWORD count;

    ftStatus = FT_Write(ftHandle, buf, size, &count);
    if(ftStatus != FT_OK) {
        return ftStatus;
    } else if (size != count) {
        return FT_IO_ERROR;
    }

    return FT_OK;
}

ERR_CODE usbDeviceWrite(UsbBus* bus, int n, unsigned char* buf, int size)
{
    FT_STATUS ftStatus;

    ftStatus = __usbDeviceWrite(bus->ftHandle[n], buf, size);
    if(ftStatus != FT_OK) {
        SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

    return NOERROR;
}

FT_STATUS __usbDeviceRead(FT_HANDLE ftHandle, unsigned char* buf, DWORD size, DWORD *actSize)
{
    FT_STATUS ftStatus;
    DWORD count, rcount;

    ftStatus = FT_GetQueueStatus(ftHandle, &count);
    if(ftStatus != FT_OK) {
        return ftStatus;
    }

	if (size != count) {
		return FT_IO_ERROR;
	}
	/*
	if (count == 0)
	{
		*actSize = 0;
		return FT_OK;
	}
	
	if (count > size)
		printf("");
		//count = size;
	*/
    ftStatus = FT_Read(ftHandle, buf, count, &rcount);
    if(ftStatus != FT_OK) {
        return ftStatus;
    }
	else if (rcount != count)
	{
        return FT_IO_ERROR;
	}

	*actSize = count;

    return FT_OK;
}

ERR_CODE usbDeviceRead(UsbBus* bus, int n, unsigned char* buf, int size, int *actSize)
{
    FT_STATUS ftStatus;

	if (bus && bus->ftHandle)
	    ftStatus = __usbDeviceRead(bus->ftHandle[n], buf, size, actSize);
	else {
		return ERROR_INTERNAL_INTEGRITY_ERROR;
	}

    if(ftStatus != FT_OK) {
        SetSubsystemError(ftStatus);
        return ERROR_USB_FTDI_ERROR;
    }

    return NOERROR;
}

ERR_CODE usbSetEvent(UsbBus* bus, int n, PVOID Handle)
{
    FT_STATUS ftStatus;
	DWORD evMask = Handle? FT_EVENT_RXCHAR : 0;

	ftStatus = FT_SetEventNotification(bus->ftHandle[n], evMask, Handle);
	if (ftStatus != FT_OK)
	{
		SetSubsystemError(ftStatus);
		return ERROR_USB_FTDI_ERROR;
	}

	return NOERROR;
}
