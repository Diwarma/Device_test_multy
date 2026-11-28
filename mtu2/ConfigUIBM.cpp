#include "ConfigUIBM.h"
#include "ui_ConfigUI.h"
#include "ConfigBM.h"

ConfigUIBM::ConfigUIBM(DeviceMDCh* pDev, QWidget *parent) : ConfigUI(pDev, parent) {

	this->setWindowTitle(QString::fromUtf8("Конфигурация МШ. Слот ") + QString::number(pDev->getSlot()));

	ConfigBM* pBm = new ConfigBM(pDev, this);
	pThread.reset(new QThread());
	pBm->moveToThread(pThread.data());

	connect(this, SIGNAL(start(LaunchParameters*)), pBm, SLOT(onStart(LaunchParameters*)));
	connect(this, SIGNAL(stop()), pBm, SLOT(onStop()));
	connect(this, SIGNAL(close()), pBm, SLOT(onClose()));
	connect(pBm, SIGNAL(setLed(bool)), this, SLOT(onSetLed(bool)));

	pThread->start();
}

ConfigUIBM::~ConfigUIBM(){

}

void ConfigUIBM::onButStart(){
	ButBlock(false);
	setLedOrange(true);

	params->modeExtended = true;
	params->mmFilterOff = false;

	emit start(params);
}