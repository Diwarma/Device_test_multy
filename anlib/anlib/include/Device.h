#pragma once

#include <vector>
#include <map>
#include <set>

#include "types.h"
#include "errors.h"

typedef struct __UsbBus UsbBus;

struct REG {
	ADDR Addr;
	WORD Value;
};

class Device {

public:
	friend class DeviceManager;

	ERR_CODE open();
	ERR_CODE close();
	bool isOpen();
	bool isBusy();

	ERR_CODE readReg();
	ERR_CODE getReg(ADDR Addr, WORD &Value);
	ERR_CODE getReg(REG &Reg);

	ERR_CODE addReg(std::vector<REG>& Regs);
	ERR_CODE addReg(REG& Reg);
	ERR_CODE addReg(ADDR Addr, WORD Value);
	ERR_CODE writeReg();

	ERR_CODE callRam(ADDR Addr);
	ERR_CODE callRam(ADDR Addr, size_t Size);
	ERR_CODE readMemory();

	ERR_CODE readMemory(ADDR Addr, size_t Size);
	ERR_CODE getRam(ADDR Addr, WORD &Value);
	ERR_CODE getRam(ADDR Addr, size_t Size, std::vector<WORD>& ValueBlock);
	ERR_CODE getRam(ADDR Addr, size_t Size, WORD* pValueBlock);

	ERR_CODE addRam(ADDR Addr, WORD* pValueBlock, size_t Size = 1);
	ERR_CODE addRam(ADDR Addr, std::vector<WORD>& ValueBlock);
	ERR_CODE addRam(ADDR Addr, WORD Value);
	ERR_CODE writeMemory();

	AN_DeviceInfo Info;

private:
	Device(int _Slot, AN_DeviceInfo _Info, UsbBus *_pUsbBus);
	~Device();

	ERR_CODE checkRegAddr(ADDR Addr);
	void addRegInArr(REG& Reg);
	ERR_CODE accessMemory(bool Write, ADDR Addr, size_t Size, WORD* Data);
	bool addBuffData(const std::pair<ADDR, WORD> &el);
	bool addBuffData(ADDR Addr);
	void refreshBuffData(ADDR Addr);
	ERR_CODE sendBuffData(bool Write);

	std::vector<WORD> RegData;
	int RegDataSize = 0x27;

	std::vector<WORD> MemData;
	int MemLimit = 0x1000;
	int MemDataSize = 0x1000;

	std::map<ADDR, WORD> RegMap;
	std::set<ADDR> MemMapRead;
	std::map<ADDR, WORD> MemMapWrite;

	int Slot;
	UsbBus *pUsbBus;
	bool IsOpenFlag = false;
	int S;
};