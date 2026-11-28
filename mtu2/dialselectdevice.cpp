#include "dialselectdevice.h"


DialSelectDevice::DialSelectDevice(QWidget *parent) : QDialog(parent), rd(ROLE_NONE) {
	
	ui.setupUi(this);

	DeviceMDCh* pDev = Glo::my()->getTarget();
	if (pDev->isOpen() && !pDev->Selected)
		ui.comboDevices->addItem(Utilitarian::GetDescriptionOfDevice(pDev), QVariant(ROLE_TD));

	pDev = Glo::my()->getEtalon();
	if (pDev->isOpen() && !pDev->Selected)
		ui.comboDevices->addItem(Utilitarian::GetDescriptionOfDevice(pDev), QVariant(ROLE_ETALON));

	pDev = Glo::my()->getEtalon2();
	if (pDev->isOpen() && !pDev->Selected)
		ui.comboDevices->addItem(Utilitarian::GetDescriptionOfDevice(pDev), QVariant(ROLE_ETALON_2));

	count = ui.comboDevices->count();

	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOk()));
}

DialSelectDevice::~DialSelectDevice(){

}


void DialSelectDevice::onOk(void){
	rd = (ROLE_OF_DEVICE)ui.comboDevices->currentData().toInt();
	accept();
}

