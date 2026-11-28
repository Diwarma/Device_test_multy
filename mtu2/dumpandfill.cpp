#include "dumpandfill.h"
#include "Mode_Idle.h"
#include "qfiledialog.h"
#include <QMessageBox>


DumpAndFill::DumpAndFill(DeviceMDCh* pDev, bool isDump, QWidget *parent) :
    pDev_(pDev),
	isDump_(isDump),
	QDialog(parent)
{
	ui.setupUi(this);
	connect(ui.butSet, SIGNAL(clicked()), this, SLOT(onSet()));

	ui.up->setText(QString("%1").arg(pDev_->memorySize() - 1, 5, 16, QLatin1Char('0')));

	if(isDump_) {
		this->setWindowTitle("Дамп ОЗУ и регистров");
		ui.value_layout->setEnabled(false);
		ui.butSet->setWindowTitle("Сохранить");
		ui.labelValue->setText("Количество колонок:");
		ui.value->setVisible(false);
		ui.labelStep->setVisible(false);
		ui.labelH->setVisible(false);
		ui.step->setVisible(false);
		//

	}
	else {
		this->setWindowTitle("Заполнение ОЗУ");
		ui.columns->setVisible(false);
		//
		connect(ui.value, SIGNAL(textChanged(const QString&)), this, SLOT(onChangeValue()));
	}


	
}


 DumpAndFill::~DumpAndFill()
 {
 }


 void DumpAndFill::onSet(void)
 {
	 unsigned int adr1 = ui.from->text().toUInt(0, 16);
	 unsigned int adr2 = ui.up->text().toUInt(0, 16);
	 unsigned int memMaxSize = pDev_->memorySize();
	 if( adr1 >= memMaxSize) {
		 QMessageBox::warning(this, tr("Ошибка"),
			QString("Поле \"От:\" - выход за пределы ОЗУ.\nМаксимальный размер ОЗУ = 0х%1").arg(memMaxSize, 5, 16, QLatin1Char('0')),
			QMessageBox::Cancel);			
			ui.from->setFocus();
			return;
	 }
	 if( adr2 >= memMaxSize) {
		 QMessageBox::warning(this, tr("Ошибка"),
			QString("Поле \"До:\" - выход за пределы ОЗУ.\nМаксимальный размер ОЗУ = 0х%1").arg(memMaxSize, 5, 16, QLatin1Char('0')),
			QMessageBox::Cancel);			
			ui.up->setFocus();
			return;
	 }

	 short clmn = ui.columns->currentText().toUInt();

	 if(isDump_) {
		QString fileName = QFileDialog::getSaveFileName(this, "Выберите файл для дампа ОЗУ и регистров ..",
                           "", tr("Текстовый (*.txt);;Все (*.*)"));		
		if(fileName.isEmpty()) {
			accept();
		}
		
		QFile file(fileName);
		if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
			accept();
		Mode_Idle mi(pDev_);
		QString saving = QString("Устройство - %1\n").arg(pDev_->deviceName());
		mi.DumpReg(saving);
		mi.DumpRam(saving, adr1, adr2, clmn, "ОЗУ");		
		
		QTextStream arc(&file);
		arc.setCodec("UTF-8");	
		arc << (saving);
		file.close();	
	
	 }
	 else {
		bool ok;
		WORD val = ui.value->text().toUInt(&ok, 16);
		if(!ok) {
			ui.value->setFocus();
			return;
		}
		WORD step =  ui.step->text().toUInt(&ok, 16);
		if(!ok || step > 0xFFFF) {
			ui.step->setFocus();
			return;
		}
		size_t size = (adr2 > adr1) ? (adr2 - adr1) : (adr1 - adr2);
		size ++;
		WORD* pBuff = new WORD[size];
		for (size_t i = 0; i < size; i++) {
			pBuff[i] = val + (step * i);
		}
		pDev_->sc_WriteRamBlock(adr1, size, pBuff);				
	 }

	 accept();
 }


 void 
DumpAndFill::onChangeValue()
 {
	 bool ok;
	 ui.value->text().toUInt(&ok, 16);
	 if(!ok)
		 return;

 }