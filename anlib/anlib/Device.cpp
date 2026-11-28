#if defined(_WIN32) || defined(_WIN64)
    #include <windows.h>
#else
    #include <unistd.h>
    #define Sleep(ms) usleep((ms) * 1000)
#endif

#include "Device.h"
#include "usb_bus.h"
#include "usb_proto.h"
#include "UsbMessage.h"
#include <iostream>

Device::Device(int _Slot, AN_DeviceInfo _Info, UsbBus *_usbBus) : Slot(_Slot), Info(_Info), pUsbBus(_usbBus){
	RegData.resize(RegDataSize);
	MemData.resize(MemDataSize);
}

Device::~Device(){
	close();
}

ERR_CODE Device::open(){
	if (IsOpenFlag)
		return 0;
	S = usbDeviceOpen(pUsbBus, Slot);
	if (!S)
		IsOpenFlag = true;
	return S;
}

ERR_CODE Device::close(){
	if (!IsOpenFlag)
		return 0;
	S = usbDeviceClose(pUsbBus, Slot);
	if (!S)
		IsOpenFlag = false;
	return S;
}

bool Device::isOpen(){
	return IsOpenFlag;
}

bool Device::isBusy(){
	if (IsOpenFlag)
		return false;
	S = open();
	if (S)
		return true;
	S = close();
	return false;
}

ERR_CODE Device::accessMemory(bool Write, ADDR Addr, size_t Size, WORD* Data){

	bool Err = S;
	UsbMessage Msg(Write, Addr, Size, Data);

	S = usbDeviceWrite(pUsbBus, Slot, Msg.getSendBuf(), Msg.SendSize);
	Sleep(5);
	if (S)
		return S;

	S = usbDeviceRead(pUsbBus, Slot, Msg.getRecvBuf(), Msg.RecvSize, &Msg.SendSize);
	Sleep(5);
	if (S){
		if (!Err)
			return accessMemory(Write, Addr, Size, Data);
		else
			return S;
	}

	Msg.getData(Data);
	return S;
}

ERR_CODE Device::readReg(){
	S = accessMemory(false, 0, RegDataSize, RegData.data());
	return S;
}

ERR_CODE Device::writeReg(){
	if (RegMap.empty())
		return 0;

	//Sleep(10);
	ADDR addr;
	std::vector<WORD> arr;
	auto it = RegMap.begin();
	addr = it->first;
	arr.push_back(it->second);
	it++;
	for ( ; it != RegMap.end(); it++){
		if (addr + arr.size() == it->first)
			arr.push_back(it->second);
		else{
			S = accessMemory(true, addr, arr.size(), arr.data());
			if (S)
				return S;
			//Sleep(10);
			S = accessMemory(false, addr, arr.size(), arr.data());
			if (S)
				return S;
			//Sleep(10);
			std::copy(arr.begin(), arr.end(), RegData.begin() + addr);

			addr = it->first;
			arr.clear();
			arr.push_back(it->second);
		}
	}

	S = accessMemory(true, addr, arr.size(), arr.data());
	if (S)
		return S;
	//Sleep(10);
	S = accessMemory(false, addr, arr.size(), arr.data());
	if (S)
		return S;
	//Sleep(10);
	std::copy(arr.begin(), arr.end(), RegData.begin() + addr);

	RegMap.clear();

	return S;
}

ERR_CODE Device::getReg(ADDR Addr, WORD &Value){
	S = checkRegAddr(Addr);
	if (S)
		return S;
	Value = RegData[Addr];
	return 0;
}

ERR_CODE Device::getReg(REG &Reg){
	S = checkRegAddr(Reg.Addr);
	if (S)
		return S;
	Reg.Value = RegData[Reg.Addr];
	return 0;
}

ERR_CODE Device::addReg(std::vector<REG>& Regs){
	for (auto reg : Regs) {
		S = checkRegAddr(reg.Addr);
		if (S)
			return S;
	}
	for (auto reg : Regs)
		addRegInArr(reg);
	return 0;
}

ERR_CODE Device::addReg(REG& Reg){
	S = checkRegAddr(Reg.Addr);
	if (S)
		return S;
	addRegInArr(Reg);
	return 0;
}

ERR_CODE Device::addReg(ADDR Addr, WORD Value){
	S = checkRegAddr(Addr);
	if (S)
		return S;
	REG reg;
	reg.Addr = Addr;
	reg.Value = Value;
	addRegInArr(reg);
	return 0;
}

void Device::addRegInArr(REG& Reg){
	RegMap.emplace(Reg.Addr, Reg.Value);
}

ERR_CODE Device::checkRegAddr(ADDR Addr){
	if (Addr >= RegDataSize)
		return ERROR_ADDRESS_OUT_OF_RAM;
	return 0;
}

ERR_CODE Device::addRam(ADDR Addr, WORD* pValueBlock, size_t Size){
	if (Addr + Size > MemDataSize)
		return ERROR_ADDRESS_OUT_OF_RAM;
	for (size_t i = Addr; i < Addr + Size; i++)
		MemMapWrite.emplace(i, *pValueBlock++);
	return 0;
}

ERR_CODE Device::addRam(ADDR Addr, std::vector<WORD>& ValueBlock){
	if (Addr + ValueBlock.size() > MemDataSize)
		return ERROR_ADDRESS_OUT_OF_RAM;
	for (size_t i = 0; i < ValueBlock.size(); i++)
		MemMapWrite.emplace(i + Addr, ValueBlock[i]);
		return 0;
}

ERR_CODE Device::addRam(ADDR Addr, WORD Value){
	if (Addr >= MemDataSize)
		return ERROR_ADDRESS_OUT_OF_RAM;
	MemMapWrite.emplace(Addr, Value);
	return 0;
}

ERR_CODE Device::writeMemory(){
	if (MemMapWrite.empty())
		return 0;

	//Sleep(10);

	ADDR addr;
	std::vector<WORD> arr;

	auto it = MemMapWrite.begin();
	addr = it->first;
	arr.push_back(it->second);
	it++;

	for ( ; it != MemMapWrite.end(); it++){
		if (addr + arr.size() == it->first && arr.size() < PROTOCOL_MAX_DATA_WORDS)
			arr.push_back(it->second);
		else{
			S = accessMemory(true, addr + 0x1000, arr.size(), arr.data());
			if (S)
				return S;
			//Sleep(10);
			/*S = accessMemory(false, addr + 0x1000, arr.size(), arr.data());
			if (S)
				return S;*/
			//Sleep(10);
			std::copy(arr.begin(), arr.end(), MemData.begin() + addr);

			addr = it->first;
			arr.clear();
			arr.push_back(it->second);
		}
	}

	S = accessMemory(true, addr + 0x1000, arr.size(), arr.data());
	if (S)
		return S;
	//Sleep(10);
	/*S = accessMemory(false, addr + 0x1000, arr.size(), arr.data());
	if (S)
		return S;*/
	//Sleep(10);
	std::copy(arr.begin(), arr.end(), MemData.begin() + addr);

	MemMapWrite.clear();

	return S;
}

ERR_CODE Device::callRam(ADDR Addr){
	if (Addr >= MemLimit)
		return ERROR_ADDRESS_OUT_OF_RAM;
	MemMapRead.emplace(Addr);
	return 0;
}

ERR_CODE Device::callRam(ADDR Addr, size_t Size){
	if (Addr + Size > MemLimit)
		return ERROR_ADDRESS_OUT_OF_RAM;
	std::vector<ADDR> arr;
	arr.reserve(Size);
	for (int i = Addr; i < Addr + Size; i++)
		arr.push_back(i);
	MemMapRead.insert(arr.begin(), arr.end());
	return 0;
}

ERR_CODE Device::readMemory(){
	if (MemMapRead.empty())
		return 0;

	//Sleep(10);

	ADDR addr;
	std::vector<WORD> arr;

	auto it = MemMapRead.begin();
	addr = *it;
	arr.push_back(0);
	it++;

	for (; it != MemMapRead.end(); it++){
		if (addr + arr.size() == *it && arr.size() < PROTOCOL_MAX_DATA_WORDS)
			arr.push_back(0);
		else{
			S = accessMemory(false, addr + 0x1000, arr.size(), arr.data());
			if (S)
				return S;
			//Sleep(10);
			std::copy(arr.begin(), arr.end(), MemData.begin() + addr);

			addr = *it;
			arr.clear();
			arr.push_back(0);
		}
	}

	S = accessMemory(false, addr + 0x1000, arr.size(), arr.data());
	if (S)
		return S;
	//Sleep(10);
	std::copy(arr.begin(), arr.end(), MemData.begin() + addr);

	MemMapRead.clear();

	return S;
}
ERR_CODE Device::readMemory(ADDR Addr, size_t Size){
	S = callRam(Addr, Size);
	if (S)
		return S;
	S = readMemory();
	if (S)
		return S;
	return 0;
}

ERR_CODE Device::getRam(ADDR Addr, WORD &Value){
	if (Addr >= MemLimit)
		return ERROR_ADDRESS_OUT_OF_RAM;
	Value = MemData[Addr];
	return 0;
}

ERR_CODE Device::getRam(ADDR Addr, size_t Size, std::vector<WORD>& ValueBlock){
	if (Addr + Size > MemLimit)
		return ERROR_ADDRESS_OUT_OF_RAM;
	ValueBlock.resize(Size);
	std::copy(MemData.begin() + Addr, MemData.begin() + Addr + Size, ValueBlock.begin());

	return 0;
}

ERR_CODE Device::getRam(ADDR Addr, size_t Size, WORD* ValueBlock){
	if (Addr + Size > MemLimit)
		return ERROR_ADDRESS_OUT_OF_RAM;
	for (int i = Addr; i < Addr + Size; i++) {
		*ValueBlock = MemData[i];
		ValueBlock++;
	}
	return 0;
}
