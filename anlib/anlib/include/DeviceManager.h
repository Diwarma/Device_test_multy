#pragma once

#include "Device.h"

class DeviceManager {

public:
	static DeviceManager* self();
	ERR_CODE initLib();
	ERR_CODE closeLib();
	ERR_CODE getNumDevice(int &NumDev);
	ERR_CODE getDeviceInfo(int Number, AN_DeviceInfo &Info);
	ERR_CODE getDevice(int Number, Device* &Dev);

private:
	DeviceManager();
	~DeviceManager();

	static DeviceManager* pDM;
	bool initLibFlag = false;
	std::vector<Device*> DevArr;
	UsbBus *pUsbBus;
	int S;
};