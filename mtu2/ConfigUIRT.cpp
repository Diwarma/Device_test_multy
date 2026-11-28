#include "ConfigUIRT.h"

#include "ConfigUIBC.h"
#include "ConfigRT.h"
#include "ui_ConfigUI.h"
#include "ConfigUIRTWidget.h"

ConfigUIRT::ConfigUIRT(DeviceMDCh* pDev, QWidget *parent) : ConfigUI(pDev, parent) {
	UiWidget = new ConfigUIRTWidget(this);
	ui->verticalLayout_3->insertWidget(0, UiWidget);

	UiWidget->ui.BoxAddr->addItem(QString::number(0));
	for (int i = 1; i < 31; ++i)
		UiWidget->ui.BoxAddr->addItem(QString::number(i));

	this->setWindowTitle(QString::fromUtf8("Конфигурация ОУ. Слот ") + QString::number(pDev->getSlot()));

	Mess.type = RT_BC;
	UiWidget->ui.widget->set(&Mess);

	ConfigRT* pRt = new ConfigRT(pDev, this);
	pThread.reset(new QThread());
	pRt->moveToThread(pThread.data());

	connect(this, SIGNAL(start(LaunchParameters*)), pRt, SLOT(onStart(LaunchParameters*)));
	connect(this, SIGNAL(stop()), pRt, SLOT(onStop()));
	connect(this, SIGNAL(close()), pRt, SLOT(onClose()));
	connect(pRt, SIGNAL(setLed(bool)), this, SLOT(onSetLed(bool)));

	pThread->start();
}

ConfigUIRT::~ConfigUIRT(){

}

void ConfigUIRT::onButStart(){
	ButBlock(false);
	setLedOrange(true);

	params->modeExtended = 1;
	params->alterSwMode = 0;
	params->address = UiWidget->ui.BoxAddr->currentIndex();
	params->sa = 1;
	for (size_t i = 0; i < MAX_DATA_COUNT; i++)
		Glo::my()->dataRtBuffer()->set(params->sa, i, Mess.data[i]);
	emit start(params);
}

void ConfigUIRT::ButBlock(bool Block){

	ConfigUI::ButBlock(Block);
	UiWidget->ui.BoxAddr->setEnabled(Block);
	UiWidget->ui.widget->setEnabled(Block);
}