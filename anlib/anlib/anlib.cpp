#include "anlib.h"

float ANLIB_VERSION = 1.0;

std::map<ERR_CODE, std::string> ErrorMap = {
	{ NOERROR, "Нет ошибок" },
	{ ERROR_SYSTEM_ERROR, "Системная ошибка. Дополнительный код ошибки может быть запрошен у операционной системы. В MS Windows® - при помощи функции GetLastError()." },
	{ ERROR_NO_HOST_MEMORY, "Недостаточно ОЗУ ПЭВМ" },
	{ ERROR_INTERNAL_INTEGRITY_ERROR, "Нарушение целостности внутренних данных; возможно – вследствие ошибочной перезаписи ОЗУ ПЭВМ другими программами" },
	{ ERROR_USB_FTDI_ERROR, "Ошибка драйвера FTDI." },
	{ ERROR_DEVICES_NOT_FOUND, "Устройства не найдены (на шине USB)" },
	{ ERROR_ADDRESS_OUT_OF_RAM, "Ошибка драйвера FTDI." },
	{ ERROR_INVALID_DEV_SLOT, "Устройства не найдены (на шине USB)" }
};

std::string getError(ERR_CODE err){
	std::string Error;
	auto itr = ErrorMap.find(err);
	if (itr != ErrorMap.end()){
		if (err == ERROR_USB_FTDI_ERROR)
			Error = itr->second + ". Код ошибки " + std::to_string(GetSubsystemError());
		else
			Error = itr->second;
	}
	else
		Error = std::to_string(err);
	return Error;
}

float getVersion(){
	return ANLIB_VERSION;
}