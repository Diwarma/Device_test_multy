#include "ConfigUI.h"
#include "ui_ConfigUI.h"
#include "dialmessages.h"
#include "ConfigUIBCWidget.h"

ConfigUI::ConfigUI(DeviceMDCh* pDev, QWidget *parent) :
	pDevice(pDev),
	QDialog(parent),
	ui(new Ui::ConfigUI),
	ledGray(":/res/bmp00001.bmp"),
	ledOrange(":/res/bmp00004.bmp"),
	ledGreen(":/res/bmp00002.bmp")
{
	ui->setupUi(this);

	pDevice->Selected = true;

	ui->Indicator->setPixmap(ledGray);
	ui->Status->setText("Отключен");

	connect(ui->ButStart, SIGNAL(clicked()), this, SLOT(onButStart()));
	connect(ui->ButStop, SIGNAL(clicked()), this, SLOT(onButStop()));
	connect(ui->ButExit, SIGNAL(clicked()), this, SLOT(onButExit()));
	
	params = new LaunchParameters;

}

ConfigUI::~ConfigUI(){
	emit close();
	pThread->wait();
	pDevice->Selected = false;
	delete params;
}

void ConfigUI::onWrite(QString str, bool err){
	if (err)
		ui->LogWindow->append("<p style='color: red;'>" + str + "</p>");
	else
		ui->LogWindow->append("<p>" + str + "</p>");
}

void ConfigUI::onButStop(){
	ButBlock(false);
	setLedOrange(true);
	emit stop();
}

void ConfigUI::onButExit(){
	emit close();
	pThread->wait();
	accept();
}

void ConfigUI::ButBlock(bool Block){
	ui->ButStart->setEnabled(Block);
	ui->ButStop->setEnabled(Block);
}

void ConfigUI::onSetLed(bool Green){
	setLedOrange(false);
	if (Green){
		ui->Indicator->setPixmap(ledGreen);
		ui->Status->setText("В работе!");
	}
	else{
		ui->Indicator->setPixmap(ledGray);
		ui->Status->setText("Отключен");
	}
	ButBlock(true);
}

void ConfigUI::setLedOrange(bool TurnOn){
	if (!TurnOn){
		Timer.stop();
		disconnect(&Timer, SIGNAL(timeout()), this, SLOT(ledOrangeTick()));
		return;
	}

	ui->Indicator->setPixmap(ledOrange);
	ui->Status->setText("Подготовка");
	ledOrangeCounter = 0;
	Timer.start(400);
	connect(&Timer, SIGNAL(timeout()), this, SLOT(ledOrangeTick()));
}

void ConfigUI::ledOrangeTick(){
	ledOrangeCounter++;
	switch (ledOrangeCounter % 4)
	{
	case 0:
		ui->Status->setText("Подготовка");
		break;
	case 1:
		ui->Status->setText("Подготовка.");
		break;
	case 2:
		ui->Status->setText("Подготовка..");
		break;
	case 3:
		ui->Status->setText("Подготовка...");
		break;
	}
}