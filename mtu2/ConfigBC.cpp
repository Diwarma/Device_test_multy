#include "ConfigBC.h"
#include "ConfigUI.h"
#include "Mode_BC.h"

ConfigBC::ConfigBC(DeviceMDCh* pDev, QDialog *parent) : Config(pDev, parent){

}

ConfigBC::~ConfigBC(){

}

void ConfigBC::onStart(LaunchParameters* params){
	closeDev();

	pModeTarget.reset(new Mode_BC(pDevice));

	connect(pModeTarget.data(), SIGNAL(write(QString, bool)), pUi, SLOT(onWrite(QString, bool)));

	pModeTarget->ConfigMode = true;
	pModeTarget->Configuration(params);
	pModeTarget->Start();
	pModeTarget->writeToConsole();
	pModeTarget->ConfigMode = false;

	emit setLed(true);
}