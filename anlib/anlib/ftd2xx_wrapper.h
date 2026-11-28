#pragma once

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_CreateDeviceInfoList_t)(
	LPDWORD lpdwNumDevs
	);

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_GetDeviceInfoList_t)(
	FT_DEVICE_LIST_INFO_NODE *pDest,
	LPDWORD lpdwNumDevs
	);

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_Open_t)(
	int deviceNumber,
	FT_HANDLE *pHandle
	);

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_Close_t)(
    FT_HANDLE ftHandle
    );

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_SetTimeouts_t)(
    FT_HANDLE ftHandle,
	ULONG ReadTimeout,
	ULONG WriteTimeout
	);

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_Read_t)(
    FT_HANDLE ftHandle,
    LPVOID lpBuffer,
    DWORD dwBytesToRead,
    LPDWORD lpBytesReturned
    );

typedef FTD2XX_API 
FT_STATUS (WINAPI *FT_Write_t)(
    FT_HANDLE ftHandle,
    LPVOID lpBuffer,
    DWORD dwBytesToWrite,
    LPDWORD lpBytesWritten
    );

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_GetQueueStatus_t)(
    FT_HANDLE ftHandle,
	DWORD *dwRxBytes
	);

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_SetEventNotification_t)(
    FT_HANDLE ftHandle,
	DWORD Mask,
	PVOID Param
	);

typedef FTD2XX_API
FT_STATUS (WINAPI *FT_SetLatencyTimer_t)(
    FT_HANDLE ftHandle,
    UCHAR ucLatency
    );

typedef struct {
    int initialized;
    void* handle;

    FT_CreateDeviceInfoList_t   FT_CreateDeviceInfoList;
    FT_GetDeviceInfoList_t      FT_GetDeviceInfoList;
    FT_Open_t                   FT_Open;
    FT_Close_t                  FT_Close;
    FT_SetTimeouts_t            FT_SetTimeouts;
    FT_Read_t                   FT_Read;
    FT_Write_t                  FT_Write;
    FT_GetQueueStatus_t         FT_GetQueueStatus;
	FT_SetEventNotification_t	FT_SetEventNotification;
	FT_SetLatencyTimer_t		FT_SetLatencyTimer;
} ftd2xx_api_t;

extern ftd2xx_api_t ftd2xx_api;

#ifndef ACCESS_FTD2XX_WRAPPER_H_INTERNAL
#define FT_CreateDeviceInfoList ftd2xx_api.FT_CreateDeviceInfoList
#define FT_GetDeviceInfoList    ftd2xx_api.FT_GetDeviceInfoList
#define FT_Open                 ftd2xx_api.FT_Open
#define FT_Close                ftd2xx_api.FT_Close
#define FT_SetTimeouts          ftd2xx_api.FT_SetTimeouts
#define FT_Read                 ftd2xx_api.FT_Read
#define FT_Write                ftd2xx_api.FT_Write
#define FT_GetQueueStatus       ftd2xx_api.FT_GetQueueStatus
#define FT_SetEventNotification	ftd2xx_api.FT_SetEventNotification
#define FT_SetLatencyTimer		ftd2xx_api.FT_SetLatencyTimer 
#endif

int InitFtd2xxApi();
void CloseFtd2xxApi();