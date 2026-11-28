#include "dialtransmtsetup.h"
#include "dialmessages.h"

DialTransmtSetup::DialTransmtSetup(MessagesArray* pMA, tun_struct_trm tune, QWidget *parent)
	: QDialog(parent),
	pArray(pMA),
	my_tune(tune)
{
	ui.setupUi(this);

	connect(ui.butMessagesSetup, SIGNAL(clicked()), this, SLOT(onButMessageSetup()));
	connect(ui.checkDiapason, SIGNAL(clicked()), this, SLOT(onSaDiapason()));
	connect(ui.butOK, SIGNAL(clicked()), this, SLOT(onOk()));

	tmpArr.copy(pArray);

	showMessNumber();
	onDisplay();
}


DialTransmtSetup::~DialTransmtSetup()
{

}


void DialTransmtSetup::onButMessageSetup()
{
	ValidateMess mess;
	mess.defBcRt();
	DialMessages dial(mess);
	dial.setArray(&tmpArr);
	if(dial.exec() == QDialog::Accepted)
		tmpArr.copy(dial.getArray());
	showMessNumber();
}


void DialTransmtSetup::onDisplay(void)
{
	ui.spinAddress->setValue(my_tune.address);

	switch(my_tune.channel) {		
		case ECHANNEL_B: ui.comboChannel->setCurrentIndex(1); break;
		case ECHANNEL_AB: ui.comboChannel->setCurrentIndex(2); break;
		default: ui.comboChannel->setCurrentIndex(0);
	}

	ui.checkDiapason->setChecked(my_tune.diapason);
	ui.spinSaFrom->setValue(my_tune.sa1);
	ui.spinSaTo->setValue(my_tune.sa2);
	onSaDiapason();
}


void DialTransmtSetup::onSaDiapason(void)
{
	if(ui.checkDiapason->isChecked()) {
		ui.spinSaTo->setEnabled(true);
	}
	else {
		ui.spinSaTo->setEnabled(false);
	}
}


void DialTransmtSetup::onOk(void)
{
	my_tune.address = ui.spinAddress->value() & 0x1F;
	switch(ui.comboChannel->currentIndex()) {
		case 1: my_tune.channel = ECHANNEL_B; break;
		case 2: my_tune.channel = ECHANNEL_AB; break;
		default: my_tune.channel = ECHANNEL_A;
	}
	my_tune.diapason = ui.checkDiapason->isChecked();
	my_tune.sa1 = ui.spinSaFrom->value() & 0x1F;
	if(my_tune.diapason)
		my_tune.sa2 = ui.spinSaTo->value() & 0x1F;

	if(tmpArr.size() > 0) {
		pArray->clear();
		pArray->copy(&tmpArr);
	}

	accept();
}


void 
DialTransmtSetup::showMessNumber() 
{
	QString str = QString("Набор из %1 сообщений").arg(tmpArr.size());
	ui.butMessagesSetup->setText(str);
}