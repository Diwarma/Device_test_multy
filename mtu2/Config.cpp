#include "Config.h"
#include "ConfigUI.h"

Config::Config(DeviceMDCh* pDev, QDialog *parent) : pDevice(pDev){
	pUi = (ConfigUI*)parent;
	pModeTarget.reset(nullptr);
}

Config::~Config(){

}

void Config::closeDev(){
	if (!pModeTarget.isNull())
		pModeTarget->Stop();
}

void Config::onClose(){
	closeDev();
	emit setLed(false);
	QThread::currentThread()->quit();
}

void Config::onStop(){
	closeDev();
	emit setLed(false);
}