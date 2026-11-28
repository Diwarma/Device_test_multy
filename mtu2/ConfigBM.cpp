#include "ConfigBM.h"
#include "ConfigUI.h"
#include "Mode_MM.h"
ConfigBM::ConfigBM(DeviceMDCh* pDev, QDialog *parent) : Config(pDev, parent), Timer(nullptr) {
	
}

ConfigBM::~ConfigBM(){

}

void ConfigBM::onStart(LaunchParameters* params){
	closeDev();

	pModeTarget.reset(new Mode_MM(pDevice));

	connect(pModeTarget.data(), SIGNAL(write(QString, bool)), pUi, SLOT(onWrite(QString, bool)));
	Timer.reset(new QTimer);
	Timer->start(40);
	connect(Timer.data(), SIGNAL(timeout()), pModeTarget.data(), SLOT(writeToConsole()));
	pModeTarget->Configuration(params);
	emit setLed(true);
}

void ConfigBM::closeDev(){
	if (!Timer.isNull() && pModeTarget.isNull()){
		Timer->stop();
		disconnect(Timer.data(), SIGNAL(timeout()), pModeTarget.data(), SLOT(writeToConsole()));
		Timer.reset(nullptr);
	}
	Config::closeDev();
}