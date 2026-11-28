#include <cstring>
#include "DeviceManager.h"
#include "usb_bus.h"

DeviceManager* DeviceManager::pDM = nullptr;

DeviceManager* DeviceManager::self() {
	if (!pDM)
		pDM = new DeviceManager();
	return pDM;
};

DeviceManager::DeviceManager(){
	initLib();
}

DeviceManager::~DeviceManager(){
	closeLib();
}

ERR_CODE DeviceManager::initLib(){
	if (initLibFlag)
		return 0;
	S = usbBusInit(&pUsbBus);
	if (S)
		return S;

	initLibFlag = true;
	for (int i = 0; i < pUsbBus->devCount; i++) {
		UsbDeviceInfo UsbInfo;
		usbDeviceInfo(pUsbBus, i, &UsbInfo);
		if (UsbInfo.an){
			AN_DeviceInfo Info;
			std::memcpy(Info.SerialNumber, UsbInfo.SerialNumber, 32);
			Info.ID = UsbInfo.ID;
			Info.MemSize = 0x1000;
			Info.Number = DevArr.size();
			DevArr.push_back(new Device(i, Info, pUsbBus));
		}
	}
	return 0;
}

ERR_CODE DeviceManager::closeLib(){
	if (!initLibFlag)
		return 0;

	for (auto Dev : DevArr) {
		if (Dev)
			delete Dev;
	}
	DevArr.clear();

	S = usbBusCleanup(pUsbBus);
	if (S)
		return S;

	initLibFlag = false;
	delete pDM;
	pDM = nullptr;
	return 0;
}

ERR_CODE DeviceManager::getNumDevice(int &NumDev){
	NumDev = DevArr.size();
	return 0;
}

ERR_CODE DeviceManager::getDeviceInfo(int Number, AN_DeviceInfo &Info){
	if (!initLibFlag)
		return ERROR_SYSTEM_ERROR;
	if (Number < 0 || Number >= DevArr.size())
		return ERROR_INVALID_DEV_SLOT;
	Info = DevArr[Number]->Info;
	return 0;
}

ERR_CODE DeviceManager::getDevice(int Number, Device* &Dev){
	if (!initLibFlag)
		return ERROR_SYSTEM_ERROR;
	if (Number >= DevArr.size())
		return ERROR_INVALID_DEV_SLOT;
	Dev = DevArr[Number];
	return 0;
}
