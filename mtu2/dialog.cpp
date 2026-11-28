#include "dialog.h"
#include "ui_dialog.h"
#include "initialization.h"
#include <qmessagebox.h>
#include "setupdialog.h"
#include "dialparamscircle.h"
#include "qfiledialog.h"
#include "qprocess.h"

#include "Testing.h"
#include "qthread.h"
#include "Rounding.h"
#include "Transmitter.h"
#include "qdebug.h"
//#include "dialtestram.h"
#include "dialprogrammsetup.h"
#include "dialtransmtsetup.h"
#include "dialselectdevice.h"
#include "inspector.h"
//#include "RamTests.h"
#include "viewer.h"
#include "TaskSerialize.h"
#include "helpout.h"

//#include "Mode.h"
#include "ConfigUIRT.h"
#include "ConfigUIBC.h"
#include "ConfigUIBM.h"

Dialog::Dialog(QApplication* app, QWidget *parent) :
    QDialog(parent),
	pApp(app),
    ui(new Ui::Dialog),
	comboboxTestSelect(1),
    inspectors(0),
	stopTesting(true),
	pictTest1(":/res/ValidCommand.ico"),
	ledGray(":/res/bmp00001.bmp"),
	ledGreen(":/res/bmp00002.bmp")
{
    ui->setupUi(this);

	connect(ui->butParameters, SIGNAL(clicked()), this, SLOT(onParameters()));
	connect(ui->butStart, SIGNAL(clicked()), this, SLOT(onStart()));
	connect(ui->butConfigLoad, SIGNAL(clicked()), this, SLOT(onLoad()));
	connect(ui->butConfigSave, SIGNAL(clicked()), this, SLOT(onSave()));
	connect(ui->butStop, SIGNAL(clicked()), this, SLOT(onButStop()));
	connect(ui->comboBox, SIGNAL(currentIndexChanged(int)), this, SLOT(onChangeTest()));
	connect(ui->butProgrammSetup, SIGNAL(clicked()), this, SLOT(onButProgrammSetup()));
	connect(ui->butInspect, SIGNAL(clicked()), this, SLOT(inspected()));
	connect(ui->butRepCurrent, SIGNAL(clicked()), this, SLOT(viewerCurr()));
	connect(ui->butDisplayClear, SIGNAL(clicked()), this, SLOT(displayClear()));
	connect(ui->butDisplaySave, SIGNAL(clicked()), this, SLOT(displaySave()));
	connect(ui->butHelp, SIGNAL(clicked()), this, SLOT(onHelp()));

	connect(ui->ButConfigRT, SIGNAL(clicked()), this, SLOT(onButConfigRt()));
	connect(ui->ButConfigBC, SIGNAL(clicked()), this, SLOT(onButConfigBC()));
	connect(ui->ButConfigBM, SIGNAL(clicked()), this, SLOT(onButConfigBM()));

	//connect(ui->butUpdate, SIGNAL(clicked()), this, SLOT(on_butSelectDevice_clicked()));
	
	//if(Startup()) 
	if (DeviceManager::self()->initLib())
		PrintWarn("Совместимые устройства не найдены ..."); 

	// инициализация структур данных буфера передачи ОУ
	TwoDimensional* ptd = Glo::my()->dataRtBuffer();
	for(size_t j=0; j<MAX_SA_COUNT; j++)
		for(size_t i=0; i<MAX_DATA_COUNT; i++)
			ptd->data[j][i] =  0xed00 | (i + j); // 0xED - от Etalon's Device

	LedRoleUpdate();
	StructTests sts;
	for(size_t i=0; i<sts.tsts.size(); i++) {
		QString str = QString("%1.  %2").arg(i + 1).arg(sts.tsts[i].name);
		ui->comboBox->insertItem(i, sts.tsts[i].pict, str, QVariant(static_cast<int>(i + 1)));
	}
	ui->comboBox->setCurrentIndex(0);
	comboboxTestSelect = ui->comboBox->itemData(0).toInt();

	this->setWindowTitle(this->windowTitle() + QString(" Версия %1.%2-Demo").arg(VERSION_HIGH).arg(VERSION_LOW,2,10,QLatin1Char('0')));

	pTimer = new QTimer();
    connect(pTimer, SIGNAL(timeout()), this, SLOT(actTimer()));
	pTimer->start(MAIN_TIMER_TIMEOUT);

	Initial = new Initialization(ui);
	connect(Initial, SIGNAL(checkBut()), this, SLOT(checkDeviceAndUpdateButtons()));
}

Dialog::~Dialog()
{
	delete ui;
	delete Initial;
	DeviceManager::self()->closeLib();
	pTimer->stop();
}

void Dialog::actTimer()
{
	for(size_t i=0; i<StrQueue.size(); i++) 
		ListAddString(StrQueue[i].str, StrQueue[i].err);
	StrQueue.clear();
}

void Dialog::onWrite(QString str, bool err)
{
	SQ sq;
	sq.err = err;
	sq.str = str;
	StrQueue.push_back(sq);
}

void Dialog::onChangeTest()
{
	int pos = ui->comboBox->currentIndex();
	if(pos == -1)
		return;
	comboboxTestSelect = ui->comboBox->itemData(pos).toInt();
	LockButtonsAndFields();
}

void Dialog::on_butSelectDevice_clicked()
{
 //   Initialization pini; // = new Initialization();
	//if(pini.exec() != QDialog::Accepted) {
	//	LedRoleUpdate();
	//	return;
	//}
	//checkDeviceAndUpdateButtons();
}


void Dialog::checkDeviceAndUpdateButtons()
{
	checkDevice();
	LockButtonsAndFields();
    ListAddString(LINE_DASH);
    PrintDevice();
}


void Dialog::onParameters()
{
	update();

	switch(comboboxTestSelect) {
		case 1 : BaseTestsParamsDialog(); 
			break;
		case 2 : CircleParamsDialog(); 
			break;
		case 3 : TransmiterParamsDialog();
			break;
	//	case 4 : RamTestDialog();
	//		break;
	}
}


void Dialog::BaseTestsParamsDialog()
{	
	LockButtonsAndFields();

	SetupDialog	sd;
	sd.Initial(*Glo::my()->getTune());

	if(sd.exec() == QDialog::Accepted) 
		*Glo::my()->getTune() = sd.tune();

}

void Dialog::CircleParamsDialog() 
{
	ValidateMess* pMess = (*Glo::my()->getMessForLooping())[0];
	ValidateMess messFL;
	if(pMess)
		messFL = *pMess;
	else {
		messFL.type = BC_RT_BROAD;
		messFL.com1.partsCW.wc = 32;
	}
	
	circle_params* pLP = Glo::my()->getCircleParams();
	DialParamsCircle pcm(&messFL, pLP);
	if(pcm.exec() != QDialog::Accepted) 
		return;

	messFL = pcm.getMessage();
	
	// записываем обратно в Glo
	Glo::my()->getMessForLooping()->clear();
	if(pLP->channel == ECHANNEL_AB) {
		messFL.channel = CUR_CH_A;
		Glo::my()->getMessForLooping()->add(&messFL);
		messFL.channel = CUR_CH_B;
		Glo::my()->getMessForLooping()->add(&messFL);
	}
	else {
		messFL.channel = (pLP->channel == ECHANNEL_B) ? CUR_CH_B : CUR_CH_A;;
		Glo::my()->getMessForLooping()->add(&messFL);
	} 
}

void Dialog::TransmiterParamsDialog()
{
	DialTransmtSetup sd(Glo::my()->getArrayTT(), *Glo::my()->getTuneTT());

	if(sd.exec() == QDialog::Accepted) {
		*Glo::my()->getTuneTT() = *sd.getTune();
	}
}

/*
void Dialog::RamTestDialog(void)
{
	
	DialTestRam dial;
	dial.params = ramParams;
	if( dial.exec() != QDialog::Accepted)
		return;
	ramParams = dial.params;
}
*/

void Dialog::onStart()
{
	update();	
	if(!RolesCorrespondingForTest()) {
		PrintWarn("Неверно сконфигурированы устройства!"); 
		return;
	}

	if(!stopTesting) {
		PrintWarn("Тестирование ещё в процессе ...");
		return;
	}

	thread = new QThread();
	QString descTest;
	
	switch(comboboxTestSelect) {
		case 1: 
			pWorkThr = new Testing(this);			
			descTest = DESCRIPTION_TEST_BASE;
			break;
		case 2: 
			pWorkThr = new Rounding(this);
		//	PrepareArrayForCircleTest();
			descTest = DESCRIPTION_TEST_CIRCULAR;
			break;
		case 3: 
			pWorkThr = new Transmitter(this); 
			descTest = DESCRIPTION_TEST_TRANSMITER;
			break;
	}	
	pWorkThr->moveToThread(thread);
	qDebug() << connect(pWorkThr, SIGNAL(error(QString)), this, SLOT(errorString(QString)));
	qDebug() << connect(thread, SIGNAL(started()), pWorkThr, SLOT(process()));
	qDebug() << connect(pWorkThr, SIGNAL(finished()), thread, SLOT(quit()));
	qDebug() << connect(pWorkThr, SIGNAL(finished()), pWorkThr, SLOT(deleteLater()));
	qDebug() << connect(pWorkThr, SIGNAL(finished()), this, SLOT(onStopThread()));
	qDebug() << connect(pWorkThr, SIGNAL(write(QString, bool)), this, SLOT(onWrite(QString, bool)));
	qDebug() << connect(this, SIGNAL(stopThread()), pWorkThr, SLOT(onStop()), Qt::QueuedConnection);
	thread->start();

	ListAddString(LINE_DASH);
	if(comboboxTestSelect == 1) {
		PrintSetup(*Glo::my()->getTune());
		//ListAddString(LINE_DASH);
	}
	ListAddString("*** Запуск теста : " + descTest);

	stopTesting = false;

	LockButtonsAndFields();
}

void Dialog::onStopThread()
{
	stopTesting = true;

	while(!thread->isFinished()){		
		thread->quit();
		QThread::msleep(1000);
		if(!thread->isFinished()) {
			ListAddString("Ошибка : рабочий поток не отвечает ...");		
			break;
		}
	}
	delete thread;
	LockButtonsAndFields();
}


void Dialog::LockButtonsAndFields()
{
    ui->butStart->setEnabled(RolesCorrespondingForTest() && stopTesting);
	
	ui->butStop->setEnabled(!stopTesting);
	ui->butParameters->setEnabled(stopTesting);
	ui->butConfigSave->setEnabled(stopTesting);

	ui->butUpdate->setEnabled(stopTesting);
	ui->butInspect->setEnabled(stopTesting);
	ui->butReset->setEnabled(stopTesting);
	ui->butRoles->setEnabled(stopTesting);
	ui->butProgrammSetup->setEnabled(stopTesting);
	ui->ButConfigBC->setEnabled(stopTesting);
	ui->ButConfigBM->setEnabled(stopTesting);
	ui->ButConfigRT->setEnabled(stopTesting);
	ui->butConfigLoad->setEnabled(stopTesting);
	ui->comboBox->setEnabled(stopTesting);
	ui->tableWidget->setEnabled(stopTesting);


	LedRoleUpdate();
}

void Dialog::onCloseInsp()
{
    inspectors--;
    //ui->butSelectDevice->setEnabled(stopTesting && inspectors == 0);
}

bool Dialog::RolesCorrespondingForTest()
{
	bool retVal = false;
	update();

	switch(comboboxTestSelect) {
	case 1:
	case 3:
		return Glo::my()->getEtalon()->isOpen() && Glo::my()->getTarget()->isOpen();
	case 2:
		return Glo::my()->getTarget()->isOpen();
	//case 4: //RAM tests
		//return (Glo::my()->getEtalon()->isOpen() || Glo::my()->getTarget()->isOpen() || Glo::my()->getEtalon2()->isOpen());
	}
	return retVal;
}

void Dialog::ListAddString(QString str, bool error)
{
	if(error)
		ui->listWidget->append("<p style='color: red;'>" + str + "</p>");
	else
		ui->listWidget->append("<p>" + str + "</p>");


	//Log::getLog()->rec(str.toStdString());
}

void Dialog::PrintDevice()
{
  QString str;
//  ListAddString("--------------------------------------------------------------------------------");
  ListAddString("* Выбранные устройства:");
  INI_TUNE trg = Glo::my()->getTarget()->getParametersDevice();
  INI_TUNE etl = Glo::my()->getEtalon()->getParametersDevice();
  if(Glo::my()->getTarget()->isOpen()) 
		ListAddString(FormStringDevice(Glo::my()->getTarget()));
  if( Glo::my()->getEtalon()->isOpen())
		ListAddString(FormStringDevice(Glo::my()->getEtalon()));
  if( Glo::my()->getEtalon2()->isOpen())
		ListAddString(FormStringDevice(Glo::my()->getEtalon2()));
}

QString Dialog::FormStringDevice(DeviceMDCh* pDev)
{
	QString str;
	INI_TUNE tune = pDev->getParametersDevice();
	str = QString("[%1] %2 - %3, ОЗУ: %4, F= %5МГц,  Кэш: %6%7 ")
			.arg(tune.devParams.slot)
			.arg((pDev->getRole()==ROLE_TD)?"ЦУ":((pDev->getRole()==ROLE_ETALON)?"ЭУ":((pDev->getRole()==ROLE_ETALON_2)?"ЭУ2":"???")))
			.arg(tune.nameDevice)
			//.arg(Utilitarian::GetDescriptionOfTypeDevice(tune.devParams.typeDevice))
			.arg((tune.devParams.mem == MEM_INTERNAL) ? "внутр." : "внешн.")
			.arg((tune.devParams.freq == CLOCK_16MHz) ? "16" : "12")
			.arg(tune.devParams.cashOn ? "вкл." : "откл.")
			.arg(tune.devParams.usbPwrExtern ? ", Пит. от ИП" : ", Пит. от USB");
	
	return str;
}

void Dialog::PrintWarn(QString str, bool onDisplay)
{
	if(onDisplay)
		ListAddString(str);
	else
		QMessageBox::warning(this, "Внимание!", str, QMessageBox::Ok);
}

void Dialog::LedRoleUpdate()
{
	ui->workIndicator->setPixmap(stopTesting ? ledGray : ledGreen);

}

void Dialog::FlashLED(DeviceMDCh* device, QLabel* roleLed)
{
	roleLed->setPixmap(device->isOpen() ? ledGreen : ledGray);
}

void Dialog::PrintSetup(tun_struct& tune)
{
  QString str, dop, dop2;
//  ListAddString("--------------------------------------------------------------------------------");
	tun_struct tuning = tune;
	ListAddString("** Установки:");
	str = QString("Режимы ЦУ: %1.  ").arg(GetModeStr(tuning.mode));
	ListAddString(str);
	dop = QString("Адрес: %1; Каналы: %2%3%4; ")
		.arg(tuning.address)
		.arg((tuning.channel & ECHANNEL_A)? "A":"")
		.arg((tuning.channel == ECHANNEL_AB)? " и ":"",(tuning.channel & ECHANNEL_B)? "Б":"");
	str = dop;
	if(tuning.rt.diapason)
		dop = QString(" - %1").arg(tuning.rt.sa2);
	else
		dop = "";
	dop2 = QString("Подадрес(а): %1 %2. ").arg(tuning.rt.sa1).arg(dop);
	dop = QString("Расширенный режим: %1.").arg(tuning.exParams.mode_extended ? "включен" : "отключен");
	ListAddString(str + dop2 + dop);
	str = QString("КШ : %1%2").arg(tuning.bc.on? "on-line": "")
							.arg(tuning.bc.off? (tuning.bc.on?" и off-line":" off-line") : "");
	ListAddString(str);			
	str = QString("МС фильтр: %1").arg((tuning.exParams.mode_extended && !tuning.off_filter) ? "включен" : "отключен");
	ListAddString(str);
	str = QString("Число сообщений в наборе : %1.").arg(Glo::my()->count());
	ListAddString(str);
  //ListAddString("--------------------------------------------------------------------------------");
}

QString  Dialog::GetModeStr(int mode)
{
  QString  str;
  if(mode & MODE_BC) str += "КШ";
  if(mode & MODE_RT) 
	{if(str != "") str +=", "; 
	str += "ОУ";}
  //if(mode & MODE_RT2)
  //	{if(str != "") str +=", "; 
  //	str += "ОУ-2";}
  if(mode & MODE_MW)
  	{if(str != "") str +=", "; 
  	str += "СМ (слв.)";}
  if(mode & MODE_MM)
	{if(str != "") str +=", ";  
	str += "MС (сбщ.)";}
 
  str.remove(str.length(), 1);

  return str;
}

void Dialog::onLoad()
{
	onSerialization(false);
	checkDeviceAndUpdateButtons();
}

void Dialog::onSave()
{
	onSerialization(true);
}

void Dialog::onSerialization(bool write)
{
	QFileDialog dial(this);
	dial.setAcceptMode(write ? QFileDialog::AcceptSave : QFileDialog::AcceptOpen);
	QStringList filters;
	filters << "Файлы конфигурации (*.multycfg)"
            << "Все файлы (*)";
	dial.setNameFilters(filters);
	if(dial.exec() != QDialog::Accepted) 		
		return;

	QString filename = dial.selectedFiles().first();

	bool res = false;
	TaskSerialize task;
	QString se;
	if(write) {
		changeGlo(false);
		res = task.SaveTask(filename, fcs_, se);		
	}
	else {		
		res = task.LoadTask(filename, fcs_, se);
		if(res)
			res = changeGlo();
	}

	if(!res) {
		QString esg = QString("Ошибка %1 : %2").arg(write?"сохранения":"загрузки").arg(se);
		ListAddString(esg, true);
	}

	QString str = QString("Файл конфигурации %1 - %2 %3 (%4)!").arg(filename)
		.arg(res ? "" : "не").arg(write ? "сохранён" : "загружен")
		.arg(res ? task.error : "");

	ListAddString(str, !res);
}

void Dialog::onButStop()
{
	if(pWorkThr == NULL)
		return;
	pWorkThr->stopped = true;
}

void Dialog::onButProgrammSetup()
{
	DialProgrammSetup dial(Glo::my()->getFiles());
	dial.exec();
}

DeviceMDCh* Dialog::selectDev(){

	DialSelectDevice dsd;
	if (dsd.count){
		if (dsd.exec() != QDialog::Accepted)
			return nullptr;
	}

	DeviceMDCh* pDev = Glo::my()->getDeviceOnRole(dsd.getRole());
	if (!pDev)
		QMessageBox::warning(this, "Ошибка конфигурации!", "Устройство не выбрано!");

	return pDev;
}

void Dialog::inspected(){
	DeviceMDCh* pDev = selectDev();
	if (!pDev)
		return;

    Inspector* pInsp = new Inspector(pDev, this);
	pInsp->setModal(false);
	pInsp->setAttribute(Qt::WA_DeleteOnClose);
    connect(pInsp, SIGNAL(fin()), this, SLOT(onCloseInsp()));
    inspectors++;
	pInsp->show();
}

void Dialog::onButConfigRt(){

	DeviceMDCh* pDev = selectDev();
	if (!pDev)
		return;

	ConfigUIRT* rt = new ConfigUIRT(pDev, this);
	rt->setModal(false);
	rt->setWindowFlags(windowFlags() | Qt::Window);
	rt->setAttribute(Qt::WA_DeleteOnClose);
	rt->show();
}

void Dialog::onButConfigBC(){

	DeviceMDCh* pDev = selectDev();
	if (!pDev)
		return;

	ConfigUIBC* bc = new ConfigUIBC(pDev, this);
	bc->setModal(false);
	bc->setWindowFlags(windowFlags() | Qt::Window);
	bc->setAttribute(Qt::WA_DeleteOnClose);
	bc->show();
}

void Dialog::onButConfigBM(){

	DeviceMDCh* pDev = selectDev();
	if (!pDev)
		return;

	ConfigUIBM* bm = new ConfigUIBM(pDev, this);
	bm->setModal(false);
	bm->setWindowFlags(windowFlags() | Qt::Window);
	bm->setAttribute(Qt::WA_DeleteOnClose);
	bm->show();
}

void Dialog::viewer(QString filename)
{
	try{
	Viewer* pv = new Viewer(filename);
	//pv->setModal(false);
	//pv->setAttribute(Qt::WA_DeleteOnClose);	
	//pv->show();	
	//pv->openAndView();
	pv->exec();
	}
	catch(ExCh e){
		ListAddString(e.out().c_str(), true);
	}
}

void Dialog::viewerCurr(void)
{
	QString l = Glo::my()->getFiles()->ofdatFile;
	QFileInfo fi(l);
	l = fi.absolutePath();
	l = QDir::toNativeSeparators(l);
	QProcess::startDetached("explorer " + l);
}


bool 
Dialog::changeGlo(bool toGlo)
{
	if(toGlo) { // загрузка

		// проверяем соответствие устройств в наличии с загруженными
		if(!checkDevice()) {
			// Запрашиваем, надо ли загружать оставшуюся часть файла конфигурации
			if(QMessageBox::warning(this, tr("Внимание!"),	"Конфигурация устройств не соответствует загружаемой!\nУстройства не сконфигурированы!\nПродолжить загрузку других параметров? ", QMessageBox::Yes | QMessageBox::No) != QMessageBox::Yes)
				return false;
		}
		// Загрузка файлов
		*Glo::my()->getFiles() = fcs_.tests.files;		
		// Установка теста
		ui->comboBox->setCurrentIndex(fcs_.tests.sel);

		// Загрузка настроек 3-х типов тестов
		(*Glo::my()->getTune()) = fcs_.tests.base.tune;
		*Glo::my()->getCircleParams() = fcs_.tests.round.tune;
		*Glo::my()->getTuneTT() = fcs_.tests.transm.tune;

		// Загрузка 3-х матриц сообщений
		Glo::my()->getArray()->clear();
		Glo::my()->getArray()->copy(&fcs_.tests.base.arr);
		Glo::my()->dataRtBuffer()->copy(&fcs_.tests.base.trmBuffDatas);
		
		Glo::my()->getMessForLooping()->clear();
		Glo::my()->getMessForLooping()->copy(&fcs_.tests.round.arr);

		Glo::my()->getArrayTT()->clear();
		Glo::my()->getArrayTT()->copy(&fcs_.tests.transm.arr);

	}
	else { // сохранение
		DeviceMDCh* dev = Glo::my()->getTarget();
		if(dev->isOpen()) {
			fcs_.target.present = true;
			fcs_.target.devParams = dev->getParametersDevice().devParams;
		}
		else
			fcs_.target.present = false;

		dev = Glo::my()->getEtalon();
		if(dev->isOpen()) {
			fcs_.etalon.present = true;
			fcs_.etalon.devParams = dev->getParametersDevice().devParams;
		}
		else
			fcs_.etalon.present = false;

		dev = Glo::my()->getEtalon2();
		if(dev->isOpen()) {
			fcs_.etalon2.present = true;
			fcs_.etalon2.devParams = dev->getParametersDevice().devParams;
		}
		else
			fcs_.etalon2.present = false;

		int indx =  ui->comboBox->currentIndex();
		fcs_.tests.sel = (TEST_SELECT) ((indx != -1) ? indx : 0);

		fcs_.tests.base.tune = *Glo::my()->getTune();
		fcs_.tests.base.trmBuffDatas.copy(Glo::my()->dataRtBuffer());
		fcs_.tests.base.arr.copy(Glo::my()->getArray());

		fcs_.tests.round.tune = *Glo::my()->getCircleParams();
		fcs_.tests.round.arr.copy(Glo::my()->getMessForLooping());

		fcs_.tests.transm.tune = *Glo::my()->getTuneTT();
	}

	return true;
}


bool 
Dialog::checkDevice()
{
	bool retVal = true;
	if(fcs_.target.present) {
		if(! Glo::my()->assignDevice(&fcs_.target.devParams, ROLE_TD)) {
			ListAddString("ЦУ: не найдено соответствие ..");
			return false;
		}
	}
	if(fcs_.etalon.present) {
		if(! Glo::my()->assignDevice(&fcs_.etalon.devParams, ROLE_ETALON)) {
			ListAddString("ЭУ: не найдено соответствие ..");
			return false;
		}
	}
	if(fcs_.etalon2.present) {
		if(! Glo::my()->assignDevice(&fcs_.etalon2.devParams, ROLE_ETALON_2)) {
			ListAddString("ЭУ-2: не найдено соответствие ..");
			return false;
		}
	}

	return retVal;
}


StructTests::StructTests()
{
	tsts.push_back(StructTest(DESCRIPTION_TEST_BASE, QIcon(":/base_control")));
	tsts.push_back(StructTest(DESCRIPTION_TEST_CIRCULAR,  QIcon(":/arrow_rotate")));
	tsts.push_back(StructTest(DESCRIPTION_TEST_TRANSMITER,  QIcon(":/transmitter")));
	//tsts.push_back(StructTest(DESCRIPTION_TEST_RAM,  QIcon(":/hardware")));
}


void Dialog::displayClear(void)
{
	ui->listWidget->clear();
}

void Dialog::displaySave(void)
{
	QString filename = QFileDialog::getSaveFileName();
	if(filename.isEmpty())
		return;
	QFile* file = new QFile(filename); 
    if (!file->open(QIODevice::WriteOnly | QIODevice::Text)) {        
		ListAddString(QString("Файл вывода \"%1\" не сохранён!").arg(filename), true);
		return;
    }
	QTextStream out(file);
	out.setCodec("UTF-8");

	out << ui->listWidget->toPlainText();

	file->close();
	ListAddString(QString("Файл вывода \"%1\" сохранён!").arg(filename));
}

void Dialog::onHelp(void)
{
	HelpOut help;
	help.setFile(Glo::my()->getFiles()->helpFile);
	help.exec();
}