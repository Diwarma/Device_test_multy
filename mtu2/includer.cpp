#include "includer.h"
#include "ExCh.h"
#include "N2Phelper.h"

Glo* Glo::pGlo_ = NULL;

Glo::Glo() 
{
	Utilitarian::SetMessagesDefault(setMessages_);
	Utilitarian::SetMessagesDefault(MsgArrConfig);
	ValidateMess mess;
	mess.type = BC_RT;
	mess.com1.partsCW.wc = 32;
	Utilitarian::FillArraySameMessages(messForTransmitterTest, mess);

}

void 
Glo::setMessDefault()
{
	clear();
	Utilitarian::SetMessagesDefault(setMessages_);
}

DeviceMDCh* 
Glo::singleDevice(void)
{
	size_t cnt = 0;
	DeviceMDCh* retVal = nullptr;
	if(target_.isOpen()) {
		retVal = &target_; 
		cnt ++;
	}
	if(etalon_.isOpen()) {
		retVal = &etalon_;
		cnt ++;
	}
	if(etalon2_.isOpen()) {
		retVal = &etalon2_;
		cnt ++;
	}

	if(cnt == 1)
		return retVal;
	return nullptr;
}


bool 
Glo::assignDevice(AbstractDeviceParams* params, ROLE_OF_DEVICE role)
{
	DeviceMDCh* pDev = NULL;
	switch(role) {
		case ROLE_TD: pDev = Glo::getTarget(); break;
		case ROLE_ETALON: pDev = Glo::getEtalon(); break;
		case ROLE_ETALON_2: pDev = Glo::getEtalon2(); break;
	}

	if(pDev->isOpen()) {
		if(pDev->getSlot() == params->slot)
			return true;
	}		
	return pDev->open(params->slot);

}

void TwoDimensional::set(size_t sa, size_t numData, WORD value)
{
	sa &= 0x1F;
	numData &= 0x1F;
	data[sa][numData] = value;
}

void 
TwoDimensional::copy(TwoDimensional* pTd)
{
	if(this == pTd)
		return;
	for(size_t j=0; j<MAX_SA_COUNT; j++)
		for(size_t i=0; i<MAX_DATA_COUNT; i++)
			data[j][i] = pTd->data[j][i];
}

void 
TwoDimensional::setDefaults()
{
	Utilitarian::SetTwoDimensionalBuffs(this);
}


DeviceMDCh::DeviceMDCh():
	ex("DeviceMDCh"),
	hdev_(NULL),
	inspectors(0)
{
}

bool DeviceMDCh::open(int Number){
	if (isOpen())
		ClearContext();
	er = DeviceManager::self()->getDevice(Number, hdev_);
	if (er)
		return false;
	er = hdev_->open();
	if (er)
		return false;
	retrieveParamsFromDevice(tune_, Number);

	er = sc_WriteReg(0x24, tune_.devParams.usbPwrExtern ? 1 : 0);
	if (er)
		return false;
	tune_.devParams.usbPwrExtern = !!sc_ReadReg(0x24);
	return true;
}

/*
bool
DeviceMDCh::open(INI_TUNE devDescription)
{
	bool retVal = true;
	er;
	if(isOpen()) {
		if(devDescription == getParametersDevice()) {
			ClearContext();
		}
		else 
			return false;
	}
	else if(devDescription.findDevice) {
		// ищем устройство по параметрам
		INI_TUNE tune;
		bool find = false;
		//TYPE_DEVICE TYPE_DEV_NONE(TYPE_DEV_UNDEF, TDB_UNDEFINE);

		int NumDev;
		er = DeviceManager::self()->getNumDevice(NumDev);
		if (er)
			return false;

		for (int i = 0; i < NumDev; i++) {
			if(!retrieveParamsFromDevice(tune, i))
				continue;
			if( !tune.busy ) {
				if(devDescription.devParams.typeDevice != TYPE_DEV_NONE)
					if(devDescription.devParams.typeDevice != tune.devParams.typeDevice)
						continue;
				if(devDescription.devParams.slot != -1)
					if(devDescription.devParams.slot != tune.devParams.slot)
						continue;
				if(devDescription.devParams.role != ROLE_NONE)
					if(devDescription.devParams.role != tune.devParams.role)
						continue;
				if(devDescription.devParams.freq != tune.devParams.freq)
					continue;
				if(!devDescription.findIgnoreTypeDevice)
					if(devDescription.devParams.typeDevice != tune.devParams.typeDevice)
						continue;
                if(!devDescription.nameDevice.isEmpty())
					if(devDescription.nameDevice != tune.nameDevice)
						continue;
                if(!devDescription.sn.isEmpty())
					if(devDescription.sn != tune.sn)
						continue;
				if(devDescription.vendorID != 0)
					if(devDescription.vendorID != tune.vendorID)
						continue;
				if(devDescription.deviceID != 0)
					if(devDescription.deviceID != tune.deviceID)
						continue;
				if(devDescription.subsystemID != 0)
					if(devDescription.subsystemID != tune.subsystemID)
						continue;

				find = true;
			}	
		}
		if(!find)
			return false;
	}
	else { // формируем новый devDescription 
		retrieveParamsFromDevice(devDescription, devDescription.devParams.slot);		
	}
		
	if(devDescription.devParams.mem == MEM_EXTERNAL) 
		hdev_ = Open64(devDescription.devParams.slot);
	else 
		hdev_ = Open(devDescription.devParams.slot);
	if(!hdev_) 
		return false;

	tune_ = devDescription;
	CalcParameters();
		
	if(tune_.devParams.typeDevice.bus == TDB_USB) {

		WriteReg(hdev_, 0x24, tune_.devParams.usbPwrExtern ? 1 : 0);		
		WriteReg(hdev_, 0x24, tune_.devParams.usbPwrExtern ? 1 : 0);		
        //sleep(300);
		tune_.devParams.usbPwrExtern = !!ReadReg(hdev_, 0x24);
		if(tune_.devParams.cashOn) { 
			if(cash_ActivateDeviceCash(hdev_)) {
                QString str;
                str = QString("Устройство № %1 - кэш не активирован!").arg(tune_.devParams.slot);
//                QMessageBox::warning(this, QString("Ошибка"), str, QMessageBox::Ok);
				tune_.devParams.cashOn = false;
			}
			else {
				//cash_Tune(cash_UpdateModeSync);
				//cash_AutoUpdateOn(hdev_);
			}
		}
	}

	return retVal;
}


bool 
DeviceMDCh::open(AbstractDeviceParams* params)
{
	bool retVal = true;
	
	if(isOpen()) 
			ClearContext();
	er = DeviceManager::self()->getDevice(params->slot, hdev_);
	if (er)
		return false;
	er = hdev_->open();
	if (er)
		return false;	
	retrieveParamsFromDevice(tune_, params->slot);
}
*/
unsigned int 
DeviceMDCh::memorySize()
{
	unsigned int retVal = 0;
	CalcParameters();
	return tune_.devParams.MemSize;
}

void 
DeviceMDCh::CalcParameters()
{
	Utilitarian::GetDeviceInfoExParams(tune_.devParams.slot, tune_);
}

INI_TUNE 
DeviceMDCh::getParametersDevice() 
{
	CalcParameters();
	return tune_;
}


DeviceMDCh::~DeviceMDCh()
{
	ClearContext();
}

void 
DeviceMDCh::ClearContext()
{
	if (!hdev_)
		return;
	er = hdev_->close();
	if (er)
		throw "ClearContext: Ошибка close !!!";
	hdev_ = NULL;
	tune_.reset();
}

bool 
DeviceMDCh::close()
{
	if(isInspected()) {		
		ex.eject("Устройство используется в окне инспектора! Закройте окно и повторите попытку сброса!");
	}
	ClearContext();
	return true;
}
/*
bool 
DeviceMDCh::busy()
{
	bool retVal = false;

	return retVal;
}
*/
void DeviceMDCh::start()
{
	hdev_->addReg(AN_COMMAND, 2);
	hdev_->writeReg();
}

void DeviceMDCh::reset()
{
	hdev_->addReg(AN_COMMAND, 1);
	hdev_->writeReg();
}

void DeviceMDCh::softReset()
{
	hdev_->addReg(AN_COMMAND, 0x40);
	hdev_->writeReg();
}

bool 
DeviceMDCh::retrieveParamsFromDevice(INI_TUNE& params, size_t slot)
{
	return Utilitarian::GetDeviceInfoExParams(slot, params);
}


void DeviceMDCh::addToInspect()
{
	inspectors ++;
}

void DeviceMDCh::releaseInspect()
{
	if(inspectors > 0)
		inspectors --;
}

bool DeviceMDCh::isInspected()
{
	return (inspectors != 0);
}


size_t VALID_MESSAGE::sizeInWordsCommandsSegment(void)
{
 	size_t retVal(0);
		switch(type) {
			case BC_RT :
			case BC_RT_BROAD :
				retVal = 1 + data_count(); break;	
			case RT_BC : retVal =  1; break;	
			case RT_RT: 
			case RT_RT_BROAD : 
				retVal = 2; break;	
			case MC	:	retVal = 1;	break;	
			case MC_DATA_TX	: retVal = 1; break;	
			case MC_DATA_RX	: retVal = 2; break;	
			case MC_BROAD	: retVal = 1; break;	
			case MC_DATA_BROAD : retVal = 2; break;	
		}
	return retVal;
}

size_t 
VALID_MESSAGE:: data_count(void)
{
 	size_t retVal(0);

	switch(type) {
		case BC_RT :
		case BC_RT_BROAD :
		case RT_BC : 
		case RT_RT: 
		case RT_RT_BROAD : 
			retVal = (com1.partsCW.wc == 0) ? MAX_DATA_COUNT : (com1.partsCW.wc & 0x1F); 
			break;	
		case MC	:	
		case MC_BROAD :
			retVal = 0;	
			break;	
		case MC_DATA_RX	: 
		case MC_DATA_TX :
		case MC_DATA_BROAD : 
			retVal = 1;
			break;	
	}

	return retVal;
}

size_t 
VALID_MESSAGE::sizeInWordsResponseSegment(void)
{
 	size_t retVal(0);
		switch(type) {
			case BC_RT : retVal = 1; break;	
			case RT_BC : retVal = 1 + data_count(); break;	
			case BC_RT_BROAD : retVal = 0; break;	
			case RT_RT: retVal = 2 + data_count(); break;	
			case RT_RT_BROAD : retVal = 1 + data_count(); break;	
			case MC	:	retVal = 1;	break;	
			case MC_DATA_TX	: retVal = 2; break;	
			case MC_DATA_RX	: retVal = 1; break;	
			case MC_BROAD	: retVal = 0;break;	
			case MC_DATA_BROAD : retVal = 0;break;	
		}
	return retVal;
}

size_t 
VALID_MESSAGE::sizeInWordsWhole(void)
{
	return sizeInWordsCommandsSegment() + sizeInWordsResponseSegment();
}


size_t 
VALID_MESSAGE::getRtCircleBufferSize(void)
{
	size_t retVal(0);

	retVal += data_count();

	switch(type) {
		case RT_RT: 
			retVal += 1; 
			break;	
		case RT_RT_BROAD : 
			retVal = 0; 
			break;	
		}

	return retVal;
}

size_t
VALID_MESSAGE::getNumBlocksInRtStack(void)
{
	return ((type == RT_RT_BROAD) ? 2 : 1);
}

void 
VALID_MESSAGE::fillDataBlock(WORD value)
{
	for(size_t i=0; i<MAX_DATA_COUNT; i++)
		data[i] = value;
}

void 
VALID_MESSAGE::defBcRt()
{
	type = BC_RT;
	com1.partsCW.address = 1;
	com1.partsCW.t_r = 0;
	com1.partsCW.sa = 1;
	com1.partsCW.wc = 0;

	for(size_t i=0; i<data_count(); i++)
		data[i] = i;
}

bool 
MessagesArray::add(ValidateMess* mess)
{
	if( getRtCircleBufferSize() + mess->getRtCircleBufferSize() >= RT_CIRCULAR_BUFFER_SIZE ||
		getRtStackSize() + mess->getNumBlocksInRtStack() >= MAX_NUM_MESSAGE_IN_FRAME )
			
			return false;

	arr.push_back(*mess); 
	change = true;
	return true;
}

bool 
MessagesArray::insert(ValidateMess* mess, size_t position)
{
	if( position >= arr.size() ||
		getRtCircleBufferSize()  + mess->getRtCircleBufferSize() >= RT_CIRCULAR_BUFFER_SIZE ||
		getRtStackSize()  + mess->getNumBlocksInRtStack() >= MAX_NUM_MESSAGE_IN_FRAME )
		
			return false;

	std::vector<ValidateMess>::iterator it = arr.begin();
	it += position;
	arr.insert(it, *mess);
	change = true;
	return true;
}

bool 
INI_TUNE::operator == (const INI_TUNE& r)
{
	if(&r == this)
		return true;
	/*
	if(devParams.typeDevice != r.devParams.typeDevice)
		return false;
	*/
	if(vendorID != r.vendorID)
		return false;
	if(deviceID != r.deviceID)
		return false;
	if(sn != r.sn)
		return false;

	return true;
}

ERR_CODE DeviceMDCh::sc_callRam(ADDR Addr){
	if (!isOpen())
		throw "sc_ReadRam: Устройство не открыто !!!";
	er = hdev_->callRam(Addr);
	return er;
}

ERR_CODE DeviceMDCh::sc_callRamBlock(ADDR Addr, unsigned int Size){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->callRam(Addr, Size);
	return er;
}

ERR_CODE DeviceMDCh::sc_readCallRam(){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->readMemory();
	return er;
}

WORD DeviceMDCh::sc_getRam(ADDR Addr){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	WORD result;
	er = hdev_->getRam(Addr, result);
	if (er)
		throw "sc_getRam: Ошибка getRam !!!";
	return result;
}

ERR_CODE DeviceMDCh::sc_getRamBlock(unsigned int begin, unsigned int size, WORD* buffer){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->getRam(begin, size, buffer);
	return er;
}

ERR_CODE DeviceMDCh::sc_AddRam(ADDR Addr, WORD value){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->addRam(Addr, value);
	return er;
}

ERR_CODE DeviceMDCh::sc_AddRamBlock(ADDR Addr, WORD* buffer, unsigned int Size){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->addRam(Addr, buffer, Size);
	return er;
}

ERR_CODE DeviceMDCh::sc_WriteAddRam(){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->writeMemory();
	return er;
}

ERR_CODE DeviceMDCh::sc_ReadRamBlock(unsigned int begin, unsigned int size, WORD& buffer){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->readMemory(begin, size);
	if (er)
		return er;
	er = hdev_->getRam(begin, size, &buffer);
	return er;
}

ERR_CODE DeviceMDCh::sc_WriteRamBlock(unsigned int begin, unsigned int size, WORD& buffer){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->addRam(begin, &buffer, size);
	if (er)
		return er;
	er = hdev_->writeMemory();
	return er;
}

ERR_CODE DeviceMDCh::sc_ReadRamBlock(unsigned int begin, unsigned int size, WORD* buffer){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->readMemory(begin, size);
	if (er)
		return er;
	if (buffer)
		er = hdev_->getRam(begin, size, buffer);
	return er;
}

ERR_CODE DeviceMDCh::sc_WriteRamBlock(unsigned int begin, unsigned int size, WORD* buffer){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->addRam(begin, buffer, size);
	if (er)
		return er;
	er = hdev_->writeMemory();
	return er;
}

WORD DeviceMDCh::sc_ReadRam(unsigned int cell)
{
	if(!isOpen())
        throw "sc_ReadRam: Устройство не открыто !!!";
	er = hdev_->readMemory(cell, 1);
	if (er)
		throw "sc_ReadRam: Ошибка readMemory !!!";
	WORD result;
	er = hdev_->getRam(cell, result);
	if (er)
		throw "sc_ReadRam: Ошибка getRam !!!";
	return result;
}

ERR_CODE DeviceMDCh::sc_WriteRam(unsigned int cell, WORD value){
	if (!isOpen())
		throw "sc_getRam: Устройство не открыто !!!";
	er = hdev_->addRam(cell, value);
	if (er)
		return er;
	er = hdev_->writeMemory();
	return er;
}

ERR_CODE DeviceMDCh::sc_ReadAllRegs(){
	if (!isOpen())
		throw "sc_ReadRam: Устройство не открыто !!!";
	er = hdev_->readReg();
	return er;
}

ERR_CODE DeviceMDCh::sc_WriteAllRegs(){
	if (!isOpen())
		throw "sc_ReadRam: Устройство не открыто !!!";
	er = hdev_->writeReg();
	return er;
}

WORD DeviceMDCh::sc_GetReg(ADDR number){
	if (!isOpen())
		throw "sc_ReadRam: Устройство не открыто !!!";
	WORD result;
	er = hdev_->getReg(number, result);
	if (er)
		throw "sc_ReadRam: Ошибка getReg !!!";
	return result;
}

ERR_CODE DeviceMDCh::sc_AddReg(ADDR number, WORD value){
	if (!isOpen())
		throw "sc_ReadRam: Устройство не открыто !!!";
	er = hdev_->addReg(number, value);
	return er;
}

WORD DeviceMDCh::sc_ReadReg(WORD number){
	if (!isOpen())
		throw "sc_ReadRam: Устройство не открыто !!!";
	er = hdev_->readReg();
	if (er)
		throw "sc_ReadRam: Ошибка readReg !!!";
	WORD result;
	er = hdev_->getReg(number, result);
	if (er)
		throw "sc_ReadRam: Ошибка getReg !!!";
	return result;
}

ERR_CODE DeviceMDCh::sc_WriteReg(WORD number, WORD value){
	if (!isOpen())
		throw "sc_ReadRam: Устройство не открыто !!!";
	er = hdev_->addReg(number, value);
	if (er)
		return er;
	er = hdev_->writeReg();
	return er;
}

/*
bool
TYPE_DEVICE::admissibility()
{
	
	return true;
}

bool 
TYPE_DEVICE::operator ==(const TYPE_DEVICE& type)
{
	return (logic == type.logic && bus == type.bus);
}

bool 
TYPE_DEVICE::operator !=(const TYPE_DEVICE& type)
{
	return !(*this == type);
}

bool 
TYPE_DEVICE::change(TYPE_DEVICE type)
{
	logic = type.logic;
	bus = type.bus;
	return true;
}
*/
/*
QString
Utilitarian::GetDescriptionOfTypeDevice(TYPE_DEVICE type)
{
    QString str;
	if(!type.admissibility())
		return ("Error type device");

    str = QString("%1 (%2)")
            .arg(GetDescriptionOfTypeDeviceLogic(type))
            .arg(GetDescriptionOfTypeDeviceBus(type));

	return str;
}
*/

QString 
Utilitarian::GetDescriptionOfDevice(DeviceMDCh* dev)
{
	QString role = GetDescriptionRole(dev->getRole());
	//QString typeAndBus = GetDescriptionOfTypeDevice(dev->getType());
	QString name = dev->deviceName();
	int slot = dev->getSlot();
	INI_TUNE tune = dev->getParametersDevice();
	QString sn = QString("(s/n=%1) ").arg(tune.sn);
	QString freq = GetDescriptionFrequence(dev->getClock());
	/*
	QString tot = QString("[%1] %2: %3, %4, ID=%5/%6/%7, %8f=%9")
		.arg(slot).arg(role).arg(name).arg(typeAndBus)
		.arg(tune.deviceID, 4, 16, QLatin1Char('0'))
		.arg(tune.vendorID, 4, 16, QLatin1Char('0'))
		.arg(tune.subsystemID, 4, 16, QLatin1Char('0'))
		.arg(sn).arg(freq);
	*/
	QString tot = QString("[%1] %2: %3, ID=%4/%5, %6f=%7")
		.arg(slot).arg(role).arg(name)
		.arg(tune.deviceID, 4, 16, QLatin1Char('0'))
		.arg(tune.vendorID, 4, 16, QLatin1Char('0'))
		.arg(sn).arg(freq);

	return tot;
}


QString 
Utilitarian::GetShortDescriptionOfDevice(DeviceMDCh* dev)
{
	QString role = GetDescriptionRole(dev->getRole());
	//QString typeAndBus = GetDescriptionOfTypeDevice(dev->getType());
	QString name = dev->deviceName();	
	
	INI_TUNE tune = dev->getParametersDevice();
	//QString id = QString("(%1/%2/%3)").arg(tune.deviceID, 4, 16, QLatin1Char('0')).arg(tune.vendorID, 4, 16, QLatin1Char('0')).arg(tune.subsystemID, 4, 16, QLatin1Char('0'));
	QString id = QString("(%1/%2)").arg(tune.deviceID, 4, 16, QLatin1Char('0')).arg(tune.vendorID, 4, 16, QLatin1Char('0'));
	QString sn = QString("(s/n=%1) ").arg(tune.sn);
	//QString tot = QString("%1: %2 -%3, %4").arg(role).arg(name).arg(typeAndBus).arg(sn);
	QString tot = QString("%1: %2, %4").arg(role).arg(name).arg(sn);

	return tot;
}
/*
QString
Utilitarian::GetDescriptionOfTypeDeviceLogic(TYPE_DEVICE type)
{
    QString str;
	switch(type.logic) {
		case TYPE_DEV_BU61580:		str = "BU-61580"; break;
		case TYPE_DEV_TFL:			str = "Станд."; break;
		case TYPE_DEV_TESTER:		str = "Тестер"; break;
		case TYPE_DEV_MIXER:		str = "Универ."; break;
		case TYPE_DEV_MULTIPORT	:	str = "МультиОУ"; break;	
		default: str = "???";
	}
	return str;
}

QString
Utilitarian::GetDescriptionOfTypeDeviceBus(TYPE_DEVICE type)
{
    QString str;
	switch(type.bus) {
		case TDB_PCI: str = "PCI"; break;
		case TDB_USB: str = "USB"; break;
		case TDB_VXI: str = "VXI"; break;
		case TDB_ETHERNET: str = "ETH"; break;
		default: str = "???";
	}
	return str;
}

QString
Utilitarian::LogicToStr(TYPE_DEVICE type)
{
    QString str = "???";
	switch(type.logic) {
		case TYPE_DEV_BU61580:		str = "BU"; break;
		case TYPE_DEV_TFL:			str = "STAND"; break;
		case TYPE_DEV_TESTER:		str = "TST"; break;
		case TYPE_DEV_MIXER:		str = "UNIVERSAL"; break;
		case TYPE_DEV_MULTIPORT	:	str = "MultyRT"; break;	
		case TYPE_DEV_VIRTUAL_RT	:	str = "VirtualRT"; break;	
	}
	return str;
}

TYPE_DEVICE 
Utilitarian::TypeDevsFromStr(QString logic, QString bus)
{
	TYPE_DEVICE td;
	PHelper hlp;
	hlp.AddFirst("BU", TYPE_DEV_BU61580);
	hlp.Add("STAND", TYPE_DEV_TFL);
	hlp.Add("TST", TYPE_DEV_TESTER);
	hlp.Add("UNIVERSAL", TYPE_DEV_MIXER);	
	hlp.Add("MultyRT", TYPE_DEV_MULTIPORT);	
	hlp.Add("VirtualRT", TYPE_DEV_VIRTUAL_RT);	
	if(hlp.WhatIs(logic.toStdString().c_str()) == AHE_TOKEN)
		td.logic = (TYPE_DEVICE_LOGIC)hlp.GetValue();
	hlp.AddFirst("PCI", TDB_PCI);
	hlp.Add("USB", TDB_USB);
	hlp.Add("VXI", TDB_VXI);
	hlp.Add("ETH", TDB_ETHERNET);
	if(hlp.WhatIs(bus.toStdString().c_str()) == AHE_TOKEN)
		td.bus = (TYPE_DEVICE_BUS)hlp.GetValue();

	return td;
}


QString
Utilitarian::BusToStr(TYPE_DEVICE type)
{
	return GetDescriptionOfTypeDeviceBus(type);
}
*/

QString 
Utilitarian::RoleToStr(ROLE_OF_DEVICE role)
{
    QString str = "???";
	switch(role) {
		case ROLE_TD:		str = "TRG"; break;
		case ROLE_ETALON:	str = "ETL"; break;
		case ROLE_ETALON_2:	str = "ETL2"; break;
	}
	return str;
}


ROLE_OF_DEVICE
Utilitarian:: RoleFromStr(QString role)
{
    ROLE_OF_DEVICE retVal = ROLE_NONE;
	PHelper hlp;
	hlp.AddFirst("TRG", ROLE_TD);
	hlp.Add("ETL", ROLE_ETALON);
	hlp.Add("ETL2", ROLE_ETALON_2);
	if(hlp.WhatIs(role.toStdString().c_str()) == AHE_TOKEN)
		retVal = (ROLE_OF_DEVICE)hlp.GetValue();
	return retVal;
}


QString 
Utilitarian::ModesToStr(size_t modes)
{
	QString str;
	for(size_t i=1; i<0x10; i=i<<1) {
		if((modes & i) != 0) {
		
			switch((MODES_DEVICE)i) {
				case MD_BC : str += "BC |"; break;
				case MD_RT : str += "RT |"; break;
				case MD_MM : str += "MM |"; break;
				case MD_WM : str += "WM |"; break;
			}
		} 
	}
	return str;
}

size_t 
Utilitarian::ModesFromStr(QString modes)
{
	size_t retVal = 0;
	
	PHelper hlp;
	hlp.SetDelimiter(" |");
	hlp.AddFirst("BC", MD_BC);
	hlp.Add("RT", MD_RT);
	hlp.Add("MM", MD_MM);
	hlp.Add("WM", MD_WM);
	AHE ahe = hlp.WhatIs(modes.toStdString().c_str());
	if(ahe == AHE_TOKEN || ahe == AHE_TOKEN_FLAGS)
		retVal = hlp.GetFlagSet();
	
	return retVal;
}

QString 
Utilitarian::ClockToStr(CLOCK_OF_DEVICE freq)
{
	QString retVal;

	switch(freq) {
		
		case CLOCK_16MHz: retVal = s16MHz; break;
		case CLOCK_12MHz: retVal = s12MHz; break;
		case CLOCK_24MHz: retVal = s24MHz; break;
		case CLOCK_48MHz: retVal = s48MHz; break;
	}

	return retVal;
}

CLOCK_OF_DEVICE 
Utilitarian::ClockFromStr(QString freq)
{
	CLOCK_OF_DEVICE retVal = CLOCK_16MHz;
	
	PHelper hlp;
	hlp.AddFirst(s16MHz.toStdString(), CLOCK_16MHz);
	hlp.Add(s12MHz.toStdString(), CLOCK_12MHz);
	hlp.Add(s24MHz.toStdString(), CLOCK_24MHz);
	hlp.Add(s48MHz.toStdString(), CLOCK_48MHz);
	AHE ahe = hlp.WhatIs(freq.toStdString().c_str());
	if(ahe == AHE_TOKEN)
		retVal = (CLOCK_OF_DEVICE)hlp.GetValue();
	
	return retVal;
}

QString 
Utilitarian::ChannelToStr(ECHANNEL chs)
{
	QString retVal = "A|B";

	switch(chs) {
		
		case ECHANNEL_A: retVal = "A"; break;
		case ECHANNEL_B: retVal = "B"; break;
	}

	return retVal;
}

ECHANNEL 
Utilitarian::ChannelFromStr(QString chs)
{
	ECHANNEL retVal = ECHANNEL_AB;
	
	PHelper hlp;
	hlp.AddFirst("A", ECHANNEL_A);
	hlp.Add("B", ECHANNEL_B);
	hlp.Add("A|B", ECHANNEL_AB);
	AHE ahe = hlp.WhatIs(chs.toStdString().c_str());
	if(ahe == AHE_TOKEN)
		retVal = (ECHANNEL)hlp.GetValue();
	
	return retVal;
}

QString 
Utilitarian::RounderToStr(ROUNDER rnd)
{
	QString retVal = "ONCE";

	switch(rnd) {
		
		case REPEAT: retVal = "REPEAT"; break;
		case INFINITE: retVal = "INFINITE"; break;
		case ONCE: retVal = "ONCE"; break;
	}

	return retVal;
}

ROUNDER 
Utilitarian::RounderFromStr(QString rnd)
{
	ROUNDER retVal = ONCE;
	PHelper hlp;
    hlp.AddFirst("REPEAT", REPEAT);
	hlp.Add("INFINITE", INFINITE);
	hlp.Add("ONCE", ONCE);
	AHE ahe = hlp.WhatIs(rnd.toStdString().c_str());
	if(ahe == AHE_TOKEN)
		retVal = (ROUNDER)hlp.GetValue();
	
	return retVal;
}


QString 
Utilitarian::CurChannelToStr(CURRCHANNEL ch)
{
	QString retVal = "A";
	if(ch == CUR_CH_B)
		return QString("B");
	return retVal;
}


CURRCHANNEL 
Utilitarian::CurChannelFromStr(QString ch)
{
	if(ch == "B")
		return CUR_CH_B;
	return CUR_CH_A;
}

QString 
Utilitarian::TypeMessToStr(TypeOfMess type, short column)
 {
	if(column >= 3)
		column = 0;
	QString str = DecodeTypeMess[type][column];
	return str;
 }
 
TypeOfMess
Utilitarian::TypeMessFromString(QString str, short column)
 {
	if(column >= 3)
		column = 0;
 	PHelper hlp;
	hlp.AddFirst("UNDEF", TypeOfMess::UNDEF);
	for(size_t i=0; i<11; i++)
		hlp.Add(DecodeTypeMess[i][column].toStdString(), i);
	AHE ahe = hlp.WhatIs(str.toStdString());
	if(ahe == AHE_TOKEN)
		return (TypeOfMess)hlp.GetValue();
	return TypeOfMess::UNDEF;
 }

QString
Utilitarian::GetDescriptionRole(ROLE_OF_DEVICE role)
{
    QString str;
	switch(role) {
		case ROLE_TD: str = "ЦУ"; break;
		case ROLE_ETALON: str = "ЭУ"; break;
		case ROLE_ETALON_2: str = "ЭУ-2"; break;
		default: str = "";
	}
	return str;
}

QString
Utilitarian::GetDescriptionFrequence(CLOCK_OF_DEVICE freq)
{
    QString str;
	switch(freq) {
		case CLOCK_12MHz : str = "12 МГц"; break;
		case CLOCK_16MHz : str = "16 МГц"; break;
		case CLOCK_24MHz : str = "24 МГц"; break;
		case CLOCK_48MHz : str = "48 МГц"; break;
		default: str = "?? МГц";
	}	
	return str;
}

bool 
Utilitarian::GetDeviceInfoExParams(size_t slot, INI_TUNE& tune)
{
	AN_DeviceInfo Info;
	ERR_CODE er = DeviceManager::self()->getDeviceInfo(slot, Info);
	if (er)
		return false;
	
	tune.devParams.slot = slot;
	tune.devParams.MemSize = Info.MemSize;
	//tune.busy = !! Ie.Busy;
	//tune.devParams.modes = Ie.ModesMask;
	//tune.nameDevice = Ie.BoardTypeName;
	tune.vendorID = Info.ID >> 16;
	tune.deviceID = Info.ID & 0xffff;
	tune.sn = QString::fromUtf8(Info.SerialNumber);

	return true;
}

void Utilitarian::SetMessagesDefault(MessagesArray& messArr) {

	ValidateMess curMess;
	messArr.clear();

	curMess.type = BC_RT;
	curMess.com1.partsCW.wc = 1;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 15;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 0;
	messArr.add(&curMess);
	//
	curMess.type = RT_BC;
	curMess.com1.partsCW.wc = 1;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 15;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 0;
	messArr.add(&curMess);
	//
	curMess.type = RT_RT;
	curMess.com1.partsCW.wc = 1;
	curMess.com2.partsCW.wc = 1;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 15;
	curMess.com2.partsCW.wc = 15;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 0;
	curMess.com2.partsCW.wc = 0;
	messArr.add(&curMess);
	//
	curMess.type = MC;
	curMess.com1.partsCW.sa = 0;
	curMess.com1.partsCW.wc = 0;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 1;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 2;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 3;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 4;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 5;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 6;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 7;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 8;
	messArr.add(&curMess);
	//
	curMess.type = MC_DATA_TX;
	curMess.com1.partsCW.wc = 16;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 18;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 19;
	messArr.add(&curMess);
	//
	curMess.type = MC_DATA_RX;
	curMess.com1.partsCW.wc = 17;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 20;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 21;
	messArr.add(&curMess);
	//
	curMess.type = BC_RT_BROAD;
	curMess.com1.partsCW.wc = 1;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 15;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 0;
	messArr.add(&curMess);
	//
	curMess.type = RT_RT_BROAD;
	curMess.com1.partsCW.wc = 1;
	curMess.com2.partsCW.wc = 1;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 15;
	curMess.com2.partsCW.wc = 15;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 0;
	curMess.com2.partsCW.wc = 0;
	messArr.add(&curMess);
	//
	curMess.type = MC_BROAD;
	curMess.com1.partsCW.wc = 1;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 3;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 4;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 5;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 6;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 7;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 8;
	messArr.add(&curMess);
	//
	curMess.type = MC_DATA_BROAD;
	curMess.com1.partsCW.wc = 17;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 20;
	messArr.add(&curMess);
	curMess.com1.partsCW.wc = 21;
	messArr.add(&curMess);
	//
	curMess.type = BC_RT;
	curMess.com1.partsCW.wc = 0;
	size_t adding = (MAX_NUM_MESSAGE_IN_FRAME - messArr.size());
	for(size_t i=0; i<adding; i++)
		messArr.add(&curMess);	
}

short 
Utilitarian::FillArraySameMessages(MessagesArray& messArr, ValidateMess& mess)
{
	messArr.clear();
	size_t i;
	for(i=0; i<MAX_NUM_MESSAGE_IN_FRAME; i++) {
		if( messArr.getRtCircleBufferSize() + mess.getRtCircleBufferSize() >= RT_CIRCULAR_BUFFER_SIZE ||
			messArr.getRtStackSize() + mess.getNumBlocksInRtStack() >= MAX_NUM_MESSAGE_IN_FRAME )
			
				return i;

		messArr.add(&mess); 
	}

	return i;
}

void 
Utilitarian::SetTwoDimensionalBuffs(TwoDimensional* buff)
{
	for(size_t j=0; j<MAX_SA_COUNT; j++)
		for(size_t i=0; i<MAX_DATA_COUNT; i++)
			buff->data[j][i] =  0xed00 | (i + j); // 0xed - от Etalon's Device	
}

QString
Utilitarian::GetIsrDescription(WORD wrd) {
		
	RegISR reg;
	reg.word = wrd;
    QString out;
    out = QString("Регистр ISR - 0x%1 расшифровка :\n").arg(wrd, 4, 16);
	if(reg.bits.mi)
		out += " - общий флаг запроса прерывания УВ\n";
	if(reg.bits.rp_er)
		out += " - ошибка чётности при доступе к ОЗУ\n";
	if(reg.bits.bt_tt)
		out += " - затягивание работы передатчика\n";
	if(reg.bits.bt_csr)
		out += " - прокручивание стека команд КШ/ОУ\n";
	if(reg.bits.mt_csr)
		out += " - прокручивание стека команд монитора сообщений\n";
	if(reg.bits.mt_dsr)
		out += " - прокручивание буфера данных монитора сообщений\n";
	if(reg.bits.hf)
		out += " - истечение времени ожидания подтверждения (квитирования)\n";
	if(reg.bits.bc_r)
		out += " - ВПС в режиме КШ\n";
	if(reg.bits.rt_ape)
		out += " - ошибка контроля по чётности адреса ОУ\n";
	if(reg.bits.tt_rol)
		out += " - переполнение счётчика метки времени\n";
	if(reg.bits.rt_cbr)
		out += " - прокручивание кольцевого буфера данных ОУ\n";
	if(reg.bits.scw_e)
		out += " - завершение обработки избранного сообщения для режимов КШ/ОУ\n";
	if(reg.bits.bc_eof)
		out += " - завершение обработки кадра сообщений\n";
	if(reg.bits.fe)
		out += " - ошибка формата сообщения\n";
	if(reg.bits.ss_mc_pt)
		out += " - особое состояние ОУ\n";
	if(reg.bits.eom)
		out += " - завершение обработки сообщения\n";

	return out;
}

QString
Utilitarian::GetDescriptionOfMessage(ValidateMess* pMess, bool rusOK)
{
	if(!pMess)
        return QString();
    QString tp, brk;
	tp = GetDescriptionOfMessageType(pMess->type, rusOK);
	switch(pMess->type) {
		case BC_RT :
		case RT_BC :
		case RT_RT :
		case BC_RT_BROAD : 
		case RT_RT_BROAD : 
            brk = QString("(%1 %2)").arg(pMess->data_count()).arg(rusOK?"СД":"DATA");
			break;
		case MC	:
		case MC_DATA_TX	 :
		case MC_DATA_RX : 
		case MC_BROAD : 
		case MC_DATA_BROAD : 
            brk = QString("(%1)").arg(MCtoStr(pMess->com1.partsCW.wc, rusOK));
			break;			
	}
	return (tp + " " + brk);
}

// затягивание срабатывания лампочек активности
bool 
Protraction::change(bool val)
{	
	if(val == stableValue)
		return val;
	
	if(val == currValue) {
		if(count == 0) {
			stableValue = val;
			currValue = val;
			count = maxCount;
		}
		else
			count --;
	}
	else {
		currValue = val;
		count = maxCount;
	}

	return stableValue;
}


_TMessP::_TMessP() 
{
	tmp[0].itype  = BC_RT;
	tmp[0].sa_size = 30;  tmp[0].wc_size = 32; tmp[0].adr_size = 31;
	for(int i=0; i<32; i++) {
		tmp[0].sa[i] = i + 1;
		tmp[0].wc[i] = i + 1;
		tmp[0].adr[i] = i;
	}
	
	//tmp[1].name = "RTtoBC"; 
	tmp[1].itype = RT_BC;
	tmp[1].sa_size = 30;  tmp[1].wc_size = 32; tmp[1].adr_size = 31;
	for(int i=0; i<32; i++) {
		tmp[1].sa[i] = i + 1;
		tmp[1].wc[i] = i + 1;
		tmp[1].adr[i] = i;
	}
	
	//tmp[2].name = "RTtoRT"; 
	tmp[2].itype = RT_RT;
	tmp[2].sa_size = 30;  tmp[2].wc_size = 32; tmp[2].adr_size = 31;
	for(int i=0; i<32; i++) {
		tmp[2].sa[i] = i + 1;
		tmp[2].wc[i] = i + 1;
		tmp[2].adr[i] = i;
	}
	
	//tmp[3].name = "BCtoRT_BROADCAST"; 
	tmp[3].itype = BC_RT_BROAD;
	tmp[3].sa_size = 30;  tmp[3].wc_size = 32; tmp[3].adr_size = 1;
	for(int i=0; i<32; i++) {
		tmp[3].sa[i] = i + 1;
		tmp[3].wc[i] = i + 1;
	}	
	tmp[3].adr[0] = 31;
	
	
	//tmp[4].name = "RTtoRT_BROADCAST"; 
	tmp[4].itype = RT_RT_BROAD;
	tmp[4].sa_size = 30;  tmp[4].wc_size = 32; tmp[4].adr_size = 1;
	for(int i=0; i<32; i++) {
		tmp[4].sa[i] = i + 1;
		tmp[4].wc[i] = i + 1;
	}	
	tmp[4].adr[0] = 31;
	
	//tmp[5].name = "MODECODE"; 
	tmp[5].itype = MC;
	tmp[5].sa_size = 2;  tmp[5].wc_size = 9; tmp[5].adr_size = 31;
	for(int i=0; i<32; i++) {
		tmp[5].wc[i] = i;
		tmp[5].adr[i] = i;
	}	
	tmp[5].sa[0] = 0; tmp[5].sa[1] = 31;
	
	
	//tmp[6].name = "MODECODE_DATA_TX";  
	tmp[6].itype = MC_DATA_TX;
	tmp[6].sa_size = 2;  tmp[6].wc_size = 3; tmp[6].adr_size = 31;
	tmp[6].wc[0] = 16; tmp[6].wc[1] = 18; tmp[6].wc[2] = 19; 
	for(int i=0; i<32; i++)
		tmp[6].adr[i] = i;
	tmp[6].sa[0] = 0; tmp[6].sa[1] = 31;
	
	//tmp[7].name = "MODECODE_DATA_RX"; 
	tmp[7].itype = MC_DATA_RX;
	tmp[7].sa_size = 2;  tmp[7].wc_size = 3; tmp[7].adr_size = 31;
	tmp[7].wc[0] = 17; tmp[7].wc[1] = 20; tmp[7].wc[2] = 21; 
	for(int i=0; i<32; i++)
		tmp[7].adr[i] = i;
	tmp[7].sa[0] = 0; tmp[7].sa[1] = 31;
	
	//tmp[8].name = "MODECODE_BROADCAST"; 
	tmp[8].itype = MC_BROAD;
	tmp[8].sa_size = 2;  tmp[8].wc_size = 7; tmp[8].adr_size = 1;
	for(int i=0, y=0; i<32; i++) {
		if(i!=0 && i!=2) {
			tmp[8].wc[y] = i;
			y++;
		}
	}	
	tmp[8].adr[0] = 31;
	tmp[8].sa[0] = 0; tmp[8].sa[1] = 31;
	
	//tmp[9].name = "MODECODE_DATA_BROADCAST"; 
	tmp[9].itype =  MC_DATA_BROAD;
	tmp[9].sa_size = 2;  tmp[9].wc_size = 3; tmp[9].adr_size = 1;
	tmp[9].wc[0] = 17; tmp[9].wc[1] = 20; tmp[9].wc[2] = 21;  tmp[9].adr[0] = 31;
	tmp[9].sa[0] = 0; tmp[9].sa[1] = 31;
	
	tmp[10].itype = UNDEF;
	tmp[10].adr_size = 0;
	tmp[10].sa_size = 0;
	tmp[10].wc_size = 0;
}


DeviceMDCh* 
Glo::getDeviceOnRole(ROLE_OF_DEVICE role)
{
	switch(role) {
	case ROLE_TD: return getTarget();
	case ROLE_ETALON: return getEtalon();
	case ROLE_ETALON_2: return getEtalon2();
	}
	return NULL;
}


void MessageInfo::copy(MessageInfo* pArr)
{
	if(this == pArr || pArr == NULL)
		return;
	arr.clear();
	for(size_t i=0; i<pArr->size(); i++) {
		add((*pArr)[i]);
	}
}


bool
FULLCFGSTRUCT::operator ==(const FULLCFGSTRUCT& fcs)
{
	if(	descr == fcs.descr &&
		target == fcs.target &&
		etalon == fcs.etalon &&
		etalon2 == fcs.etalon2 &&
		tests == fcs.tests)

			return true;

	return false;
}

bool 
FULLCFGSTRUCT::operator !=(const FULLCFGSTRUCT& fcs)
{
	if(*this == fcs)
		return false;
	return true;
}


bool 
DEVICESAVEINFO::operator ==(const DEVICESAVEINFO& dsi)
{
	if(	present == dsi.present &&
		devParams == dsi.devParams)
		
			return true;

	return false;
}


bool 
AbstractDeviceParamsInfo::operator ==(const AbstractDeviceParamsInfo& adp)
{
	if( slot == adp.slot &&
		//typeDevice == adp.typeDevice &&
		role == adp.role &&
		freq == adp.freq &&
		mem == adp.mem &&
		modes == adp.modes &&
		cashOn == adp.cashOn &&
		usbPwrExtern == adp.usbPwrExtern)
			
			return true;

	return false;
}


bool 
TESTS_SETUP::operator ==(const TESTS_SETUP& ts)
{
	if(	base.tune == ts.base.tune &&
		base.arr == ts.base.arr &&
		round.tune == ts.round.tune &&
		round.arr == ts.round.arr &&
		transm.tune == ts.transm.tune &&
		transm.arr == ts.transm.arr
		)
			
			return true;

	return false;
}


bool 
MessageInfo::operator ==(const MessageInfo& vm)
{
	bool retVal = true;

	if(arr.size() != vm.arr.size())
		return false;
	for(size_t i=0; i<arr.size(); i++) {
	
		if(arr[i] != vm.arr[i]) {
			retVal = false;
			break;
		}
	}
	if(rtCBSize != vm.rtCBSize)
		return false;

	return retVal;
}


bool 
TUNING::operator ==(const TUNING& ts)
{
	if(	bc.on == ts.bc.on &&
		bc.off == ts.bc.off &&
		rt.diapason == ts.rt.diapason &&
		rt.sa1 == ts.rt.sa1 &&
		rt.sa2 == ts.rt.sa2 &&
		channel == ts.channel &&
		address == ts.address &&
		mode == ts.mode &&
		off_filter == ts.off_filter &&
		exParams.mode_extended == ts.exParams.mode_extended &&
		exParams.cfg2_oid == ts.exParams.cfg2_oid &&
		exParams.cfg6_.word == ts.exParams.cfg6_.word &&
		mode_alter_status == ts.mode_alter_status &&
		time_gap == ts.time_gap &&
		stopTestsOnError == ts.stopTestsOnError)
				
			return true;

	return false;
}


bool 
TUNING_TRM::operator ==(const TUNING_TRM& ts)
{
	if(	
		diapason == ts.diapason &&
		sa1 == ts.sa1 &&
		sa2 == ts.sa2 &&
		channel == ts.channel &&
		address == ts.address
	)				
		return true;

	return false;
}


bool 
PARAMETERS_CIRCLE_FRAME::operator ==(const PARAMETERS_CIRCLE_FRAME& pf)
{
	if(	channel == pf.channel &&
		timeFrame == pf.timeFrame &&
		timeMess == pf.timeMess &&
		stopOn == pf.stopOn)
			
		return true;

	return false;
}

bool 
Struct_StopON::operator ==(const Struct_StopON& s)
{
	if(	messStopOnErr == s.messStopOnErr &&
		frameStopOnErr == s.frameStopOnErr &&
		messStopOnSs == s.messStopOnSs &&
		frameStopOnSs == s.frameStopOnSs)
			
			return true;

	return false;
}

bool 
VALID_MESSAGE::operator ==(const VALID_MESSAGE& vm)
{
	if(	type == vm.type &&
		channel == vm.channel &&
		gapTime == vm.gapTime &&
		option == vm.option &&
		com1 == vm.com1 &&
		com2 == vm.com2 &&
		stat1 == vm.stat1 &&
		stat2 == vm.stat2 &&
		*this == vm.data)
			
			return true;

	return false;
}

bool 
VALID_MESSAGE::operator ==(const WORD* pD)
{
	bool retVal = true;

	for(size_t i=0; i<data_count(); i++) {
		if(data[i] != pD[i])
			return false;
	}

	return retVal;
}

bool CSTRUCTmsp_WORD::operator ==(const CSTRUCTmsp_WORD& w)
{
	return (command == w.command);
}

bool SSTRUCTmsp_WORD::operator ==(const SSTRUCTmsp_WORD& w)
{
	return (status == w.status);
}


