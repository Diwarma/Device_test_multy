#include "dataset.h"

DataSet::DataSet(WORD* Data, size_t count, QWidget *parent)
	: QDialog(parent),
	pData(Data),
	countMess(count)
{
	ui.setupUi(this);

	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOK()));
	connect(ui.butCancel, SIGNAL(clicked()), this, SLOT(reject()));
	connect(ui.butGreater, SIGNAL(clicked()), this, SLOT(onButGreater()));
	connect(ui.butLower, SIGNAL(clicked()), this, SLOT(onButLower()));
	connect(ui.butRandom, SIGNAL(clicked()), this, SLOT(onButRandom()));
	connect(ui.butOwnValue, SIGNAL(clicked()), this, SLOT(onButOwnValue()));

	if(countMess > 32)
		countMess = 32;

	line[0] = ui.line_01;
	line[1] = ui.line_02;
	line[2] = ui.line_03;
	line[3] = ui.line_04;
	line[4] = ui.line_05;
	line[5] = ui.line_06;
	line[6] = ui.line_07;
	line[7] = ui.line_08;
	line[8] = ui.line_09;
	line[9] = ui.line_010;
	line[10] = ui.line_011;
	line[11] = ui.line_012;
	line[12] = ui.line_013;
	line[13] = ui.line_014;
	line[14] = ui.line_015;
	line[15] = ui.line_016;
	line[16] = ui.line_017;
	line[17] = ui.line_018;
	line[18] = ui.line_019;
	line[19] = ui.line_020;
	line[20] = ui.line_021;
	line[21] = ui.line_022;
	line[22] = ui.line_023;
	line[23] = ui.line_024;
	line[24] = ui.line_025;
	line[25] = ui.line_026;
	line[26] = ui.line_027;
	line[27] = ui.line_028;
	line[28] = ui.line_029;
	line[29] = ui.line_030;
	line[30] = ui.line_031;
	line[31] = ui.line_032;


	for(size_t i=0; i<countMess; i++) {
		tempdata[i] = pData[i];
		connect(line[i], SIGNAL(editingFinished()), this, SLOT(onChangeCell()));
	}

	for(size_t i=countMess; i<MAX_SIZE_WC; i++) 
		line[i]->setEnabled(false);

	DisplayTempData();
}

DataSet::~DataSet()
{

}


void DataSet::onOK() 
{
	update();
	onChangeCell();
	DisplayTempData();

	for(size_t i=0; i<countMess; i++) 
		pData[i] = tempdata[i];
	
	accept();
}

void DataSet::onButGreater() 
{
	update();
	WORD from, step;

	from = ui.from->text().toInt(0, 16);
	step = ui.step->text().toInt();
	
    for (size_t i = 0; i<countMess; i++)
	  tempdata[i] = (WORD)(from + i * step);
	
	DisplayTempData();
}

void DataSet::onButLower() 
{
	update();
	WORD from, step;

	from = ui.from->text().toInt(0, 16);
	step = ui.step->text().toInt();
	
    for (size_t i = 0; i<countMess; i++)
	  tempdata[i] = (WORD)(from - i * step);

	DisplayTempData();	
}

void DataSet::onButRandom() 
{
	update();

    for (size_t i = 0; i<countMess; i++)
	  tempdata[i] = (WORD) rand();

	DisplayTempData();
}

void DataSet::onButOwnValue() 
{
	update();

	WORD from = ui.from->text().toInt(0, 16);
	
	for(size_t i=0; i<countMess; i++)
	  tempdata[i] = (WORD)(from);

	DisplayTempData();	
}


void DataSet::DisplayTempData()
{
	QString str;
	for(size_t i=0; i<countMess; i++) {
		str = QString("%1").arg(tempdata[i], 4, 16, QLatin1Char('0'));
		line[i]->setText(str);
	}

	update();
}


void DataSet::onChangeCell(void)
{
	update();
	for(size_t i=0; i<countMess; i++) {
		tempdata[i] = line[i]->text().toInt(0, 16);
	}
}