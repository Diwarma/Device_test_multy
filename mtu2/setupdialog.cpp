#include "setupdialog.h"
#include "paramsmessage.h"
#include "dialmessages.h"
#include "dialbuffrt.h"
#include "paramscfgregs.h"

SetupDialog::SetupDialog(QWidget *parent)
	: QDialog(parent)	
{
	ui.setupUi(this);

	connect(ui.butOK, SIGNAL(clicked()), this, SLOT(onOk()));
	connect(ui.butMessagesSetup, SIGNAL(clicked()), this, SLOT(onButMessageSetup()));
	connect(ui.checkDiapason, SIGNAL(clicked()), this, SLOT(onSaDiapason()));
	connect(ui.butRtDataTransmit, SIGNAL(clicked()), this, SLOT(onDatasRtBufferChange()));
	connect(ui.butDefault, SIGNAL(clicked()), this, SLOT(onDefault()));
	connect(ui.BCmode, SIGNAL(toggled(bool)), this, SLOT(onCheckModes()));
	connect(ui.BCmodeOnline, SIGNAL(toggled(bool)), this, SLOT(onCheckModes()));
	connect(ui.BCmodeOffline, SIGNAL(toggled(bool)), this, SLOT(onCheckModes()));
	connect(ui.RTmode, SIGNAL(toggled(bool)), this, SLOT(onCheckModes()));
	connect(ui.RTmodeAlterSW, SIGNAL(toggled(bool)), this, SLOT(onCheckModes()));
	connect(ui.MMmode, SIGNAL(toggled(bool)), this, SLOT(onCheckModes()));
	connect(ui.MMmodeFilterOff, SIGNAL(toggled(bool)), this, SLOT(onCheckModes()));
	connect(ui.butExtParams, SIGNAL(clicked()), this, SLOT(onExtParams()));

	onDisplay();
	onCheckModes();	
}

SetupDialog::~SetupDialog()
{

}


void SetupDialog::onCheckModes(void)
{
	bool bc = ui.BCmode->isChecked();
	bool bcOn = ui.BCmodeOnline->isChecked();
	bool bcOff = ui.BCmodeOffline->isChecked();
	bool rt = ui.RTmode->isChecked();
	bool rtAlt = ui.RTmodeAlterSW->isChecked();
	bool mm = ui.MMmode->isChecked();
	bool mmFlt = ui.MMmodeFilterOff->isChecked();

	if(!bc && (bcOn || bcOff)) {
		ui.BCmodeOnline->setChecked(false);
		ui.BCmodeOffline->setChecked(false);
	}
	if(bc && !(bcOn || bcOff)) 
		ui.BCmodeOnline->setChecked(true);

	if(!rt && rtAlt)
		ui.RTmodeAlterSW->setChecked(false);
	if(!mm && mmFlt)
		ui.MMmodeFilterOff->setChecked(false);
}


void SetupDialog::onDefault(void)
{
	my_tune.ini();
	arr.clear();
	Utilitarian::SetMessagesDefault(arr);
	rtBuff.setDefaults(); //TwoDimensional* gld = Glo::my()->dataRtBuffer();
	onDisplay();
}

void SetupDialog::onButMessageSetup()
{
	ValidateMess mess;
	mess.defBcRt();
	DialMessages dial(mess);	
	dial.setArray(&arr);
	if(dial.exec() == QDialog::Accepted) {
		arr.copy(dial.getArray());
		ShowNumberMessages();
	}
}


void SetupDialog::Initial(tun_struct tune)
{
	my_tune = tune;
	arr.copy(Glo::my()->getArray());
	rtBuff.copy(Glo::my()->dataRtBuffer());
	onDisplay();
}


void SetupDialog::onDisplay(void)
{
	ui.spinAddress->setValue(my_tune.address);

	switch(my_tune.channel) {		
		case ECHANNEL_B: ui.comboChannel->setCurrentIndex(1); break;
		case ECHANNEL_AB: ui.comboChannel->setCurrentIndex(2); break;
		default: ui.comboChannel->setCurrentIndex(0);
	}

	ui.BCmode->setChecked(my_tune.mode & MODE_BC);
	ui.BCmodeOnline->setChecked(my_tune.bc.on);
	ui.BCmodeOffline->setChecked(my_tune.bc.off);
	ui.RTmode->setChecked(my_tune.mode & MODE_RT);
	ui.RTmodeAlterSW->setChecked(my_tune.mode_alter_status);
	ui.MMmode->setChecked(my_tune.mode & MODE_MM);
	ui.MMmodeFilterOff->setChecked(my_tune.off_filter);
	ui.WMmode->setChecked(my_tune.mode & MODE_MW);

	ui.checkDiapason->setChecked(my_tune.rt.diapason);
	ui.spinSaFrom->setValue(my_tune.rt.sa1);
	ui.spinSaTo->setValue(my_tune.rt.sa2);

	//ui.checkExtendedOff->setChecked(!my_tune.mode_extended);
	ui.checkStopOnError->setChecked(my_tune.stopTestsOnError);

	onSaDiapason();
	ShowNumberMessages();
}

void SetupDialog::onSaDiapason(void)
{
	if(ui.checkDiapason->isChecked()) {
		ui.spinSaTo->setEnabled(true);
	}
	else {
		ui.spinSaTo->setEnabled(false);
	}
}

void SetupDialog::onDatasRtBufferChange(void)
{
	DialBuffRT dial(&rtBuff);
	dial.exec();
}


void SetupDialog::ShowNumberMessages(void)
{
	QString str = QString("Набор сообщений режима КШ \n (из %1)").arg(arr.size());
	ui.butMessagesSetup->setText(str);
}


void SetupDialog::onOk()
{
	update();
	my_tune.address = ui.spinAddress->value() & 0x1F;
	switch(ui.comboChannel->currentIndex()) {
		case 1: my_tune.channel = ECHANNEL_B; break;
		case 2: my_tune.channel = ECHANNEL_AB; break;
		default: my_tune.channel = ECHANNEL_A;
	}
	my_tune.rt.diapason = ui.checkDiapason->isChecked();
	my_tune.rt.sa1 = ui.spinSaFrom->value() & 0x1F;
	my_tune.rt.sa2 = ui.spinSaTo->value() & 0x1F;

	//my_tune.mode_extended = ! ui.checkExtendedOff->isChecked();

	my_tune.mode = 0;
	my_tune.mode |= ui.BCmode->isChecked() ? MODE_BC : 0;
	my_tune.mode |= ui.RTmode->isChecked() ? MODE_RT : 0;
	my_tune.mode |= ui.MMmode->isChecked() ? MODE_MM : 0;
	my_tune.mode |= ui.WMmode->isChecked() ? MODE_MW : 0;

	my_tune.bc.on = ui.BCmodeOnline->isChecked();
	my_tune.bc.off = ui.BCmodeOffline->isChecked();
	my_tune.mode_alter_status = ui.RTmodeAlterSW->isChecked();
	my_tune.off_filter = ui.MMmodeFilterOff->isChecked();

	my_tune.stopTestsOnError = ui.checkStopOnError->isChecked();

	Glo::my()->getArray()->copy(&arr);
	Glo::my()->dataRtBuffer()->copy(&rtBuff);

	accept();
}


void SetupDialog::onExtParams(void)
{
	ParamsCfgRegs pcf(&my_tune);

	if(pcf.exec() == QDialog::Accepted) 
		my_tune.exParams = pcf.tune().exParams;
}