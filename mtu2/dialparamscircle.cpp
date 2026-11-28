#include "dialparamscircle.h"

DialParamsCircle::DialParamsCircle(ValidateMess* pMess, circle_params* pCP, QWidget *parent)
	: QDialog(parent),
	tempMess(*pMess),
	pLP(pCP)
{
	ui.setupUi(this);

	((DataWordsWidget*)(ui.widget))->set(&tempMess);
	
	for(size_t i=0; i<MAX_STD_FORMATS + 1; i++) {
		QVariant tp = fmts.tmp[i].itype;
		ui.comboType->insertItem(i, Utilitarian::GetDescriptionOfMessageType(fmts.tmp[i].itype, true), tp);
	}

	checkAndSetMessTypeAndParams();

	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOK()));
	connect(ui.comboType, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeComboType()));
	connect(ui.comboWC, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeComboWc()));
	connect(ui.lineTimeMess, SIGNAL(textEdited(QString)), this, SLOT(onChangeTimeSlot()));
	connect(ui.comboAddress, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeAdress()));
	connect(ui.comboSA, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeSA()));

	ui.comboChannel->addItem("А", QVariant(ECHANNEL_A));
	ui.comboChannel->addItem("Б", QVariant(ECHANNEL_B));
	ui.comboChannel->addItem("А + Б", QVariant(ECHANNEL_AB));
	ui.comboChannel->setCurrentIndex(int(pLP->channel) - 1);

	QString str = QString("%1").arg(pLP->timeMess);
	ui.lineTimeMess->setText(str);
	str = QString("%1").arg(pLP->timeFrame);
	ui.lineTimeFrame->setText(str);
	
	ui.checkErrFrm->setChecked(pLP->stopOn.frameStopOnErr);
	ui.checkErrMsg->setChecked(pLP->stopOn.messStopOnErr);
	ui.checkSsFrm->setChecked(pLP->stopOn.frameStopOnSs);
	ui.checkSsMsg->setChecked(pLP->stopOn.messStopOnSs);
	
}

DialParamsCircle::~DialParamsCircle()
{

}


void 
DialParamsCircle::checkAndSetMessTypeAndParams()
{
	int res = 0;
	for(int i=0; i<MAX_STD_FORMATS; i++) {
		if(fmts.tmp[i].itype == tempMess.type) {
			res = i;
			break;
		}
	}
	ui.comboType->setCurrentIndex(res);
	
	onChangeComboType();

	for(size_t i=0; i<ui.comboAddress->count(); i++) {
		if(ui.comboAddress->itemData(i).toInt() == tempMess.com1.partsCW.address) {
			ui.comboAddress->setCurrentIndex(i);
			break;
		}
	}

	for(size_t i=0; i<ui.comboSA->count(); i++) {
		if(ui.comboSA->itemData(i).toInt() == tempMess.com1.partsCW.sa) {
			ui.comboSA->setCurrentIndex(i);
			break;
		}
	}

	for(size_t i=0; i<ui.comboWC->count(); i++) {
		if(ui.comboWC->itemData(i).toInt() == tempMess.com1.partsCW.wc) {
			ui.comboWC->setCurrentIndex(i);
			break;
		}
	}

	updateDatas();
}


void DialParamsCircle::updateDatas(void)
{
	((DataWordsWidget*)(ui.widget))->dataUpdate();
}


void DialParamsCircle::onChangeComboType()
{
	update();
	
	int pos = ui.comboType->currentIndex();
	if(pos == -1)
		return;
	
	tempMess.type = fmts.tmp[pos].itype;
	ChangeAddrSaWcCombo(pos);
	
	calcCommandWords();	
	TitleMess();
}


void 
DialParamsCircle::ChangeAddrSaWcCombo(int pos)
{
	if(pos == -1 || pos >= MAX_STD_FORMATS)
		return;

	ui.comboAddress->clear();
	for(size_t i=0; i<fmts.tmp[pos].adr_size; i++)
		ui.comboAddress->addItem(QString("%1").arg(fmts.tmp[pos].adr[i]), QVariant(fmts.tmp[pos].adr[i]));

	ui.comboSA->clear();
	for(size_t i=0; i<fmts.tmp[pos].sa_size; i++)
		ui.comboSA->addItem(QString("%1").arg(fmts.tmp[pos].sa[i]), QVariant(fmts.tmp[pos].sa[i]));

	ui.comboWC->clear();
	for(size_t i=0; i<fmts.tmp[pos].wc_size; i++)
		ui.comboWC->addItem(QString("%1").arg(fmts.tmp[pos].wc[i]), QVariant(fmts.tmp[pos].wc[i] == 32 ? 0 : fmts.tmp[pos].wc[i]));

}


void DialParamsCircle::onChangeComboWc()
{
	update();

	if(ui.comboWC->currentIndex() == -1)
		return;
	
	int val = ui.comboWC->itemData(ui.comboWC->currentIndex()).toInt();
	tempMess.com1.partsCW.wc = val & 0x1F;
	tempMess.com2.partsCW.wc = val & 0x1F;

	updateDatas();
	calcCommandWords();
	TitleMess();
}


void 
DialParamsCircle::onChangeTimeSlot()
{
	QString str = ui.lineTimeMess->text();
	tempMess.gapTime = str.toInt();
}


void DialParamsCircle::onOK() 
{
	update();
	
	/// Формирование outMess
	outMess = tempMess;
	outMess.com1.partsCW.sa = tempMess.com1.partsCW.sa;
	outMess.com2.partsCW.sa = tempMess.com2.partsCW.sa;
	if(outMess.type < 6) {
		outMess.com1.partsCW.wc = tempMess.data_count();
		outMess.com2.partsCW.wc = tempMess.data_count();
	}
	switch(tempMess.type) {
			case BC_RT : outMess.com1.partsCW.t_r = 0; break;
			case RT_BC : outMess.com1.partsCW.t_r = 1; break;
			case RT_RT : outMess.com1.partsCW.t_r = 0 ;
						 outMess.com2.partsCW.t_r = 1 ;break;
			case BC_RT_BROAD : outMess.com1.partsCW.t_r = 0; break;
			case RT_RT_BROAD : outMess.com1.partsCW.t_r = 0 ;
						 outMess.com2.partsCW.t_r = 1 ; break;
			case MC	: outMess.com1.partsCW.t_r = 0; ; break;
			case MC_DATA_TX	 : outMess.com1.partsCW.t_r = 1; ; break;
			case MC_DATA_RX : outMess.com1.partsCW.t_r = 0;; break;
			case MC_BROAD : outMess.com1.partsCW.t_r = 0; ; break;
			case MC_DATA_BROAD : outMess.com1.partsCW.t_r = 0; ;	break;
		}		

	for(size_t n=0; n<tempMess.data_count(); n++)
		outMess.data[n] = tempMess.data[n];
	//
	ui.comboChannel->update();
	int val = ui.comboChannel->itemData(ui.comboChannel->currentIndex()).toInt();
	pLP->channel = ECHANNEL(val);
	pLP->timeMess = ui.lineTimeMess->text().toInt();
	pLP->timeFrame = ui.lineTimeFrame->text().toInt();
	pLP->stopOn.frameStopOnErr = ui.checkErrFrm->isChecked();
	pLP->stopOn.messStopOnErr = ui.checkErrMsg->isChecked();
	pLP->stopOn.frameStopOnSs = ui.checkSsFrm->isChecked();
	pLP->stopOn.messStopOnSs = ui.checkSsMsg->isChecked();

	accept();
}


void DialParamsCircle::TitleMess(void)
{
	QString str;
	str = Utilitarian::GetDescriptionOfMessage(&tempMess, true);
	this->setWindowTitle(QString("Сообщение для циклической передачи : ") + str);

}


void  DialParamsCircle::calcCommandWords()
{
	bool cw2_enable = (tempMess.type == RT_RT || tempMess.type == RT_RT_BROAD);
	QString str = QString("%1").arg(tempMess.com1.command, 4, 16, QLatin1Char('0'));
	str = str.toUpper();
	ui.lineCW1->setText(str);
	if(cw2_enable) {
		ui.lineCW2->setEnabled(true);
		str = QString("%1").arg(tempMess.com2.command, 4, 16, QLatin1Char('0')).toUpper();
		ui.lineCW2->setText(str);
	}
	else {
		ui.lineCW2->setEnabled(false);
		ui.lineCW2->setText("-");
	}

}


void 
DialParamsCircle::onChangeAdress()
{
	if(ui.comboAddress->currentIndex() == -1)
		return;
	
	int val = ui.comboAddress->itemData(ui.comboAddress->currentIndex()).toInt();
	tempMess.com1.partsCW.address = val & 0x1F;
	tempMess.com2.partsCW.address = (val + 1) & 0x1F;

	calcCommandWords();
}

void 
DialParamsCircle::onChangeSA()
{
	if(ui.comboSA->currentIndex() == -1)
		return;
	
	int val = ui.comboSA->itemData(ui.comboSA->currentIndex()).toInt();
	tempMess.com1.partsCW.sa = val & 0x1F;
	tempMess.com2.partsCW.sa = val  & 0x1F;

	calcCommandWords();
}
