#include "datawordswidget.h"
#include "dataset.h"

DataWordsWidget::DataWordsWidget(QWidget *parent)
	: QWidget(parent),
	pMess(NULL)
{
	ui.setupUi(this);

	connect(ui.butChange, SIGNAL(clicked()), this, SLOT(onButChange()));
	connect(ui.box, SIGNAL(activated(int)), this, SLOT(onBox(int)));
	
	QFont fnt("Courier New", 10);
	fnt.setCapitalization(QFont::AllUppercase);
	ui.tableWidget->setFont(fnt);
}

DataWordsWidget::~DataWordsWidget()
{

}

void DataWordsWidget::paintEvent(QPaintEvent* paint)
{
	//dataUpdate();
	QWidget::paintEvent(paint);
}

void DataWordsWidget::onButChange(void)
{
	if(!pMess)
		return;
	DataSet datas(pMess->data, pMess->data_count());
	if(datas.exec() == QDialog::Accepted) {
		dataUpdate();
	}
}

void DataWordsWidget::set(ValidateMess* pvm)
{
	pMess = pvm;
	dataUpdate();
	for(size_t i=0; i<pMess->data_count(); i++)
		def[i] = pMess->data[i];
}

void DataWordsWidget::dataUpdate()
{
	QTableWidgetItem* item;
	int row = 0, column = 0;
	QString str;
	ui.tableWidget->clearContents();

	for(size_t i=0; i<pMess->data_count(); i++) {
		item = new QTableWidgetItem;
		str = QString("%1").arg(pMess->data[i], 4, 16, QLatin1Char('0'));
		item->setText(str);
		ui.tableWidget->setItem(row, column, item);
		row ++;
		if(!(row % 8) && i !=0) {
			column ++; row = 0;
		}
	}

	emit updateDatasSignal();
}

void DataWordsWidget::onBox(int val)
{
	if(!pMess)
		return;
	switch(val) {
	
		case 0:	setDefault();
			break;
		case 1 : fillDatas(0x8000); 
			break;
		case 2 : fillDatas(0x7FFF); 
			break;
		case 3 : fillDatas(0x0000); 
			break;
		case 4 : fillDatas(0xFFFF); 
			break;
		case 5 : fillDatas(0x5555); 
			break;
		case 6 : fillDatas(0xAAAA); 
			break;
		case 7 : fillDatas(0x0001); 
			break;
	}

	dataUpdate();
}

void 
DataWordsWidget::setDefault(void)
{
	for(size_t i=0; i<pMess->data_count(); i++)
		pMess->data[i] = def[i];
}

void  
DataWordsWidget::fillDatas(WORD val)
{
	for(size_t i=0; i<pMess->data_count(); i++)
		pMess->data[i] = val;
}


void 
DataWordsWidget::updateDatasSlot(void)
{
	dataUpdate();
}
