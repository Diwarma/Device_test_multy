#pragma once
#include "anlib.h"

ERR_CODE init_close_Lib_Test();

ERR_CODE getDevice_Test();

ERR_CODE open_close_Dev_Test();

ERR_CODE Reg_Test();

ERR_CODE Call_Test();

ERR_CODE Memory_Test();

ERR_CODE RT_Config();

ERR_CODE WRCheckReg(ADDR Addr, WORD Val, Device* Dev);