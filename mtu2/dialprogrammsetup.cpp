#include "dialprogrammsetup.h"
#include "includer.h"
#include "qfiledialog.h"

DialProgrammSetup::DialProgrammSetup(FilesOfSerial* fls, QWidget *parent)
	: QDialog(parent),
	pFilesList(fls)
{
	ui.setupUi(this);

	connect(ui.checkOFDAT, SIGNAL(toggled(bool)), this, SLOT(onCheckOFDAT(bool)));
	connect(ui.checkBC, SIGNAL(toggled(bool)), this, SLOT(onCheckBC(bool)));
	connect(ui.checkRT, SIGNAL(toggled(bool)), this, SLOT(onCheckRT(bool)));
	connect(ui.checkMM, SIGNAL(toggled(bool)), this, SLOT(onCheckMM(bool)));
	connect(ui.checkWM, SIGNAL(toggled(bool)), this, SLOT(onCheckWM(bool)));
	connect(ui.checkLog, SIGNAL(toggled(bool)), this, SLOT(onCheckLog(bool)));

	if(fls) {

		ui.checkOFDAT->setChecked(fls->ofdat);
		ui.lineOFDAT->setText(fls->ofdatFile);
		onCheckOFDAT(fls->ofdat);
		ui.checkBC->setChecked(fls->bc);
		ui.lineBC->setText(fls->bcTrace);
		onCheckBC(fls->bc);
		ui.checkRT->setChecked(fls->rt);
		ui.lineRT->setText(fls->rtTrace);
		onCheckRT(fls->rt);
		ui.checkMM->setChecked(fls->mm);
		ui.lineMM->setText(fls->mmTrace);
		onCheckMM(fls->mm);
		ui.checkWM->setChecked(fls->wm);
		ui.lineWM->setText(fls->wmTrace);
		onCheckWM(fls->wm);
		ui.checkLog->setChecked(fls->logFile);
		ui.lineLog->setText(fls->logFileName);
		onCheckLog(fls->logFile);

		ui.butDumpAdd->setChecked(fls->dump);
		ui.butDumpAddOnError->setChecked(fls->dumpOnlyError);
	}

	connect(ui.butBrowseOFDAT, SIGNAL(clicked()), this, SLOT(onBrowseOfdat()));
	connect(ui.butBrowseBC, SIGNAL(clicked()), this, SLOT(onBrowseBC()));
	connect(ui.butBrowseRT, SIGNAL(clicked()), this, SLOT(onBrowseRT()));
	connect(ui.butBrowseMM, SIGNAL(clicked()), this, SLOT(onBrowseMM()));
	connect(ui.butBrowseWM, SIGNAL(clicked()), this, SLOT(onBrowseWM()));
	connect(ui.butBrowseLog, SIGNAL(clicked()), this, SLOT(onBrowseLog()));

	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOk()));

	ui.lineVerProg->setText(QString("%1.%2").arg(VERSION_HIGH).arg(VERSION_LOW, 2, 10, QLatin1Char('0')));
	ui.lineVerLib->setText(QString("%1").arg(getVersion()));
	ui.lineVerQt->setText(QT_VERSION_STR);
}

DialProgrammSetup::~DialProgrammSetup()
{

}

void 
DialProgrammSetup::onBrowseOfdat()
{
	QString file = getFilename("Введите имя общего файла детального анализа теста (ОФДАТ):");
	ui.lineOFDAT->setText(file);	
}

void DialProgrammSetup::onBrowseBC(void)
{
	QString file = getFilename("Введите имя файла трассы КШ:");
	ui.lineBC->setText(file);	
}

void DialProgrammSetup::onBrowseRT(void)
{
	QString file = getFilename("Введите имя файла трассы ОУ:");
	ui.lineRT->setText(file);	
}

void DialProgrammSetup::onBrowseMM(void)
{
	QString file = getFilename("Введите имя файла трассы МС:");
	ui.lineMM->setText(file);	
}

void DialProgrammSetup::onBrowseWM(void)
{
	QString file = getFilename("Введите имя файла трассы СМ:");
	ui.lineWM->setText(file);	
}

void DialProgrammSetup::onBrowseLog(void)
{
	QString file = getFilename("Введите имя файла-журнала событий программы:");
	ui.lineLog->setText(file);	
}


QString 
DialProgrammSetup::getFilename(QString title)
{
	QString fileName = QFileDialog::getSaveFileName(this, title,
                           "",
                           tr("Текстовый (*.txt);;Все (*.*)"));

	return fileName;
}


void DialProgrammSetup::onCheckOFDAT(bool bv)
{
	ui.lineOFDAT->setEnabled(bv);
	ui.butBrowseOFDAT->setEnabled(bv);
}

void DialProgrammSetup::onCheckBC(bool bv)
{
	ui.lineBC->setEnabled(bv);
	ui.butBrowseBC->setEnabled(bv);
}

void DialProgrammSetup::onCheckRT(bool bv)
{
	ui.lineRT->setEnabled(bv);
	ui.butBrowseRT->setEnabled(bv);
}

void DialProgrammSetup::onCheckMM(bool bv)
{
	ui.lineMM->setEnabled(bv);
	ui.butBrowseMM->setEnabled(bv);
}

void DialProgrammSetup::onCheckWM(bool bv)
{
	ui.lineWM->setEnabled(bv);
	ui.butBrowseWM->setEnabled(bv);
}

void DialProgrammSetup::onCheckLog(bool bv)
{
	ui.lineLog->setEnabled(bv);
	ui.butBrowseLog->setEnabled(bv);
}

void DialProgrammSetup::onOk(void)
{
	update();
	if(!pFilesList)
		return;

	if(pFilesList->ofdat = ui.checkOFDAT->isChecked()) {
		pFilesList->ofdatFile = ui.lineOFDAT->text();
	}
	if(pFilesList->bc = ui.checkBC->isChecked()) {
		pFilesList->bcTrace = ui.lineBC->text();
	}
	if(pFilesList->rt = ui.checkRT->isChecked()) {
		pFilesList->rtTrace = ui.lineRT->text();
	}
	if(pFilesList->mm = ui.checkMM->isChecked()) {
		pFilesList->mmTrace = ui.lineMM->text();
	}
	if(pFilesList->wm = ui.checkWM->isChecked()) {
		pFilesList->wmTrace = ui.lineWM->text();
	}
	if(pFilesList->logFile = ui.checkLog->isChecked()) {
		pFilesList->logFileName = ui.lineLog->text();
	}
	pFilesList->dump = ui.butDumpAdd->isChecked();
	pFilesList->dumpOnlyError = ui.butDumpAddOnError->isChecked();

	accept();
}