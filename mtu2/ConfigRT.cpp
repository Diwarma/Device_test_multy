#include "ConfigRT.h"
#include "ConfigUI.h"
#include "Mode_RT.h"
ConfigRT::ConfigRT(DeviceMDCh* pDev, QDialog *parent) : Config(pDev, parent), Timer(nullptr) {
	
}

ConfigRT::~ConfigRT(){

}

void ConfigRT::onStart(LaunchParameters* params){
	closeDev();

	pModeTarget.reset(new Mode_RT(pDevice));

	connect(pModeTarget.data(), SIGNAL(write(QString, bool)), pUi, SLOT(onWrite(QString, bool)));
	Timer.reset(new QTimer);
	Timer->start(40);
	connect(Timer.data(), SIGNAL(timeout()), pModeTarget.data(), SLOT(writeToConsole()));
	pModeTarget->Configuration(params);
	emit setLed(true);
}

void ConfigRT::closeDev(){
	if (!Timer.isNull() && pModeTarget.isNull()){
		Timer->stop();
		disconnect(Timer.data(), SIGNAL(timeout()), pModeTarget.data(), SLOT(writeToConsole()));
		Timer.reset(nullptr);
	}
	Config::closeDev();
}