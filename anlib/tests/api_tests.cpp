#include <iostream>
#include <iomanip>
#include <string>
#include "api_tests.h"

ERR_CODE S = 0;

ERR_CODE errorToConsole(ERR_CODE S, std::string FancName){
	std::cout << FancName << " error " << std::to_string(S) << ": " << getError(S) << std::endl;
	return S;
}

ERR_CODE init_close_Lib_Test(){
	S = DeviceManager::self()->initLib();
	if (S)
		return errorToConsole(S, "initLib");

	S = DeviceManager::self()->closeLib();
	if (S)
		return errorToConsole(S, "closeLib");
	return 0;
}

ERR_CODE getDevice_Test(){
	S = DeviceManager::self()->initLib();
	if (S)
		return errorToConsole(S, "initLib");

	int NumDev;
	S = DeviceManager::self()->getNumDevice(NumDev);
	if (S)
		return errorToConsole(S, "getNumDevice");

	AN_DeviceInfo Info;
	Device* Dev = nullptr;
	for (int i = 0; i < NumDev; i++){
		S = DeviceManager::self()->getDeviceInfo(i, Info);
		if (S)
			return errorToConsole(S, "getDeviceInfo");

		S = DeviceManager::self()->getDevice(i, Dev);
		if (S)
			return errorToConsole(S, "getDevice(Slot)");
		if (!Dev)
			return errorToConsole(100, "getDevice(Slot)");
		Dev = nullptr;
	}

	S = DeviceManager::self()->closeLib();
	if (S)
		return errorToConsole(S, "closeLib");
	return 0;
}

ERR_CODE open_close_Dev_Test(){
	S = DeviceManager::self()->initLib();
	if (S)
		return errorToConsole(S, "initLib");

	int NumDev;
	S = DeviceManager::self()->getNumDevice(NumDev);
	if (S)
		return errorToConsole(S, "getNumDevice");

	AN_DeviceInfo Info;
	Device* Dev = nullptr;
	for (int i = 0; i < NumDev; i++){
		Dev = nullptr;
		S = DeviceManager::self()->getDevice(i, Dev);
		if (S)
			return errorToConsole(S, "getDevice(Slot)");
		if (!Dev)
			return errorToConsole(100, "getDevice(Slot)");

		if (Dev->isOpen())
			return errorToConsole(100, "isOpen");
		S = Dev->open();
		if (S)
			return errorToConsole(S, "open");
		if (!Dev->isOpen())
			return errorToConsole(100, "isOpen");

		S = Dev->close();
		if (S)
			return errorToConsole(S, "close");
		if (Dev->isOpen())
			return errorToConsole(100, "isOpen");
	}

	S = DeviceManager::self()->closeLib();
	if (S)
		return errorToConsole(S, "closeLib");
	return 0;
}

ERR_CODE Reg_Test(){

	std::srand(std::time(0));

	S = DeviceManager::self()->initLib();
	if (S)
		return errorToConsole(S, "initLib");

	int NumDev;
	S = DeviceManager::self()->getNumDevice(NumDev);
	if (S)
		return errorToConsole(S, "getNumDevice");

	AN_DeviceInfo Info;
	Device* Dev = nullptr;
	for (int i = 0; i < NumDev; i++){
		Dev = nullptr;
		S = DeviceManager::self()->getDevice(i, Dev);
		if (S)
			return errorToConsole(S, "getDevice(Slot)");
		if (!Dev)
			return errorToConsole(100, "getDevice(Slot)");

		if (Dev->isOpen())
			return errorToConsole(100, "isOpen");
		S = Dev->open();
		if (S)
			return errorToConsole(S, "open");
		if (!Dev->isOpen())
			return errorToConsole(100, "isOpen");

		S = Dev->readReg();
		if (S)
			return errorToConsole(S, "readReg");
		std::vector<WORD> ReadReg(200);
		for (int i = 0; i < 200; i++) {
			S = Dev->getReg(i, ReadReg[i]);
			if (i != 0x18 && i > 0x25){
				if (!S)
					return errorToConsole(S, "getReg");
			}
			else
				if (S)
					return errorToConsole(S, "getReg");
		}

		std::vector<WORD> WriteReg(200);
		REG reg;
		for (int i = 0; i < 200; i++) {
			if (i == 0x3 ||
				i == 0x5 ||
				i == 0x6 ||
				i == 0xb ||
				i == 0xc ||
				i == 0xe ||
				i == 0xf)
				continue;

			reg.Addr = i;
			reg.Value = (WORD)rand();
			WriteReg[i] = reg.Value;

			S = Dev->addReg(reg);
			if (i != 0x18 && i > 0x25){
				if (!S)
					return errorToConsole(S, "addReg");
			}
			else{
				if (S)
					return errorToConsole(S, "addReg");
				S = Dev->writeReg();
				if (S)
					return errorToConsole(S, "writeReg");
				S = Dev->readReg();
				if (S)
					return errorToConsole(S, "readReg");
				WORD tmp;
				S = Dev->getReg(i, tmp);
				if (S)
					return errorToConsole(S, "getReg");
				if (tmp != WriteReg[i])
					return errorToConsole(0, "writeReg");
			}
		}

		S = Dev->close();
		if (S)
			return errorToConsole(S, "close");
		if (Dev->isOpen())
			return errorToConsole(100, "isOpen");
	}

	S = DeviceManager::self()->closeLib();
	if (S)
		return errorToConsole(S, "closeLib");
	return 0;
}


ERR_CODE Call_Test(){
	S = DeviceManager::self()->initLib();
	if (S)
		return errorToConsole(S, "initLib");

	int NumDev;
	S = DeviceManager::self()->getNumDevice(NumDev);
	if (S)
		return errorToConsole(S, "getNumDevice");

	Device* Dev;
	for (int i = 0; i < NumDev; i++){
		Dev = nullptr;
		S = DeviceManager::self()->getDevice(i, Dev);
		if (S)
			return errorToConsole(S, "getDevice(Slot)");
		if (!Dev)
			return errorToConsole(100, "getDevice(Slot)");

		if (Dev->isOpen())
			return errorToConsole(100, "isOpen");
		S = Dev->open();
		if (S)
			return errorToConsole(S, "open");
		if (!Dev->isOpen())
			return errorToConsole(100, "isOpen");
		std::vector<ADDR> CallArr;
		for (int i = 0; i < 30; i++) {
			CallArr.push_back(rand() & 0xfff);
			S = Dev->callRam(CallArr.back());
			if (S)
				return errorToConsole(S, "callRam");

		}
		S = Dev->readMemory();
		if (S)
			return errorToConsole(S, "readMemory");
		for (const auto &el : CallArr) {
			WORD Val;
			S = Dev->getRam(el, Val);
			if (S)
				return errorToConsole(S, "getRam");
			std::cout << "Ram[" << el << "] " << Val << std::endl;
		}

		S = Dev->close();
		if (S)
			return errorToConsole(S, "close");
		if (Dev->isOpen())
			return errorToConsole(100, "isOpen");
	}

	S = DeviceManager::self()->closeLib();
	if (S)
		return errorToConsole(S, "closeLib");
	return 0;
}

ERR_CODE Memory_Test(){
	return 0;
}


ERR_CODE RT_Config(){
	S = DeviceManager::self()->initLib();
	if (S)
		return errorToConsole(S, "initLib");

	int NumDev;
	S = DeviceManager::self()->getNumDevice(NumDev);
	if (S)
		return errorToConsole(S, "getNumDevice");

	if (!NumDev){
		std::cout << "0 device" << std::endl;
		return 0;
	}
	AN_DeviceInfo Info;
	for (int i = 0; i < NumDev; i++) {
		S = DeviceManager::self()->getDeviceInfo(i, Info);
		if (S)
			return errorToConsole(S, "getDeviceInfo");
		std::cout << "[" << i << "] SN: " << Info.SerialNumber << std::endl;
	}
	std::cout << "Enter DevNum: ";
	int N;
	std::cin >> N;

	if (N < 0 || N >= NumDev){
		std::cout << "Error DevNum!" << std::endl;
		return 100;
	}
	std::cout << std::endl;

	Device* Dev;
	S = DeviceManager::self()->getDevice(0, Dev);
	if (S)
		return errorToConsole(S, "getDevice(Slot)");

	S = Dev->open();
	if (S)
		return errorToConsole(S, "open");

	for (ADDR i = 0; i < 0xfff; i++) {
		S = Dev->addRam(i, (WORD)0);
		if (S)
			return errorToConsole(S, "addRam");
	}
	S = Dev->writeMemory();
	if (S)
		return errorToConsole(S, "writeMemory");

	//Конфигурация ОУ
	//Сброс
	S = WRCheckReg(AN_COMMAND, 0x0001, Dev);
	if (S)
		return errorToConsole(S, "WRCheckReg");
	//
	S = WRCheckReg(AN_CONFIG3, 0x8001, Dev);
	if (S)
		return errorToConsole(S, "WRCheckReg");

	//Закрытие устройства
	S = Dev->close();
	if (S)
		return errorToConsole(S, "close");
	S = DeviceManager::self()->closeLib();
	if (S)
		return errorToConsole(S, "closeLib");
	return 0;
}

ERR_CODE WRCheckReg(ADDR Addr, WORD Val, Device* Dev){
	REG reg;
	reg.Addr = Addr;
	reg.Value = Val;
	S = Dev->addReg(reg);
	if (S)
		return errorToConsole(S, "addReg");
	S = Dev->writeReg();
	if (S)
		return errorToConsole(S, "writeReg");
	S = Dev->readReg();
	if (S)
		return errorToConsole(S, "readReg");
	S = Dev->getReg(reg);
	if (S)
		return errorToConsole(S, "getReg");
	std::cout << "[" << Addr << "] 0x" << std::hex << std::setw(4) << std::setfill('0') << Val << " 0x" << std::hex << std::setw(4) << std::setfill('0') << reg.Value << std::endl;

	return 0;
}