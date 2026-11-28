#include "paramsmessage.h"

ParamsMessage::ParamsMessage(ValidateMess* pMess, QWidget *parent)
	: QDialog(parent)
	//pmess(pMess)
{
	pmess = pMess;
	ui.setupUi(this);

	for(size_t i=0; i<MAX_STD_FORMATS + 1; i++) {
		QVariant tp = fmts.tmp[i].itype;
		ui.comboType->insertItem(i, Utilitarian::GetDescriptionOfMessageType(fmts.tmp[i].itype, true), tp);
	}

	((DataWordsWidget*)(ui.widget))->set(pmess);

	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOK()));
	connect(ui.comboType, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeComboType()));
	connect(ui.comboCW, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeComboWc()));
	//connect(ui.comboCW, SIGNAL(highlighted(int)), this, SLOT(onChangeComboWc()));
	connect(ui.pause, SIGNAL(textEdited(QString)), this, SLOT(onChangeTimeSlot()));

	initial();
}

ParamsMessage::~ParamsMessage()
{
}

void ParamsMessage::initial()
{
	// Устанавливаем тип (с проверкой)
	checkAndSetMessType();
	// Устанавливаем СД/КУ (с проверкой)
	setWcVectorOnType();
	// Уст. время слота
	setTimeSlot();
	// Уст. данные
	updateDatas();
	// Вычисляем командные слова
	calcCommandWords();
	// Заголовок
	TitleMess();
}


void 
ParamsMessage::checkAndSetMessType()
{
	int res = 0;
	for(int i=0; i<MAX_STD_FORMATS; i++) {
		if(fmts.tmp[i].itype == pmess->type) {
			res = i;
			break;
		}
	}
	ui.comboType->setCurrentIndex(res);	
}


void 
ParamsMessage::setWcVectorOnType()
{
	QString s;
	
	disconnect(ui.comboCW, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeComboWc()));
	int pos = ui.comboType->currentIndex();
	if(pos == -1) 
		pos = 10; // UNDEF
	
	ui.comboCW->clear();
	for(int i=0; i<fmts.tmp[pos].wc_size; i++) {
		s = QString("%1").arg(fmts.tmp[pos].wc[i]);
		ui.comboCW->addItem(s, (QVariant)(fmts.tmp[pos].wc[i]));
	}
	
	WORD fakeWc = pmess->com1.partsCW.wc;
		switch(pmess->type) {
		case BC_RT : 
		case RT_BC :	
		case RT_RT :
		case BC_RT_BROAD :
		case RT_RT_BROAD :
			if(pmess->com1.partsCW.wc == 0)
				fakeWc = 32;
			break;
		}	
	
	for(size_t i=0; i<fmts.tmp[pos].wc_size; i++) {
		if(fmts.tmp[pos].wc[i] == fakeWc) {
			ui.comboCW->setCurrentIndex(i);
			connect(ui.comboCW, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeComboWc()));
			return;
		}
	}

	ui.comboCW->setCurrentIndex(0);
	connect(ui.comboCW, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeComboWc()));
}

void ParamsMessage::setTimeSlot()
{
	ui.pause->clear();
	QString str = QString("%1").arg(pmess->gapTime);
	ui.pause->insert(str);
}

void ParamsMessage::updateDatas(void)
{
	if( pmess->type == RT_BC ||
		pmess->type == RT_RT ||
		pmess->type == RT_RT_BROAD) {

			ui.widget->setEnabled(false);

	}
	else 
		ui.widget->setEnabled(true);

	((DataWordsWidget*)(ui.widget))->dataUpdate();
}


void ParamsMessage::onChangeComboType()
{
	update();
	
	int pos = ui.comboType->currentIndex();
	if(pos == -1)
		return;
	
	pmess->type = fmts.tmp[pos].itype;
	NormalizeMessage();

	initial();
}

void ParamsMessage::onChangeComboWc()
{
	update();
	int data = getWC();
	if(data == -1)
		return;
	pmess->com1.partsCW.wc = data & 0x1F;
	pmess->com2.partsCW.wc = data & 0x1F;

	updateDatas();
	calcCommandWords();
	TitleMess();
}


void 
ParamsMessage::onChangeTimeSlot()
{
	QString str = ui.pause->text();
	pmess->gapTime = str.toInt();
}

/////////////////////////////////////////


WORD 
ParamsMessage::getWC()
{
	WORD retVal = 0xFFFF;
	int pos = ui.comboCW->currentIndex();
	if(pos == -1)
		return retVal;
	retVal = ui.comboCW->itemData(pos).toInt();
	return retVal;
}

void ParamsMessage::onOK() 
{
	update();
	
	int i = ui.comboType->currentIndex();
	if(i == -1)
		return;
	pmess->type = fmts.tmp[i].itype;
	QString str;

	pmess->com1.partsCW.wc = getWC(); 
	pmess->com2.partsCW.sa = pmess->com1.partsCW.sa;
	pmess->com2.partsCW.address = (pmess->com1.partsCW.address + 1) & 0x1F;
	if(pmess->com2.partsCW.address == 0x1F)
		pmess->com2.partsCW.address = 1;			
	
	if(i >= 5) {
		pmess->com2.partsCW.address = pmess->data_count();
		pmess->com2.partsCW.sa = pmess->data[0];
	}
	
	if(i == 2 || i == 4) {
		int temp = pmess->com2.partsCW.address;
		pmess->com2.partsCW.address = pmess->com1.partsCW.address;
		pmess->com1.partsCW.address = temp;
		temp = pmess->com2.partsCW.sa;
		pmess->com2.partsCW.sa = pmess->com1.partsCW.sa;
		pmess->com1.partsCW.sa = temp;
	}
	
	pmess->gapTime = ui.pause->text().toInt();

	///// Формирование outMess
	//outMess = mess;
	//outMess.com1.partsCW.sa = pmess->com1.partsCW.sa;
	//outMess.com2.partsCW.sa = pmess->com2.partsCW.sa;
	//if(outMess.type < 6) {
	//	outMess.com1.partsCW.wc = pmess->data_count();
	//	outMess.com2.partsCW.wc = pmess->data_count();
	//}
	//switch(pmess->type) {
	//		case BC_RT : outMess.com1.partsCW.t_r = 0; break;
	//		case RT_BC : outMess.com1.partsCW.t_r = 1; break;
	//		case RT_RT : outMess.com1.partsCW.t_r = 0 ;
	//					 outMess.com2.partsCW.t_r = 1 ;break;
	//		case BC_RT_BROAD : outMess.com1.partsCW.t_r = 0; break;
	//		case RT_RT_BROAD : outMess.com1.partsCW.t_r = 0 ;
	//					 outMess.com2.partsCW.t_r = 1 ; break;
	//		case MC	: outMess.com1.partsCW.t_r = 0; ; break;
	//		case MC_DATA_TX	 : outMess.com1.partsCW.t_r = 1; ; break;
	//		case MC_DATA_RX : outMess.com1.partsCW.t_r = 0;; break;
	//		case MC_BROAD : outMess.com1.partsCW.t_r = 0; ; break;
	//		case MC_DATA_BROAD : outMess.com1.partsCW.t_r = 0; ;	break;
	//	}		

	//for(size_t n=0; n<pmess->data_count(); n++)
	//	outMess.data[n] = pmess->data[n];

	accept();
}


void ParamsMessage::TitleMess(void)
{
	QString str;
	str = Utilitarian::GetDescriptionOfMessage(pmess, true);
	this->setWindowTitle(str);

}


void ParamsMessage::NormalizeMessage(void)
{
	switch(pmess->type) {
			case BC_RT : 
				/*if(pmess->com1.partsCW.address = 31)
					pmess->com1.partsCW.address = 1;
				if(pmess->com1.partsCW.sa == 0 || pmess->com1.partsCW.sa == 31)
					pmess->com1.partsCW.sa = 1;*/
				pmess->com1.partsCW.t_r = 0; 
				break;
			case RT_BC : 
				/*if(pmess->com1.partsCW.address = 31)
					pmess->com1.partsCW.address = 1;
				if(pmess->com1.partsCW.sa == 0 || pmess->com1.partsCW.sa == 31)
					pmess->com1.partsCW.sa = 1;*/
				pmess->com1.partsCW.t_r = 1; 
				break;
			case RT_RT : 
				/*if(pmess->com1.partsCW.address = 31)
					pmess->com1.partsCW.address = 1;
				if(pmess->com2.partsCW.address = 31)
					pmess->com2.partsCW.address = (pmess->com1.partsCW.address + 1) & 0x1F;
				if(pmess->com1.partsCW.sa == 0 || pmess->com1.partsCW.sa == 31)
					pmess->com1.partsCW.sa = 1;				*/
				pmess->com1.partsCW.t_r = 0 ;
				pmess->com2.partsCW.t_r = 1 ;
				pmess->com2.partsCW.wc = pmess->com1.partsCW.wc;
				break;
			case BC_RT_BROAD : 
				pmess->com1.partsCW.address = 31;
				pmess->com1.partsCW.t_r = 0; 
				break;
			case RT_RT_BROAD : 
				pmess->com1.partsCW.address = 31;
				/*if(pmess->com2.partsCW.address = 31)
					pmess->com2.partsCW.address = 1;*/
				pmess->com1.partsCW.t_r = 0 ;
				pmess->com2.partsCW.t_r = 1 ; 
				pmess->com2.partsCW.wc = pmess->com1.partsCW.wc;
				break;
			case MC	: 
				/*if(pmess->com1.partsCW.sa != 0 && pmess->com1.partsCW.sa != 31)
					pmess->com1.partsCW.sa = 0;*/
				pmess->com1.partsCW.t_r = 0;
				break;
			case MC_DATA_TX	 : 
				/*if(pmess->com1.partsCW.sa != 0 && pmess->com1.partsCW.sa != 31)
					pmess->com1.partsCW.sa = 0;		*/		
				pmess->com1.partsCW.t_r = 1; 
				break;
			case MC_DATA_RX : 
				/*if(pmess->com1.partsCW.sa != 0 && pmess->com1.partsCW.sa != 31)
					pmess->com1.partsCW.sa = 0;	*/			
				pmess->com1.partsCW.t_r = 0;
				break;
			case MC_BROAD : 
				pmess->com1.partsCW.address = 31;
				/*if(pmess->com1.partsCW.sa != 0 && pmess->com1.partsCW.sa != 31)
					pmess->com1.partsCW.sa = 0;	*/			
				pmess->com1.partsCW.t_r = 0;
				break;
			case MC_DATA_BROAD : 
				pmess->com1.partsCW.address = 31;
				/*if(pmess->com1.partsCW.sa != 0 && pmess->com1.partsCW.sa != 31)
					pmess->com1.partsCW.sa = 0;*/
				pmess->com1.partsCW.t_r = 0; 
				break;
		}		
}

void  ParamsMessage::calcCommandWords()
{
	bool cw2_enable = (pmess->type == RT_RT || pmess->type == RT_RT_BROAD);
	QString str = QString("%1").arg(pmess->com1.command, 4, 16, QLatin1Char('0'));
	ui.lineCw1->setText(str);
	if(cw2_enable) {
		ui.lineCw2->setEnabled(true);
		str = QString("%1").arg(pmess->com2.command, 4, 16, QLatin1Char('0'));
		ui.lineCw2->setText(str);
	}
	else {
		ui.lineCw2->setEnabled(false);
		ui.lineCw2->setText("-");
	}

}