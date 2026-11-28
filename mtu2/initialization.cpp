#include "initialization.h"
#include "ui_initialization.h"
#include "dialinitune.h"
#include "inspector.h"
#include "ui_dialog.h"

Initialization::Initialization(Ui::Dialog *dui, QWidget *parent) :
    QDialog(parent),
    tuneChanged(false),
	ui(dui)
{
	ui->tableWidget->setColumnCount(11);

    ui->tableWidget->setColumnWidth(0, 30);
    ui->tableWidget->setColumnWidth(1, 60);
    ui->tableWidget->setColumnWidth(2, 80);
    ui->tableWidget->setColumnWidth(3, 80);
    ui->tableWidget->setColumnWidth(4, 110);
    ui->tableWidget->setColumnWidth(5, 90);
    ui->tableWidget->setColumnWidth(6, 50);
    ui->tableWidget->setColumnWidth(7, 70);
    ui->tableWidget->setColumnWidth(8, 60);
    ui->tableWidget->setColumnWidth(9, 55);
    ui->tableWidget->setColumnWidth(10, 50);

	connect(ui->butUpdate, SIGNAL(clicked(void)), this, SLOT(updateDevices(void)));
    connect(ui->butReset, SIGNAL(clicked()), this, SLOT(resetDevices()));
	connect(ui->tableWidget, SIGNAL(doubleClicked(QModelIndex)), this, SLOT(doubleClickTable()));
	connect(ui->butRoles, SIGNAL(clicked()), this, SLOT(on_butRoles_clicked()));

	ui->tableWidget->setRowCount(DevicesInitialization());
    Roles(true);
    onDisplay();

//    ui->butReset->setEnabled(stopTesting);
}

Initialization::~Initialization()
{
}

void Initialization::updateDevices()
{
	Glo::my()->getTarget()->ClearContext();
	Glo::my()->getEtalon()->ClearContext();
	Glo::my()->getEtalon2()->ClearContext();

	DeviceManager::self()->closeLib();
	DeviceManager::self()->initLib();
	ui->tableWidget->clearContents();
    ui->tableWidget->setRowCount(DevicesInitialization());

    onDisplay();
    tuneChanged = true;
}


void Initialization::resetDevices()
{
	Glo::my()->getTarget()->ClearContext();
	Glo::my()->getEtalon()->ClearContext();
	Glo::my()->getEtalon2()->ClearContext();

    for (unsigned i = 0; i<devices.size(); i++) {
        Utilitarian::GetDeviceInfoExParams(i, devices[i]);
        devices[i].reset();
    }

    updateDisplay();
    tuneChanged = true;
    //    ListAddString("<!> Сброс устройств и их настроек ...");
}

int Initialization::DevicesInitialization(void)
{
	int kol;
	ERR_CODE er = DeviceManager::self()->getNumDevice(kol);
	if (er)
		throw "DevicesInitialization: Ошибка getNumDevice !!!";

    devices.clear();

    for(int i=0; i<kol; i++) {

        INI_TUNE tdev;
        Utilitarian::GetDeviceInfoExParams(i, tdev);
        tdev.devParams.role = ROLE_NONE;
        devices.push_back(tdev);
      }

    return kol;
}

void Initialization::Roles(bool role)
{
    for (unsigned i = 0; i<devices.size(); i++) {

        if(Glo::my()->getTarget()->isOpen()) {
            if(devices[i].devParams.slot == Glo::my()->getTarget()->getSlot()) {
                EquiParams(devices[i], Glo::my()->getTarget()->getParametersDevice());
                if(role)
                    devices[i].devParams.role = ROLE_TD;
            }
        }
        if(Glo::my()->getEtalon()->isOpen()) {
            if(devices[i].devParams.slot == Glo::my()->getEtalon()->getSlot()) {
                EquiParams(devices[i], Glo::my()->getEtalon()->getParametersDevice());
                if(role)
                    devices[i].devParams.role = ROLE_ETALON;
            }
        }
        if(Glo::my()->getEtalon2()->isOpen()) {
            if(devices[i].devParams.slot == Glo::my()->getEtalon2()->getSlot()) {
                EquiParams(devices[i], Glo::my()->getEtalon2()->getParametersDevice());
                if(role)
                    devices[i].devParams.role = ROLE_ETALON_2;
            }
        }
    }
}

void Initialization::onDisplay(void)
{
    for (unsigned i = 0; i<devices.size(); i++) {

        // 0,"Слот"
        QTableWidgetItem* item = new QTableWidgetItem();
        item->setText(QString("%1").arg(devices[i].devParams.slot));
        ui->tableWidget->setItem(i, 0, item);

        // 1,"Статус"
        item = new QTableWidgetItem();
		QString str;
		if (devices[i].isBusy()){
			item->setText("Занят!");
			item->setTextColor(Qt::red);
		}
		else
			item->setText("OK!");
        ui->tableWidget->setItem(i, 1, item);

        // 2," Роль "
        item = new QTableWidgetItem();
        str = QString("%1").arg(Utilitarian::GetDescriptionRole(devices[i].devParams.role));
        item->setText(str);
        QFont fnt = item->font();
        fnt.setBold(true);
        item->setFont(fnt);
        item->setTextAlignment(Qt::AlignCenter);
        ui->tableWidget->setItem(i, 2, item);

        // 3,"Модуль"
        item = new QTableWidgetItem();
        str = QString("%1").arg(devices[i].nameDevice);
        item->setText(str);
        ui->tableWidget->setItem(i, 3, item);

        // 4,"Subsyst|Vendor|Device ID"
        item = new QTableWidgetItem();
        //str = QString(" Зав.№ %1").arg(devices[i].sn);
		str = devices[i].sn;
        item->setText(str);
        ui->tableWidget->setItem(i, 4, item);

		// 5,"Тип"
		item = new QTableWidgetItem();
		item->setText("Универ.");
		ui->tableWidget->setItem(i, 5, item);

		// 6,"Шина"
		item = new QTableWidgetItem();
		item->setText("USB");
		ui->tableWidget->setItem(i, 6, item);

        // 7,"Память"
        item = new QTableWidgetItem();
        str = QString("%1").arg(devices[i].devParams.mem == MEM_INTERNAL ? "внутр." : "внеш.");
        item->setText(str);
        ui->tableWidget->setItem(i, 7, item);

        // 8,"Частота"
        item = new QTableWidgetItem();
        str = QString("%1").arg(Utilitarian::GetDescriptionFrequence(devices[i].devParams.freq));
        item->setText(str);
        ui->tableWidget->setItem(i, 8, item);

        // 9,"Питание USB"
        item = new QTableWidgetItem();
		str = QString("%1").arg((devices[i].devParams.usbPwrExtern) ? "от ИП" : "от USB");
		item->setText(str);
		ui->tableWidget->setItem(i, 9, item);

        // 10, Кэш
        item = new QTableWidgetItem();
        str = QString("%1").arg(devices[i].devParams.cashOn ? "вкл." : "откл.");
        item->setText(str);
        ui->tableWidget->setItem(i, 10, item);
    };

    QString snums = QString("Обнаружено устройств : %1").arg(devices.size());
    ui->label_numDevs->setText(snums);
}

void Initialization::updateDisplay(void)
{
    for (unsigned i = 0; i<devices.size(); i++) {

        // 0, Слот
        // -

        // 1, Статус
		if (devices[i].isBusy()){
			ui->tableWidget->item(i, 1)->setText("Занят!");
			ui->tableWidget->item(i, 1)->setTextColor(Qt::red);
		}
		else
			ui->tableWidget->item(i, 1)->setText("OK!");

        // 2, Роль
        ui->tableWidget->item(i, 2)->setText(QString("%1").arg(Utilitarian::GetDescriptionRole(devices[i].devParams.role)));
        // 3, Модуль
        // -
        // 4, Subsyst|Vendor|Device ID
        // -
        // 5, Тип
        // -
        // 7, Память
        ui->tableWidget->item(i, 7)->setText(QString("%1").arg(devices[i].devParams.mem == MEM_INTERNAL ? "внутр." : "внеш."));
        // 8, Частота
        ui->tableWidget->item(i, 8)->setText(QString("%1").arg(Utilitarian::GetDescriptionFrequence(devices[i].devParams.freq)));
        
        // 9, Питание
        QString str("-");
        str = QString("%1").arg((devices[i].devParams.usbPwrExtern) ? "от ИП" : "от USB");
        ui->tableWidget->item(i, 9)->setText(str);
        
        // 10, Кэш
        str = QString("%1").arg(devices[i].devParams.cashOn ? "вкл." : "откл.");
        ui->tableWidget->item(i, 10)->setText(str);
    };
}

void Initialization::EquiParams(INI_TUNE& dst, const INI_TUNE &src)
{
    dst.devParams.cashOn = src.devParams.cashOn;
    dst.findIgnoreTypeDevice = src.findIgnoreTypeDevice;
    dst.findDevice = src.findDevice;
    dst.devParams.mem = src.devParams.mem;
    dst.devParams.role = src.devParams.role;
    dst.devParams.usbPwrExtern = src.devParams.usbPwrExtern;
    dst.devParams.freq = src.devParams.freq;
    dst.devParams.modes = src.devParams.modes;
}

void Initialization::on_butRoles_clicked()
{
    setRole();
}

void Initialization::doubleClickTable()
{
    setRole();
}

void Initialization::setRole(void)
{
	int sel = ui->tableWidget->currentRow();
	if(sel == -1) 
		return;

	DeviceMDCh* dev;
	ROLE_OF_DEVICE role1 = devices[sel].devParams.role;
	switch (role1)
	{
	case ROLE_TD:
		dev = Glo::my()->getTarget();
		break;
	case ROLE_ETALON:
		dev = Glo::my()->getEtalon();
		break;
	case ROLE_ETALON_2:
		dev = Glo::my()->getEtalon2();
		break;
	}

	DialIniTune dit;
	dit.SetTune(devices[sel]);
	if(dit.exec() != QDialog::Accepted) 
		return;

	dit.GetTune(devices[sel]);
	tuneChanged = true;

	if (role1 != ROLE_NONE)
		dev->ClearContext();

	switch (devices[sel].devParams.role)
	{
	case ROLE_TD:
		if (Glo::my()->getTarget()->isOpen())
			devices[Glo::my()->getTarget()->getSlot()].devParams.role = ROLE_NONE;
		Glo::my()->getTarget()->ClearContext();
		Glo::my()->getTarget()->open(sel);
		Glo::my()->getTarget()->setRole(ROLE_TD);
		break;
	case ROLE_ETALON:
		if (Glo::my()->getEtalon()->isOpen())
			devices[Glo::my()->getEtalon()->getSlot()].devParams.role = ROLE_NONE;
		Glo::my()->getEtalon()->ClearContext();
		Glo::my()->getEtalon()->open(sel);
		Glo::my()->getEtalon()->setRole(ROLE_ETALON);
		break;
	case ROLE_ETALON_2:
		if (Glo::my()->getEtalon2()->isOpen())
			devices[Glo::my()->getEtalon2()->getSlot()].devParams.role = ROLE_NONE;
		Glo::my()->getEtalon2()->ClearContext();
		Glo::my()->getEtalon2()->open(sel);
		Glo::my()->getEtalon2()->setRole(ROLE_ETALON_2);
		break;
	}
	onDisplay();

	ui->tableWidget->selectRow(sel);
	emit checkBut();
}

void Initialization::onButOk()
{
    Glo::my()->getTarget()->ClearContext();
    Glo::my()->getEtalon()->ClearContext();
    Glo::my()->getEtalon2()->ClearContext();

    for (unsigned i = 0; i<devices.size(); i++) {

        switch (devices[i].devParams.role)
        {
        case ROLE_TD:
            Glo::my()->getTarget()->open(i);
            break;
        case ROLE_ETALON:
            Glo::my()->getEtalon()->open(i);
            break;
        case ROLE_ETALON_2:
            Glo::my()->getEtalon2()->open(i);
            break;
        default:
            continue;
        }
    }
    if (tuneChanged)
        QDialog::accept();
    else
        QDialog::reject();
}

void Initialization::reject()
{
    if (tuneChanged)
        QDialog::accept();
    else
        QDialog::reject();
}
