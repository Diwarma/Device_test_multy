#include "inspector.h"
#include <QScrollBar>
#include <qmessagebox.h>
#include "RamTests.h"
#include "dumpandfill.h"

Inspector::Inspector(DeviceMDCh* pDev, QWidget *parent)
	: QDialog(parent),
	pDevice(pDev),
	swUpdtCell(true),
	currentAddress(0),
	maxRegInt(MAX_INT_REGS),
    pRamTests(NULL),
	stopTimer(false)
{
	ui.setupUi(this);

	pDevice->Selected = true;

	QString str;
	str = QString("%1").arg(Utilitarian::GetDescriptionOfDevice(pDev));
	this->setWindowTitle(str);

    QFont fnt("Courier New", 10);
	fnt.setCapitalization(QFont::AllUppercase);
	ui.table->setFont(fnt);

	if(pDevice->getHandle() == NULL)
		throw ExCh("Inspector", "Передано устройство с нулевым хендлом! ");
	
	maxMemory = pDevice->memorySize(); 
	if(maxMemory == 0)
		throw ExCh("Inspector", "Нулевой размер памяти! ");

	pDevice->addToInspect();

    ui.table->setRowCount(maxMemory / COLUMN_IN_LINE);

	QStringList lst;

	data = new WORD[maxMemory];
	pDevice->sc_ReadRamBlock(0, maxMemory, data);

	size_t j=0;
	for(size_t i=0; i<maxMemory; i++) {
		if((i % COLUMN_IN_LINE) == 0) {
			str = QString("%1 : ").arg(i, 5, 16, QLatin1Char('0'));
			str = str.toUpper();
			lst.push_back(str);
		}
		//
		QTableWidgetItem* item = new QTableWidgetItem();
		item->setText(QString("%1").arg(data[i], 4, 16, QLatin1Char('0')));
		j = i % 8;
        ui.table->setItem(i / 8, j, item);
	}
	ui.table->setVerticalHeaderLabels(lst);

	ui.table->setCurrentItem(ui.table->item(0, 0));

	connect(ui.table->verticalScrollBar(), SIGNAL(sliderReleased()), this, SLOT(selChanged()));
	connect(ui.table->verticalScrollBar(), SIGNAL(valueChanged(int)), this, SLOT(selChanged()));
	connect(ui.butSelect, SIGNAL(clicked()), this, SLOT(goAddr()));
	connect(ui.butFind, SIGNAL(clicked()), this, SLOT(findValue()));
	connect(ui.butCancel, SIGNAL(clicked()), this, SLOT(onClose()));
	connect(ui.butDump, SIGNAL(clicked()), this, SLOT(onDump()));
	connect(ui.butFillRam, SIGNAL(clicked()), this, SLOT(onFillRam()));
	//
	connect(ui.table, SIGNAL(cellClicked(int,int)), this, SLOT(onChangeCurrentCell()));

	updateScreenRectangleRam();

	connect(ui.table, SIGNAL(cellChanged(int,int)), this, SLOT(onChangeCellValue()));	
	connect(ui.tabRegInt, SIGNAL(cellChanged(int,int)), this, SLOT(onChangeRegIntValue(int,int)));	
	connect(ui.tabRegExt, SIGNAL(cellChanged(int,int)), this, SLOT(onChangeRegExtValue(int,int)));	

	pTimer = new QTimer(this);
    connect(pTimer, SIGNAL(timeout()), this, SLOT(actTimer()));
	pTimer->start(1000);
	
	ui.tabRegInt->setRowCount(MAX_INT_REGS);
	ui.tabRegInt->setColumnWidth(0, 40);	
	ui.tabRegInt->setColumnWidth(1, 60);
	ui.tabRegInt->setColumnWidth(2, 320);
	ui.tabRegInt->setColumnWidth(3, 60);
	ui.tabRegInt->setColumnWidth(4, 60);
	ui.tabRegInt->setColumnWidth(5, 50);

	ui.tabRegExt->setRowCount(MAX_EXT_REGS);
	ui.tabRegExt->setColumnWidth(0, 40);	
	ui.tabRegExt->setColumnWidth(1, 60);
	ui.tabRegExt->setColumnWidth(2, 220);
	ui.tabRegExt->setColumnWidth(3, 60);
	ui.tabRegExt->setColumnWidth(4, 200);
	ui.tabRegExt->setColumnWidth(5, 50);

	pDevice->sc_ReadAllRegs();
	size_t line = 0;
	for(size_t i=0; GlRegInter[i].address != -1 ; i++) {
		if(!GlRegInter[i].enable)
			continue;
		
		GlRegInter[i].value = pDevice->sc_GetReg(GlRegInter[i].address);
		QTableWidgetItem* item = new QTableWidgetItem();
		item->setText(QString("%1").arg( GlRegInter[i].address, 2, 10));		
		item->setTextAlignment(Qt::AlignCenter);
		ui.tabRegInt->setItem(line, 0, item);
		item = new QTableWidgetItem();
		item->setText(QString("0x%1").arg( GlRegInter[i].address, 4, 16, QLatin1Char('0')));		
		item->setTextAlignment(Qt::AlignCenter);
		ui.tabRegInt->setItem(line, 1, item);
		item = new QTableWidgetItem();
		item->setText(QString("%1").arg(GlRegInter[i].name));		
		ui.tabRegInt->setItem(line, 2, item);
		item = new QTableWidgetItem();
		item->setText(QString("%1").arg(GlRegInter[i].reduct));		
		ui.tabRegInt->setItem(line, 3, item);
		item = new QTableWidgetItem();
		item->setText(QString("%1").arg(GlRegInter[i].value, 4, 16, QLatin1Char('0')));		
		item->setTextAlignment(Qt::AlignCenter);
		if(!GlRegInter[i].write)
			item->setFlags(Qt::NoItemFlags);
		QFont fnt = item->font(); 
		fnt.setBold(true);
		item->setFont(fnt);
		ui.tabRegInt->setItem(line, 4, item);
		item = new QTableWidgetItem();
		str = GlRegInter[i].write ? "чт/зп" : "чтение";
		item->setText(QString("%1").arg(str));	
		item->setTextAlignment(Qt::AlignCenter);
		ui.tabRegInt->setItem(line, 5, item);
		line ++;
	}
	//ui.table->setVerticalHeaderLabels(lst);
	extRegDecode();
	line = 0;
	for(size_t i=0; GlRegExtern[i].address != -1 ; i++) {
		if(!GlRegExtern[i].enable)
			continue;
		//if() // Защита вывод USB регистров
		GlRegExtern[i].value = pDevice->sc_GetReg(GlRegInter[i].address);
		QTableWidgetItem* item = new QTableWidgetItem();
		item->setText(QString("%1").arg( GlRegExtern[i].address, 2, 10));		
		item->setTextAlignment(Qt::AlignCenter);
		ui.tabRegExt->setItem(line, 0, item);
		item = new QTableWidgetItem();
		item->setText(QString("0x%1").arg( GlRegExtern[i].address, 4, 16, QLatin1Char('0')));		
		item->setTextAlignment(Qt::AlignCenter);
		ui.tabRegExt->setItem(line, 1, item);
		item = new QTableWidgetItem();
		item->setText(QString("%1").arg(GlRegExtern[i].name));		
		ui.tabRegExt->setItem(line, 2, item);
		item = new QTableWidgetItem();
		item->setText(QString("%1").arg(GlRegExtern[i].value, 4, 16, QLatin1Char('0')));		
		item->setTextAlignment(Qt::AlignCenter);
		if(!GlRegExtern[i].write)
			item->setFlags(Qt::NoItemFlags);
		QFont fnt = item->font(); 
		fnt.setBold(true);
		item->setFont(fnt);
		ui.tabRegExt->setItem(line, 3, item);
		item = new QTableWidgetItem();		
		item->setText(GlRegExtern[i].reduct);	
		//item->setTextAlignment(Qt::AlignCenter);
		ui.tabRegExt->setItem(line, 4, item);
		item = new QTableWidgetItem();		
		item->setText(GlRegExtern[i].write ? "чт/зп" : "чтение");	
		item->setTextAlignment(Qt::AlignCenter);
		ui.tabRegExt->setItem(line, 5, item);
		line ++;
	}

    ui.tabWidget->setCurrentIndex(0);

    /// настройка страницы тестов ОЗУ
    pRamTests = new RamTests(pDevice, ui.ramTestTree, ui.ramTestOutput, ui.verticalLayout_2, this);
    if (pRamTests == NULL || !pRamTests->isValid())
        throw ExCh("Inspector", "Ошибка инициализации тестов ОЗУ");

    ui.butStopRamT->setEnabled(false);
    ui.butStartRamT->setEnabled(false);
    ui.butStopRamT->setToolTip("Остановить тесты ОЗУ");
    ui.butStartRamT->setToolTip("Запустить все тесты ОЗУ");
    connect(ui.radioRunAll, SIGNAL(toggled(bool)), this, SLOT(onChooseAll(bool)));
    connect(ui.radioRunSelected, SIGNAL(toggled(bool)), this, SLOT(onChooseSelect(bool)));
    ui.butStartRamT->setToolTip("Запустить все тесты ОЗУ");

    connect(ui.butStartRamT, SIGNAL(clicked()), this, SLOT(onStartRamTest()));
    connect(ui.butStartRamT, SIGNAL(clicked()), pRamTests, SLOT(onStart()));
    connect(ui.butStopRamT, SIGNAL(clicked()), pRamTests, SLOT(onStop()));
    connect(ui.butStopRamT, SIGNAL(clicked()), this, SLOT(onStopButton()));
    connect(pRamTests, SIGNAL(threadFinished()), this, SLOT(onStopRamTest()));
    connect(pRamTests, SIGNAL(numTestChanged(bool)), this, SLOT(enaStartTest(bool)));
    connect(pRamTests, SIGNAL(skipped()), this, SLOT(onStopRamTest()));
    connect(ui.ramTestTree, SIGNAL(itemDoubleClicked(QTableWidgetItem*)), pRamTests, SLOT(onEditTest(QTableWidgetItem*)));
    connect(ui.ramTestTree, SIGNAL(itemClicked(QTableWidgetItem*)), pRamTests, SLOT(selectTest(QTableWidgetItem*)));
}

Inspector::~Inspector()
{
	if(data)
		delete [] data;
    if (pRamTests)
        delete pRamTests;
	pTimer->stop();
	pDevice->Selected = false;
    emit fin();
}


void Inspector::updateScreenRectangleRam()
{
	swUpdtCell = false;
	/// RAM
	// определяем верхнюю и нижнюю строку
	int pos = ui.table->verticalScrollBar()->sliderPosition();
	int step = ui.table->verticalScrollBar()->pageStep() + BUFF_SLOT;
	pos *= COLUMN_IN_LINE;
	int posMax = (pos + step) * COLUMN_IN_LINE;
	QString str;
	str = QString("%1").arg(pos, 5, 16);

	size_t j = 0;
	
	size_t max = (posMax >= maxMemory) ? maxMemory : posMax;
	for(size_t i=pos; i<max; i++) {
		j = i % 8;		
		str = QString("%1").arg(data[i], 4, 16, QLatin1Char('0'));
		str = str.toUpper();
		ui.table->item(i / 8, j)->setText(str);
	}

	swUpdtCell = true;
}

void Inspector::selChanged(void)
{
	updateScreenRectangleRam();
}

void Inspector::goAddr(void)
{
	QString str = ui.addr_2->text();
	unsigned int toAddr = str.toUInt(0, 16);
	if(toAddr >= maxMemory) {
		toAddr = maxMemory - 1;
		str = QString("%1").arg(toAddr, 4, 16, QLatin1Char('0'));
	}
	str = str.toUpper();
	
	goToAddress(toAddr);
}

void Inspector::goToAddress(unsigned int addr)
{
	if(!checkAddress(addr)) 
		return;
	currentAddress = addr;

	int x = addr / 8;
	int y = addr % 8;

	QTableWidgetItem* pI = ui.table->item(x, y);
	if(!pI)
		return;
	
	ui.table->verticalScrollBar()->setSliderPosition(x);
	ui.table->setCurrentItem(pI);

	onChangeCurrentCell();
}


void Inspector::getRamTestStartParam(struct STestRamStartParam& param) const
{
    param.infinite = ui.infinite->isChecked();
    param.rounds = 1;

    if (ui.repeat->isChecked())
        param.rounds = ui.editCount->text().toInt();
    param.allRun = ui.radioRunAll->isChecked();
    param.allPrint = !ui.checkBoxErrOnly->isChecked();
    param.maxErrOut = ui.maxError->currentText().toInt();
}


void Inspector::onChangeCellValue(void)
{
	if(! swUpdtCell)
		return;
	int x = ui.table->currentRow();
	int y = ui.table->currentColumn();
	if(x == -1 || y == -1)
		return ;

	ADDR addr = 8 * x + y;
	currentAddress = addr;
	WORD value; 
	QTableWidgetItem* it = ui.table->item(x, y);
	value = it->text().toUInt(0, 16);
	pDevice->sc_WriteRam(addr, value);
	data[addr] = pDevice->sc_ReadRam(addr);

	updateScreenRectangleRam();

}


void Inspector::onChangeCurrentCell(void)
{
	setFieldsAddrAndPtr(getCurrentAddress());
}


unsigned int 
Inspector::getCurrentAddress()
{
	int x = ui.table->currentRow();
	int y = ui.table->currentColumn();
	if(x == -1 || y == -1)
		return currentAddress;

	unsigned int addr = 8 * x + y;
	return addr;
}


void Inspector::setFieldsAddrAndPtr(unsigned int addr)
{
	bool redPtr = false;

	WORD value = data[addr]; 
	if(value >= maxMemory)
		redPtr = true;

	QString str;
	str = QString("%1").arg(addr, 5, 16, QLatin1Char('0')); 
	ui.addr->setText(str);
	
	str = QString("%1").arg(value, 4, 16, QLatin1Char('0')); 	
	if(!redPtr)
		ui.addr_2->setText(str);
	
	ui.value->setText(str);
}

void Inspector::actTimer()
{
	updateScreens();
}

void Inspector::updateScreens()
{
	// ежесекундное считывание данных и вывод на экран
	//DEVHANDLE hdev = pDevice->getHandle();
	switch(ui.tabWidget->currentIndex()) {
		
		case 0: {   // ОЗУ
			int pos = ui.table->verticalScrollBar()->sliderPosition();
			int step = ui.table->verticalScrollBar()->pageStep() + BUFF_SLOT;

			pos *= COLUMN_IN_LINE;			
			int posMax = (pos + step) * COLUMN_IN_LINE;
			size_t max = (posMax >= maxMemory) ? maxMemory : posMax;
			size_t size = max - pos;
			pDevice->sc_ReadRamBlock(pos, size, &data[pos]);
			updateScreenRectangleRam();
		}; break;

		case 1: {   // Регистры внутренние
			pDevice->sc_ReadAllRegs();
			for (size_t i = 0; i < MAX_INT_REGS; i++) {
				if(GlRegInter[i].enable)
					GlRegInter[i].value = pDevice->sc_GetReg(GlRegInter[i].address);
			}
			updateScreenRectangleIntReg();

		}; break;

		case 2: {    // Регистры внешние
			size_t i=0;
			pDevice->sc_ReadAllRegs();
			while(GlRegExtern[i].address != -1) {
				if(GlRegExtern[i].enable) {
					GlRegExtern[i].value = pDevice->sc_GetReg(GlRegInter[i].address);
				}
				i ++;
			}
			updateScreenRectangleExtReg();			
		}break;

        case 3: {  // Тестирование ОЗУ

        }
	}
}

void Inspector::findValue(void)
{
	update();
	bool up = ui.radioUp->isChecked();

	QString str = ui.value->text();
	unsigned int value = str.toInt(0, 16);
	unsigned int addr = getCurrentAddress();
	
	if(!checkAddress(addr)) 
		addr = currentAddress;

	if(up) {
		for(size_t i=addr-1; i>=0; i--) {
			if(data[i] == value) {
				addr = i;
				goToAddress(addr);
				return;
			}
		}
	}
	else {
		for(size_t i=addr+1; i<maxMemory; i++) {
			if(data[i] == value) {
				addr = i;
				goToAddress(addr);
				return;
			}
		}
	}

	QMessageBox::information(this, "ОЗУ", "Значение не найдено!", QMessageBox::Ok);
}

bool Inspector::checkAddress(unsigned int addr)
{
	if(addr >= maxMemory)
		return false;
	return true;
}

void 
Inspector::extRegDecode(void)
{
	int i = 0;
	int oldAddr = -1;
	pDevice->sc_ReadAllRegs();
	while(GlRegExtern[i].address != -1) {
		GlRegExtern[i].value = pDevice->sc_GetReg(GlRegInter[i].address);
		
		if(oldAddr == GlRegExtern[i].address)
			continue;
		oldAddr = GlRegExtern[i].address;
		switch(GlRegExtern[i].address){

		case AN_EXTERNAL_CONFIG : {
			GlRegExtern[i].reduct = QString("-");
			//bool buff = !! (GlRegExtern[i].value & 1);
			//QString str = buff ? "TRANSP" : "BUFF";
			//str += ", ";
			//if(buff)
			//	str += (GlRegExtern[i].value & 2) ? "16р., " : "8р., ";
		}break;

		case AN_EXTERNAL_RT_ADDRESS:
			GlRegExtern[i].reduct = QString("Адрес ОУ : %1 (чётность %2)").arg(GlRegExtern[i].value & 0x1F).
				arg((GlRegExtern[i].value >> 5) & 1);
			break;

		case AN_EXTERNAL_CDIVIDER: {
			QString f = "?";
			switch(GlRegExtern[i].value & 3) {
			case 0  : f = "16"; break;
			case 1  : f = "12"; break;
			case 2  : f = "24"; break;
			case 3  : f = "48"; break;
			}
			GlRegExtern[i].reduct = QString("Частота %1 Мгц").arg(f);
		}
		break;

		case AN_EXTERNAL_FLOG_ID: {
			QString tmp  = "Стандартные режимы";
			GlRegExtern[i].reduct = tmp;				
		}
		break;

		case AN_EXTERNAL_USB_POWER:
			GlRegExtern[i].reduct = GlRegExtern[i].value ? "Питание от внешнего ИП" : "Питание от USB";				
			break;

		case AN_EXTERNAL_USB_FIRMWARE_VERSION:
			QString s = QString("%1.%2").arg(GlRegExtern[i].value >> 8, 2, 16).
				arg((GlRegExtern[i].value & 0xF), 2, 16, QLatin1Char('0'));
			GlRegExtern[i].reduct = QString("Версия %1").arg(s);
			break;

		}

		i++;
	}
}

void 
Inspector::onChangeRegIntValue(int raw, int col)
{
	if(! swUpdtCell)
		return;

	if(col != 4)
		return;
	QTableWidgetItem* it = ui.tabRegInt->item(raw, 4);
	if(!it)
		return;
	WORD value = it->text().toUInt(0, 16);
	pDevice->sc_WriteReg(GlRegInter[raw].address, value);
	GlRegInter[raw].value = pDevice->sc_ReadReg(GlRegInter[raw].address);

	updateScreenRectangleIntReg();

}


void 
Inspector::onChangeRegExtValue(int raw, int col)
{
	if(! swUpdtCell)
		return;
	if(col != 3)
		return;
	QTableWidgetItem* it = ui.tabRegExt->item(raw, 3);
	if(!it)
		return;
	WORD value = it->text().toUInt(0, 16);
	pDevice->sc_WriteReg(GlRegExtern[raw].address, value);
	GlRegExtern[raw].value = pDevice->sc_ReadReg(GlRegExtern[raw].address);

	updateScreenRectangleExtReg();
}


void Inspector::updateScreenRectangleIntReg()
{
	swUpdtCell = false;
	QString str;
	int x = 0;
	for(size_t i=0; i<MAX_INT_REGS; i++) {
		if(!GlRegInter[i].enable)
			continue;
		str = QString("%1").arg(GlRegInter[i].value, 4, 16, QLatin1Char('0'));
		str = str.toUpper();
		QTableWidgetItem* pI = ui.tabRegInt->item(x, 4);
		if(!pI)
			break;
		pI->setText(str);
		x ++;
	}
	swUpdtCell = true;
}

void Inspector::updateScreenRectangleExtReg()
{
	swUpdtCell = false;
	QString str;	
	extRegDecode();
	int i = 0;
	while(GlRegExtern[i].address != -1) {

		str = QString("%1").arg(GlRegExtern[i].value, 4, 16, QLatin1Char('0'));
		str = str.toUpper();
		QTableWidgetItem* pI = ui.tabRegExt->item(i, 3);
		if(pI) 
			pI->setText(str);
		pI = ui.tabRegExt->item(i, 4);
		if(pI)
			pI->setText(GlRegExtern[i].reduct);
		i ++;
	}
	swUpdtCell = true;
}

void Inspector::onStartRamTest()
{
    blockButtons(true);
}

void Inspector::onStopRamTest()
{
    blockButtons(false);
}

void Inspector::onStopButton()
{
    ui.butStopRamT->setEnabled(false);
}


void Inspector::enaStartTest(bool b)
{
    ui.butStartRamT->setEnabled(b);
}

void Inspector::onChooseSelect(bool b)
{
    if (b)
        ui.butStartRamT->setToolTip("Запустить выбранный тест ОЗУ");
}

void Inspector::onChooseAll(bool b)
{
    if (b)
        ui.butStartRamT->setToolTip("Запустить все тесты ОЗУ");
}

void Inspector::blockButtons(bool inRun)
{
    ui.butStartRamT->setEnabled(!inRun);
    ui.butStopRamT->setEnabled(inRun);
    ui.maxError->setEnabled(!inRun);
    ui.boxCycle->setEnabled(!inRun);
    ui.boxSelect->setEnabled(!inRun);
    ui.butCancel->setEnabled(!inRun);
	ui.tabWidget->setTabEnabled(0, !inRun);
	ui.tabWidget->setTabEnabled(1, !inRun);
	ui.tabWidget->setTabEnabled(2, !inRun);
    pRamTests->blockButtons(inRun);
}

void Inspector::onClose(void)
{
    reject();
}

void Inspector::reject()
{
    if (pRamTests->isRunning())
    {
        QMessageBox::information(this, "Внимание!", "Тесты ОЗУ запущены!\nДля выхода требуется остановить тесты.", QMessageBox::Ok);
        return;
    }

	pDevice->releaseInspect();
	QDialog::reject();
}


void Inspector::onDump(void)
{
	DumpAndFill df(pDevice, true);
	df.exec();
}


void Inspector::onFillRam(void)
{
	DumpAndFill df(pDevice, false);
	df.exec();
}