#include "dialtestram.h"
#include "RamTests.h"

DialTestRam::DialTestRam(QWidget *parent, unsigned int maxMemSize)
	: QDialog(parent),
    memSize(maxMemSize)
{
	ui.setupUi(this);
	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onButOk()));
	defaultTune();
    connect(ui.allRam, SIGNAL(toggled(bool)), this, SLOT(onRamAll(bool)));
}

DialTestRam::DialTestRam(QWidget *parent, RamTest* pTst, unsigned int maxMemSize)
: QDialog(parent),
memSize(maxMemSize)
{
    ui.setupUi(this);

    if (pTst)    {
        pTst->getInfo(param);
        ui.editFrom->setText(QString("%1").arg(param.begRam, 4, 16, QLatin1Char('0')));
        ui.editTo->setText(QString("%1").arg(param.endRam, 4, 16, QLatin1Char('0')));

        bool selected = (param.begRam != 0 || param.endRam != maxMemSize - 1);
        ui.allRam->setChecked(!selected);
        ui.selRam->setChecked(selected);
        ui.editTo->setEnabled(selected);
        ui.editFrom->setEnabled(selected);

        ui.blocks->setChecked(param.blockMode);
        ui.cells->setChecked(!param.blockMode);

        switch (param.testType) {
        case TEST_RAM_ADDR_ADDR:
            ui.adrAdr->setChecked(true); break;
        case TEST_RAM_INV_ADDR:
            ui.adrInvAdr->setChecked(true); break;
        case TEST_RAM_CONST:
            ui.constn->setChecked(true); break;
        case TEST_RAM_RUN_1:
            ui.runOne->setChecked(true); break;
        case TEST_RAM_RUN_0:
            ui.runZero->setChecked(true); break;
        case TEST_RAM_CHESS:
            ui.chess->setChecked(true);
        }
    }
    else {
        defaultTune();
    }

    connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onButOk()));
    connect(ui.allRam, SIGNAL(toggled(bool)), this, SLOT(onRamAll(bool)));
}


DialTestRam::~DialTestRam()
{

}

void DialTestRam::get(ramTestParam& to)
{
    to = param;
}

/*
void DialTestRam::paramsToTune()
{

//changeDiapasonRam();

ui.allRam->setChecked(allRam);
//ui.selRam->setChecked(!params.allRam);
QString s = QString("%1").arg(begRam, 4, 16, QLatin1Char('0'));
ui.editFrom->setText(s);
s = QString("%1").arg(endRam, 4, 16, QLatin1Char('0'));
ui.editTo->setText(s);

ui.blocks->setChecked(blockMode);
//ui.cells->setChecked(!blockMode);

switch (testType)
{
case TEST_RAM_ADDR_ADDR:
ui.adrAdr->setChecked(true);
break;
case TEST_RAM_INV_ADDR:
ui.adrInvAdr->setChecked(true);
break;
case TEST_RAM_CONST:
ui.constn->setChecked(true);
break;
case TEST_RAM_RUN_1:
ui.runOne->setChecked(true);
break;
case TEST_RAM_RUN_0:
ui.runZero->setChecked(true);
break;
case TEST_RAM_CHESS:
ui.chess->setChecked(true);
break;
}
}

*/

void DialTestRam::defaultTune()
{
    ui.allRam->setChecked(true);
    ui.editFrom->setText("0000");
    ui.editFrom->setEnabled(false);
    QString s = QString("%1").arg(memSize, 4, 16, QLatin1Char('0'));
    ui.editTo->setText(s);
    ui.editTo->setEnabled(false);

    ui.blocks->setChecked(true);
    // По умолчанию тип теста не задаётся !
}

void DialTestRam::onRamAll(bool on)
{
    ui.editFrom->setEnabled(!on);
    ui.editTo->setEnabled(!on);
}

static bool checkRange(QLineEdit* lineBeg, QLineEdit* lineEnd, unsigned int memSize, unsigned int* beg, unsigned int* end, QString& errDescr)
{
    bool bCheckBeg, bCheckEnd;
    bool bRange = true, bSize = false;

    unsigned int from = lineBeg->text().toInt(&bCheckBeg, 16);
    unsigned int to = lineEnd->text().toInt(&bCheckEnd, 16);


    if (bCheckEnd) {
        bSize = (to <= memSize);
        if (bCheckBeg) {
            bRange = (from<=to);
        }
    }

    QString colorOk = "color: rgb(0, 0, 0)";     // black
    QString colorErr = "color: rgb(255, 0, 0)";  // red

    lineBeg->setStyleSheet(bCheckBeg && bRange ? colorOk : colorErr);
    lineEnd->setStyleSheet(bSize && bRange ? colorOk : colorErr);

    if (!bCheckBeg || !bCheckEnd)
        errDescr = QString("Неверный формат (hex)");
    else if (!bSize)
        errDescr = QString("Выход за пределы памяти");
    else if (!bRange)
        errDescr = QString("Недопустимый диапазон");
    else {
        errDescr = QString();
        *beg = from;
        *end = to;
        return true;
    }

    return false;

}

bool DialTestRam::tuneToParams()
{
    QString errDescr;
    bool bRet = true;

    if (ui.allRam->isChecked())  {
        param.begRam = 0;
        param.endRam = memSize;
    }
    else {
        bRet = checkRange(ui.editFrom, ui.editTo, memSize, &param.begRam, &param.endRam, errDescr);
    }

    param.blockMode = ui.blocks->isChecked();

    if (ui.adrAdr->isChecked()) param.testType = TEST_RAM_ADDR_ADDR;
    else if (ui.adrInvAdr->isChecked()) param.testType = TEST_RAM_INV_ADDR;
    else if (ui.constn->isChecked()) param.testType = TEST_RAM_CONST;
    else if (ui.runOne->isChecked()) param.testType = TEST_RAM_RUN_1;
    else if (ui.runZero->isChecked()) param.testType = TEST_RAM_RUN_0;
    else if (ui.chess->isChecked()) param.testType = TEST_RAM_CHESS;
    else param.testType = TEST_RAM_UNKNOWN;

    if (param.testType == TEST_RAM_UNKNOWN) {
        bRet = false;
        errDescr = QString("Выберите тип данных");
        }

    ui.display->setText(errDescr);

    return bRet;
}
/*
void DialTestRam::changeDiapasonRam(void)
{
	if(ui.allRam->isChecked()) {
		params.begRam = 0;
		params.endRam = maxMemSize - 1;
	}
	else {
		if(params.endRam >= maxMemSize) 
			params.endRam = maxMemSize - 1;
		
		if(params.begRam >= maxMemSize || params.begRam >=params.endRam) 
			params.begRam = 0;
	}

	paramsToTune();
}
*/

void DialTestRam::onButOk(void)
{
	if (tuneToParams())
	accept();
}
