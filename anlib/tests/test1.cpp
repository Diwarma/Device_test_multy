#include "anlib.h"
#include <iostream>
#include <iomanip>

int test1(){

	REG reg;
	WORD Val;
	ERR_CODE result = DeviceManager::self()->initLib();
	if (result)
		std::cout << "InitLib error: " << getError(result) << std::endl;
	
	int num;
	result = DeviceManager::self()->getNumDevice(num);
	if (result)
		std::cout << "getNumDevice error: " << getError(result) << std::endl;
	else
		std::cout << "Number of devices: " << num << std::endl;
	
	AN_DeviceInfo Info0;
	result = DeviceManager::self()->getDeviceInfo(0, Info0);
	if (result)
		std::cout << "getDeviceInfo error: " << getError(result) << std::endl;
	
	Device* Dev;
	result = DeviceManager::self()->getDevice(0, Dev);
	if (result)
		std::cout << "getDevice error: " << getError(result) << std::endl;

	result = Dev->open();
	if (result)
		std::cout << "open error: " << getError(result) << std::endl;

	reg.Addr = 3;
	reg.Value = 0x1;

	result = Dev->addReg(reg);
	if (result)
		std::cout << "addReg error: " << getError(result) << std::endl;

	result = Dev->writeReg();
	if (result)
		std::cout << "writeRegs error: " << getError(result) << std::endl;

	result = Dev->readReg();
	if (result)
		std::cout << "readRegs error: " << getError(result) << std::endl;

	std::cout << "Reg: ";
	for (int i = 0; i < 25; i++) {
		if ((i) % 16 == 0)
			std::cout << std::endl;
		result = Dev->getReg(i, Val);
		if (result)
			std::cout << "getReg error: " << getError(result) << std::endl;
		std::cout << "0x" << std::hex << std::setw(4) << std::setfill('0') << Val << " ";
	}
	std::cout << std::dec << std::endl << std::endl;
	/*
	for (int i = 0; i < 0x26; i++) {
		reg.Addr = i;
		reg.Value = (WORD)rand();
		//reg.Value = 1;

		result = Dev->addReg(reg);
		if (result)
			std::cout << "addReg error: " << getError(result) << std::endl;
		result = Dev->writeReg();
		if (result)
			std::cout << "writeReg error: " << getError(result) << std::endl;
		result = Dev->readReg();
		if (result)
			std::cout << "readReg error: " << getError(result) << std::endl;
		WORD tmp;
		result = Dev->getReg(i, tmp);
		if (result)
			std::cout << "getReg error: " << getError(result) << std::endl;
		std::cout << "Reg[" << std::dec << std::setw(2) << std::setfill('0') << i << "] w: 0x" << std::hex << std::setw(5) << std::setfill('0') << std::to_string(reg.Value);
		std::cout << " r: 0x" << std::hex << std::setw(5) << std::setfill('0') << std::to_string(tmp);
		if (tmp == reg.Value)
			std::cout << "  -  OK" << std::endl;
		else
			std::cout  << std::endl;
	}
	std::cout << std::dec << std::endl;
	
	reg.Addr = 3;
	reg.Value = 0x1;

	result = Dev->addReg(reg);
	if (result)
		std::cout << "addReg error: " << getError(result) << std::endl;

	result = Dev->writeReg();
	if (result)
		std::cout << "writeRegs error: " << getError(result) << std::endl;
		*/
	std::vector<REG> RegArr;
	for (int i = 0; i < 0x26; i++) {
		reg.Addr = i;
		//reg.Value = rand() % 0xffff;
		reg.Value = 0x10;
		RegArr.push_back(reg);
	}

	result = Dev->addReg(RegArr);
	if (result)
		std::cout << "addReg error: " << getError(result) << std::endl;
	result = Dev->writeReg();
	if (result)
		std::cout << "writeReg error: " << getError(result) << std::endl;
	result = Dev->readReg();
	if (result)
		std::cout << "readReg error: " << getError(result) << std::endl;
	for (int i = 0; i < 0x26; i++) {
		WORD tmp;
		result = Dev->getReg(i, tmp);
		if (result)
			std::cout << "getReg error: " << getError(result) << std::endl;
		std::cout << "Reg[" << std::dec << std::setw(2) << std::setfill('0') << i << "] w: 0x";
		std::cout << std::hex << std::setw(5) << std::setfill('0') << RegArr[i].Value;
		std::cout << " r: 0x" << std::hex << std::setw(5) << std::setfill('0') << tmp;
		if (tmp == RegArr[i].Value)
			std::cout << "  -  OK" << std::endl;
		else
			std::cout << std::endl;
	}
	std::cout << std::dec << std::endl;
	
	ADDR memStrat = 0;
	WORD memSize = 0x1000;
	result = Dev->readMemory(memStrat, memSize);
	if (result)
		std::cout << "readMemory error: " << getError(result) << std::endl;
	std::cout << "Memory " << memStrat << " to " << memStrat + memSize - 1;
	for (int i = memStrat; i < memStrat + memSize; i++) {
		if ((i - memStrat) % 16 == 0)
			std::cout << std::endl;
		result = Dev->getRam(i, Val);
		if (result)
			std::cout << "getRam error: " << getError(result) << std::endl;
		std::cout << "0x" << std::hex << std::setw(4) << std::setfill('0') << Val << " ";
	}
	std::cout << std::dec << std::endl << std::endl;

	result = Dev->getRam(0, Val);
	if (result)
		std::cout << "getRam error: " << getError(result) << std::endl;
	for (int i = 0; i < memSize; i++) {
		result = Dev->addRam(i, ((Val & 0xfff) ? i : 0xfff - i));
		if (result)
			std::cout << "addCells error: " << getError(result) << std::endl;
	}
	result = Dev->writeMemory();
	if (result)
		std::cout << "writeMemory error: " << getError(result) << std::endl;

	result = Dev->readMemory(memStrat, memSize);
	if (result)
		std::cout << "readMemory error: " << getError(result) << std::endl;
	std::cout << "Memory " << memStrat << " to " << memStrat + memSize - 1;
	for (int i = memStrat; i < memStrat + memSize; i++) {
		if ((i - memStrat) % 16 == 0)
			std::cout << std::endl;
		result = Dev->getRam(i, Val);
		if (result)
			std::cout << "getRam error: " << getError(result) << std::endl;
		std::cout << "0x" << std::hex << std::setw(4) << std::setfill('0') << Val << " ";
	}
	std::cout << std::dec << std::endl << std::endl;

	result = Dev->close();
	if (result)
		std::cout << "close error: " << getError(result) << std::endl;
	
	result = DeviceManager::self()->closeLib();
	if (result)
		std::cout << "closeLib error: " << getError(result) << std::endl;

	return 0;
}