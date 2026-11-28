#if defined(_WINDOWS)
#include <windows.h>
#else
#include <dlfcn.h>
#endif

#include <stdio.h>
#include <string.h>

#include "access_platform.h"

#if defined(_WINDOWS)
#include "ftd2xx.h"
#else
#include <ftd2xx.h>
#endif

#define ACCESS_FTD2XX_WRAPPER_H_INTERNAL
#include "ftd2xx_wrapper.h"

#if DRV_USB
#define WRAP_DLL 1
#endif

#if WRAP_DLL
#ifdef _WINDOWS

#define LOAD_LIBRARY(api, name) do { \
if (!api.handle) api.handle = LoadLibrary(name); \
if (!api.handle) return 0; \
} while (0)

#define GET_ADDRESS(api, func) do { \
	api.func = (func ## _t) GetProcAddress(api.handle, #func); \
if (!api.func) return 0; \
} while (0)
#else
#define LOAD_LIBRARY(api, name) do { \
if (!api.handle) api.handle = dlopen(name, RTLD_NOW | RTLD_GLOBAL); \
if (!api.handle) return 0; \
} while (0)

#define GET_ADDRESS(api, func) do { \
	api.func = (func ## _t) dlsym(api.handle, #func); \
if (!api.func) return 0; \
} while (0)
#endif
#elif WRAP_SIMULATOR
#define LOAD_LIBRARY(api, name) api.handle = NULL

#define GET_ADDRESS(api, func) api.func = &func

#else 
#define LOAD_LIBRARY(api, name) return 0

#define GET_ADDRESS(api, func) return 0
#endif

ftd2xx_api_t ftd2xx_api = {
    0, 0, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL, NULL
};
    
int InitFtd2xxApi(void)
{
    ftd2xx_api_t api;

    if (ftd2xx_api.initialized) {
        return 1;
    }

    memset(&api, 0, sizeof(api));
#if _WINDOWS    
	LOAD_LIBRARY(api, "ftd2xx.dll");
#else
    LOAD_LIBRARY(api, "libftd2xx.so");
#endif
    GET_ADDRESS(api, FT_CreateDeviceInfoList);
    GET_ADDRESS(api, FT_GetDeviceInfoList);
    GET_ADDRESS(api, FT_Open);
    GET_ADDRESS(api, FT_Close);
    GET_ADDRESS(api, FT_SetTimeouts);
    GET_ADDRESS(api, FT_Read);
    GET_ADDRESS(api, FT_Write);
    GET_ADDRESS(api, FT_GetQueueStatus);
    GET_ADDRESS(api, FT_SetEventNotification);
    GET_ADDRESS(api, FT_SetLatencyTimer);

    api.initialized = 1;

    ftd2xx_api = api;

    return 1;
}

void CloseFtd2xxApi()
{
#if defined(__linux__)
	dlclose(ftd2xx_api.handle);
#else
	FreeLibrary(ftd2xx_api.handle);
#endif
	ftd2xx_api.handle = 0;
	ftd2xx_api.initialized = 0;
}

