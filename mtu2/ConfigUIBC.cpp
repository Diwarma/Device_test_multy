#include "ConfigUIBC.h"
#include "ConfigBC.h"
#include "ui_ConfigUI.h"
#include "dialmessages.h"
#include "ConfigUIBCWidget.h"

ConfigUIBC::ConfigUIBC(DeviceMDCh* pDev, QWidget *parent) : ConfigUI(pDev, parent) {
	
	UiWidget = new ConfigUIBCWidget(this);
	ui->verticalLayout_3->insertWidget(0, UiWidget);

	connect(UiWidget->ui.ButMsg, SIGNAL(clicked()), this, SLOT(onButMsg()));
	connect(UiWidget->ui.ButBusA, SIGNAL(clicked()), this, SLOT(onButBusA()));
	connect(UiWidget->ui.ButBusB, SIGNAL(clicked()), this, SLOT(onButBusB()));
	connect(UiWidget->ui.BoxAddr, SIGNAL(currentIndexChanged(int)), this, SLOT(onBoxAddr(int)));
	connect(UiWidget->ui.BoxAddr_2, SIGNAL(currentIndexChanged(int)), this, SLOT(onBoxAddr_2(int)));

	UiWidget->ui.BoxAddr->addItem(QString::number(0));
	UiWidget->ui.BoxAddr_2->addItem(QString::number(0));
	for (int i = 1; i < 31; ++i){
		UiWidget->ui.BoxAddr->addItem(QString::number(i));
		UiWidget->ui.BoxSubaddr->addItem(QString::number(i));
		UiWidget->ui.BoxAddr_2->addItem(QString::number(i));
		UiWidget->ui.BoxSubaddr_2->addItem(QString::number(i));
	}
	UiWidget->ui.BoxAddr->setCurrentIndex(0);
	UiWidget->ui.BoxAddr_2->setCurrentIndex(1);
	this->setWindowTitle(QString::fromUtf8("Конфигурация КШ. Слот ") + QString::number(pDev->getSlot()));

	ConfigBC* pBc = new ConfigBC(pDev, this);
	pThread.reset(new QThread());
	pBc->moveToThread(pThread.data());

	connect(this, SIGNAL(start(LaunchParameters*)), pBc, SLOT(onStart(LaunchParameters*)));
	connect(this, SIGNAL(stop()), pBc, SLOT(onStop()));
	connect(this, SIGNAL(close()), pBc, SLOT(onClose()));
	connect(pBc, SIGNAL(setLed(bool)), this, SLOT(onSetLed(bool)));

	pThread->start();
}

ConfigUIBC::~ConfigUIBC(){

}

void ConfigUIBC::onButMsg(){
	ValidateMess mess;
	mess.defBcRt();
	mess.com1.partsCW.address = UiWidget->ui.BoxAddr->currentIndex();
	mess.com1.partsCW.sa = UiWidget->ui.BoxSubaddr->currentIndex() + 1;
	mess.com2.partsCW.address = UiWidget->ui.BoxAddr_2->currentIndex();
	mess.com2.partsCW.sa = UiWidget->ui.BoxSubaddr_2->currentIndex() + 1;

	DialMessages dial(mess);

	MessagesArray* pMsgArr = Glo::my()->getConfigArray();
	for (int i = 0; i < pMsgArr->size(); i++){
		(*pMsgArr)[i]->com1.partsCW.address = UiWidget->ui.BoxAddr->currentIndex();
		(*pMsgArr)[i]->com1.partsCW.sa = UiWidget->ui.BoxSubaddr->currentIndex() + 1;
		(*pMsgArr)[i]->com2.partsCW.address = UiWidget->ui.BoxAddr_2->currentIndex();
		(*pMsgArr)[i]->com2.partsCW.sa = UiWidget->ui.BoxSubaddr_2->currentIndex() + 1;
	}
	dial.setArray(pMsgArr);
	dial.exec();

	*pMsgArr = *dial.getArray();
}

void ConfigUIBC::onButBusA(){
	BusA = true;
	UiWidget->ui.ButBusA->setChecked(BusA);
	UiWidget->ui.ButBusB->setChecked(!BusA);
}

void ConfigUIBC::onButBusB(){
	BusA = false;
	UiWidget->ui.ButBusA->setChecked(BusA);
	UiWidget->ui.ButBusB->setChecked(!BusA);
}

void ConfigUIBC::onButStart(){
	ButBlock(false);
	setLedOrange(true);

	tun_struct* tuning = Glo::my()->getTune();
	params->onLine = true;
	params->messageKnowsOwnChannel = true;
	params->messageKnowsOwnAddress = false;
	params->messageKnowsOwnSubaddress = false;
	params->modeExtended = tuning->exParams.mode_extended;
	params->alterSwMode = tuning->mode_alter_status;
	params->timeMess = tuning->time_gap;
	params->curChannel = BusA ? CUR_CH_A : CUR_CH_B;
	params->address = UiWidget->ui.BoxAddr->currentIndex();
	params->sa = UiWidget->ui.BoxSubaddr->currentIndex() + 1;

	MessagesArray* pMsgArr = Glo::my()->getConfigArray();

	for (int i = 0; i < pMsgArr->size(); i++){
		switch ((*pMsgArr)[i]->type)
		{
		case BC_RT:
		case RT_BC:
		case BC_RT_BROAD:
			(*pMsgArr)[i]->com1.partsCW.address = UiWidget->ui.BoxAddr->currentIndex();
			(*pMsgArr)[i]->com1.partsCW.sa = UiWidget->ui.BoxSubaddr->currentIndex() + 1;
			break;
		case RT_RT:
		case RT_RT_BROAD:
			(*pMsgArr)[i]->com1.partsCW.address = UiWidget->ui.BoxAddr->currentIndex();
			(*pMsgArr)[i]->com1.partsCW.sa = UiWidget->ui.BoxSubaddr->currentIndex() + 1;
			(*pMsgArr)[i]->com2.partsCW.address = UiWidget->ui.BoxAddr_2->currentIndex();
			(*pMsgArr)[i]->com2.partsCW.sa = UiWidget->ui.BoxSubaddr_2->currentIndex() + 1;
			break;
		case MC:
		case MC_DATA_TX:
		case MC_DATA_RX:
		case MC_BROAD:
		case MC_DATA_BROAD:
			(*pMsgArr)[i]->com1.partsCW.address = UiWidget->ui.BoxAddr->currentIndex();
			if ((*pMsgArr)[i]->com1.partsCW.sa && (*pMsgArr)[i]->com1.partsCW.sa != 32)
				(*pMsgArr)[i]->com1.partsCW.sa = 0;
			(*pMsgArr)[i]->com2.partsCW.address = UiWidget->ui.BoxAddr_2->currentIndex();
			if ((*pMsgArr)[i]->com2.partsCW.sa && (*pMsgArr)[i]->com2.partsCW.sa != 32)
				(*pMsgArr)[i]->com2.partsCW.sa = 0;
			break;
		}
	}

	if (tuning->mode & MODE_BC)
		params->targetMode = MD_BC;

	emit start(params);
}

void ConfigUIBC::onBoxAddr(int Index){
	if (UiWidget->ui.BoxAddr->currentIndex() == UiWidget->ui.BoxAddr_2->currentIndex())
		UiWidget->ui.BoxAddr_2->setCurrentIndex((Index + 1) % 31);
}

void ConfigUIBC::onBoxAddr_2(int Index){
	if (UiWidget->ui.BoxAddr_2->currentIndex() == UiWidget->ui.BoxAddr->currentIndex())
		UiWidget->ui.BoxAddr->setCurrentIndex((Index + 1) % 31);
}

void ConfigUIBC::ButBlock(bool Block){

	ConfigUI::ButBlock(Block);
	UiWidget->ui.BoxAddr->setEnabled(Block);
	UiWidget->ui.BoxAddr_2->setEnabled(Block);
	UiWidget->ui.BoxSubaddr->setEnabled(Block);
	UiWidget->ui.BoxSubaddr_2->setEnabled(Block);
	UiWidget->ui.BoxSubaddr->setEnabled(Block);
	UiWidget->ui.ButMsg->setEnabled(Block);
	UiWidget->ui.ButBusA->setEnabled(Block);
	UiWidget->ui.ButBusB->setEnabled(Block);
}