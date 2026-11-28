#include "dialmessages.h"
#include "includer.h"
#include "paramsmessage.h"
#include "qmessagebox.h"
#include "multy.h"

DialMessages::DialMessages(ValidateMess mess, QWidget *parent)
	: tmpMess(mess),
	QDialog(parent),
	curMess(NULL)
{
	ui.setupUi(this);
	connect(ui.butAdd, SIGNAL(clicked()), this, SLOT(OnButAddN()));
	//connect(ui.butAddN, SIGNAL(clicked()), this, SLOT(OnButAddN()));
	connect(ui.butChange, SIGNAL(clicked()), this, SLOT(OnButChange()));
	connect(ui.butCopy, SIGNAL(clicked()), this, SLOT(OnButCopy()));
	connect(ui.butInsertFromBufferN, SIGNAL(clicked()), this, SLOT(OnButInsertFromBufferN()));
	connect(ui.butInsert, SIGNAL(clicked()), this, SLOT(OnButInsertN()));
	//connect(ui.butInsertN, SIGNAL(clicked()), this, SLOT(OnButInsertN()));
	connect(ui.butDelete, SIGNAL(clicked()), this, SLOT(OnButDelete()));
	connect(ui.butUp, SIGNAL(clicked()), this, SLOT(OnButUp()));
	connect(ui.butDown, SIGNAL(clicked()), this, SLOT(OnButDown()));
	connect(ui.butAll, SIGNAL(clicked()), this, SLOT(OnButDeleteAll()));
	connect(ui.butSetSlots, SIGNAL(clicked()), this, SLOT(OnbutSetSlots()));
	connect(ui.butSetDefault, SIGNAL(clicked()), this, SLOT(OnbutSetDefault()));
	connect(ui.listWidget, SIGNAL(itemDoubleClicked(QListWidgetItem*)), this, SLOT(OnButChange()));
	
}

DialMessages::~DialMessages()
{

}

//void DialMessages::OnButAdd() 
//{
//	if(ui.checkAddN->isChecked())
//		OnButAddN();
//	else {
//		addMessages(1);
//		drawMessagesList();
//	}
//}

void DialMessages::OnButAddN(void)
{
	Multy multy;
	int num = 1;
	if(multy.exec() == QDialog::Accepted)
		num = multy.get();
	if(addMessages(num))
		drawMessagesList();
}

bool DialMessages::addMessages(size_t nums)
{
	if(nums < 0 || nums > 64)
		return false;

	ValidateMess mess = tmpMess;
	//mess.defBcRt();
	ParamsMessage pm(&mess);
	if(pm.exec() != QDialog::Accepted)
		return false;
	//mess = pm.getMessage();

	if(isRamOverflow(&mess, nums)) {
		QMessageBox::critical(this, "Внимание!", "Максимальное количество сообщений в кадре!");
		return false;
	}

	for(size_t i=0; i<nums; i++)
		messArr.add(&mess);

	setOnCurrentPosition(ui.listWidget->count());

	return true;
}

bool 
DialMessages::isRamOverflow(ValidateMess* pMess, size_t nums)
{
	if((messArr.getRtStackSize() + pMess->getNumBlocksInRtStack() * nums) >= MAX_NUM_MESSAGE_IN_FRAME ||
		(messArr.getRtCircleBufferSize() + pMess->getRtCircleBufferSize() * nums) >= RT_CIRCULAR_BUFFER_SIZE ) 
		
		return true;

	return false;
}

bool 
DialMessages::isRamOverflowOnChange(ValidateMess* pMessNew, size_t position)
{
	ValidateMess* pMess = messArr[position];
	size_t minusBlk = pMess->getNumBlocksInRtStack();
	size_t plusBlk = pMessNew->getNumBlocksInRtStack();
	size_t minusCirc = pMess->getRtCircleBufferSize();
	size_t plusCirc =  pMessNew->getRtCircleBufferSize();
	if((messArr.getRtStackSize() - minusBlk + plusBlk) >= MAX_NUM_MESSAGE_IN_FRAME ||
		(messArr.getRtCircleBufferSize() - minusCirc + plusCirc) >= RT_CIRCULAR_BUFFER_SIZE ) 
		
		return true;

	return false;
}

void DialMessages::OnButChange(void)
{
	int pos = ui.listWidget->currentRow();
	if(pos == -1)
		return;

	ValidateMess* pMess = messArr[pos];
	if(!pMess)
		return;

	ParamsMessage dialMess(pMess);
	if(dialMess.exec() == QDialog::Accepted) {
		if(isRamOverflowOnChange(pMess, pos)) {
			QMessageBox::critical(this, "Cообщение не помещается в кадре!", "");
			return;
		}		
	}
	
	drawMessagesList();
	setOnCurrentPosition(pos);
}


void 
DialMessages::OnButCopy(void)
{
	update();
	int currentIndx = ui.listWidget->currentRow();
	curMess = (currentIndx == -1) ? NULL : messArr[currentIndx];
	chngMess = *curMess;
}


void 
DialMessages::OnButInsertFromBufferN(void)
{
	update();
	Multy multy;
	int num;
	if(multy.exec() == QDialog::Accepted)
		num = multy.get();
	int currentIndx = ui.listWidget->currentRow();
	if(insertMessages(num, currentIndx, true)) {
		drawMessagesList();
		setOnCurrentPosition(currentIndx + num - 1);
	}
	setOnCurrentPosition(currentIndx);
}


//void 
//DialMessages::OnButInsert(void)
//{
//	if(ui.checkInsertN->isChecked()) 
//		OnButInsertN();
//	else {
//		int currentIndx = ui.listWidget->currentRow();
//		if(insertMessages(1, currentIndx))
//			drawMessagesList();
//		setOnCurrentPosition(currentIndx);
//	}
//}


void 
DialMessages::OnButInsertN(void)
{
	update();
	Multy multy;
	int num = 1;
	if(multy.exec() == QDialog::Accepted)
		num = multy.get();
	int currentIndx = ui.listWidget->currentRow();
	if(insertMessages(num, currentIndx)) {
		drawMessagesList();
		setOnCurrentPosition(currentIndx + num - 1);
	}
	setOnCurrentPosition(currentIndx);
}


bool 
DialMessages::insertMessages(size_t nums, int position, bool fromBuffer)
{
	if(fromBuffer && curMess == NULL) {
		QMessageBox::critical(this, "", "Сообщение не выбрано!");
		return false;
	}
	if(position == -1 && !fromBuffer)
		return false;

	ValidateMess* pM = fromBuffer ? &chngMess : messArr[position];

	if(!fromBuffer) {
		ParamsMessage dialMess(pM);
		if(dialMess.exec() != QDialog::Accepted) 
			return false;
	}

	if(isRamOverflow(pM, nums)) {
		QMessageBox::critical(this, "", "Переполнение кадра!");
		return false;
	}

	for(size_t i=0; i<nums; i++)
		if(!messArr.insert(pM, position)) {
			QMessageBox::critical(this, "", "Ошибка при вставке сообщения(й)!");
			break;
		}

	return true;
}


void DialMessages::OnButDelete(void)
{
	update();
	int currentIndx = ui.listWidget->currentRow();
	if(currentIndx == -1)
		return;
	messArr.del(currentIndx);
	drawMessagesList();
	setOnCurrentPosition(currentIndx);
}


void DialMessages::drawMessagesList()
{
	ui.listWidget->clear();
	for(size_t i=0; i<messArr.size(); i++) {
		ui.listWidget->addItem(Utilitarian::GetDescriptionOfMessage(messArr[i], true));
	}
	setMessagesCount();
}

void DialMessages::setArray(MessagesArray* pArr){
	if(!pArr)
		return;
	messArr.clear();
	for(size_t i=0; i<pArr->size(); i++)
		messArr.add((*pArr)[i]);

	drawMessagesList();
}

void DialMessages::setAddr(ADDR Addr){

}

void DialMessages::setSubAddr(ADDR SubAddr){

}

void DialMessages::OnButUp(void)
{
	int pos;
	pos = ui.listWidget->currentRow();;
	if(pos < 1)
		return;
	ValidateMess* pt1 = messArr[pos];
	ValidateMess* pt2 = messArr[pos - 1];
	if(pt2) {
		chngMess = *pt1;
		*pt1 = *pt2;
		*pt2 = chngMess;
	}	
	else 
		return;
	
	drawMessagesList();
	setOnCurrentPosition(pos - 1);
}


void DialMessages::OnButDown(void)
{
	int pos;
	pos = ui.listWidget->currentRow();;
	if(pos == -1)
		return;

	ValidateMess* pt1 = messArr[pos];
	ValidateMess* pt2 = messArr[pos + 1];
	if(pt2) {
		chngMess = *pt1;
		*pt1 = *pt2;
		*pt2 = chngMess;
	}	
	else
		return;
	drawMessagesList();
	setOnCurrentPosition(pos + 1);
}


void DialMessages::OnButDeleteAll(void)
{
	messArr.clear();
	drawMessagesList();
}

void DialMessages::OnbutSetSlots(void)
{
	update();
	int slot = ui.slot->text().toInt();
	for(size_t i=0; i<messArr.size(); i++)
		messArr[i]->gapTime = slot;
}

void DialMessages::setMessagesCount()
{
	QString str = QString("%1").arg(messArr.size());
	ui.count->setText(str);
}

void DialMessages::setOnCurrentPosition(int position)
{
	int count = ui.listWidget->count();
	if(ui.listWidget->count() < 1)
		return;
	if(position >= (count - 1))
		position = count - 1;
	ui.listWidget->setCurrentRow(position);
}

void DialMessages::setOnNextPosition(int position)
{
	int count = ui.listWidget->count();
	if(ui.listWidget->count() < 1)
		return;
	position += 1;
	if(position >= (count - 1))
		position = count - 1;
	ui.listWidget->setCurrentRow(position);
}


void DialMessages::OnbutSetDefault(void)
{
	messArr.clear();
	Utilitarian::SetMessagesDefault(messArr);
	drawMessagesList();
}