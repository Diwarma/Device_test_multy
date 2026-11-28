#include "dialbuffrt.h"

DialBuffRT::DialBuffRT(TwoDimensional* gloBuff, QWidget *parent)
	: QDialog(parent),
	gloBuff_(gloBuff)
{
	ui.setupUi(this);

	for(size_t j=0; j<MAX_SA_COUNT; j++)
		for(size_t i=0; i<MAX_DATA_COUNT; i++)
			buffer.set(j, i, gloBuff_->data[j][i]);

	mess.defBcRt();
	((DataWordsWidget*)(ui.widget))->set(&mess);
	((DataWordsWidget*)(ui.widget))->connect((DataWordsWidget*)(ui.widget), SIGNAL(updateDatasSignal()), this, SLOT(ReadDatas()));

	connect(ui.changeAll, SIGNAL(clicked()), this, SLOT(onChangeAll()));
	connect(ui.changeAllDefault, SIGNAL(clicked()), this, SLOT(onDefault()));
	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOk()));
	connect(ui.sa, SIGNAL(currentIndexChanged(int)), this, SLOT(onSaChanged(int)));

	QStringList list;
	for(size_t i=1; i<MAX_SA_COUNT-1; i++)
		list << QString("%1").arg(i);
	ui.sa->addItems(list);

	updateDatas(1);
}

DialBuffRT::~DialBuffRT()
{

}


void DialBuffRT::onChangeAll(void)
{
	for(size_t x=0; x<MAX_DATA_COUNT; x++)
		data[x] = mess.data[x];

	for(size_t j=0; j<MAX_SA_COUNT; j++)
		for(size_t i=0; i<MAX_DATA_COUNT; i++)
			buffer.set(j, i, data[i]);
}

void DialBuffRT::onDefault(void)
{
	buffer.setDefaults();

	int indx = ui.sa->currentIndex();
	if(indx == -1)
		return;
	onSaChanged(indx);
}

void DialBuffRT::onOk(void)
{
	ReadDatas();
	*gloBuff_ = buffer;
	accept();
}

void DialBuffRT::onSaChanged(int index)
{
	updateDatas(index + 1);
}

void DialBuffRT::updateDatas(int sa)
{
	for(size_t i=0; i<MAX_DATA_COUNT; i++)
		mess.data[i] = buffer.data[sa][i];
	((DataWordsWidget*)(ui.widget))->set(&mess);
}

void DialBuffRT::ReadDatas()
{
	update();
	int index = ui.sa->currentIndex();
	if(index == -1)
		return;
	for(size_t i=0; i<MAX_DATA_COUNT; i++)
		buffer.set(index + 1, i, mess.data[i]);	

}