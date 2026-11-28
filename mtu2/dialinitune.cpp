#include "dialinitune.h"

DialIniTune::DialIniTune(QWidget *parent)
	: QDialog(parent),
	memo(0),
	valRole(3),
	m_freq(1),
	m_power(0),
	m_cash(true),
	usb(false)
{
	ui.setupUi(this);

	connect(ui.radioTarget, SIGNAL(toggled(bool)), this, SLOT(rolesToggled(bool)));
	connect(ui.radioEtalon, SIGNAL(toggled(bool)), this, SLOT(rolesToggled(bool)));
	connect(ui.radioEtalon2, SIGNAL(toggled(bool)), this, SLOT(rolesToggled(bool)));
	connect(ui.radioNone, SIGNAL(toggled(bool)), this, SLOT(rolesToggled(bool)));
	
	connect(ui.radioF12, SIGNAL(toggled(bool)), this, SLOT(freqToggled(bool)));
	connect(ui.radioF16, SIGNAL(toggled(bool)), this, SLOT(freqToggled(bool)));

	connect(ui.radioRamInt, SIGNAL(toggled(bool)), this, SLOT(ramToggled(bool)));
	connect(ui.radioRamExt, SIGNAL(toggled(bool)), this, SLOT(ramToggled(bool)));
	
	connect(ui.radioUSBPowerSupply, SIGNAL(toggled(bool)), this, SLOT(usbToggled(bool)));
	connect(ui.radioUSB, SIGNAL(toggled(bool)), this, SLOT(usbToggled(bool)));

	connect(ui.butDefault, SIGNAL(clicked()), this, SLOT(onButDefault()));
	
}

DialIniTune::~DialIniTune()
{

}

void DialIniTune::SetTune(INI_TUNE tune)
{
	slot = tune.devParams.slot;
	switch(tune.devParams.role)
		{
		case ROLE_TD: valRole = 0; break;
		case ROLE_ETALON: valRole = 1; break;
		case ROLE_ETALON_2: valRole = 2; break;
		default: valRole = 3; break;
		}
	m_freq = (tune.devParams.freq == CLOCK_16MHz) ? 1 : 0;
	memo = (tune.devParams.mem == MEM_INTERNAL) ? 0 : 1;
	m_power = tune.devParams.usbPwrExtern ? 1 : 0;
	m_cash = tune.devParams.cashOn;
	// !!!
	usb = true;
	name = tune.nameDevice;
	
	enDis();
	valueToDisplay();
}


void DialIniTune::GetTune(INI_TUNE& tune)
{
	updateValues();
	tune.devParams.slot = slot;
	switch(valRole) {
		case 0: tune.devParams.role = ROLE_TD; break;
		case 1: tune.devParams.role = ROLE_ETALON; break;
		case 2: tune.devParams.role = ROLE_ETALON_2; break;
		default : tune.devParams.role = ROLE_NONE;
	}
	tune.devParams.freq = m_freq ? CLOCK_16MHz : CLOCK_12MHz;
	tune.devParams.mem = memo ? MEM_EXTERNAL : MEM_INTERNAL;
	tune.devParams.usbPwrExtern = m_power;
	tune.devParams.cashOn = m_cash;
}


void DialIniTune::updateValues(void)
{
	this->update();
	m_cash = (ui.checkBoxCache->checkState() == Qt::Checked);
	m_power = ui.radioUSBPowerSupply->isChecked();
	memo = ui.radioRamExt->isChecked() ? 1 : 0;
	m_freq = ui.radioF16->isChecked() ? 1 : 0;
}


void DialIniTune::valueToDisplay(void)
{
	QString str;
	str = QString("Настройка устройства № %1 (%2)").arg(slot).arg(name);
	this->setWindowTitle(str);

	switch(valRole) {
		case 0: ui.radioTarget->setChecked(true); break;
		case 1: ui.radioEtalon->setChecked(true);; break;
		case 2: ui.radioEtalon2->setChecked(true); break;
		default :
			ui.radioNone->setChecked(true);
	}

	switch(m_freq) {
	case 0: ui.radioF12->setChecked(true); break;
	default: ui.radioF16->setChecked(true); 
	}

	switch(memo) {
	case 0: ui.radioRamInt->setChecked(true); break;
	default: ui.radioRamExt->setChecked(true);
	}

	switch(m_power) {
	case 1: ui.radioUSBPowerSupply->setChecked(true); break;
	default: ui.radioUSB->setChecked(true);
	}

	ui.checkBoxCache->setChecked(m_cash);
}


void DialIniTune::rolesToggled(bool val)
{
	if(! val)
		return;
	QRadioButton * rb = qobject_cast<QRadioButton*>(sender());
    if (!rb) 
		return;
	QString on = rb->objectName();
	if(on == "radioTarget")
		valRole = 0;
	else if(on == "radioEtalon")
		valRole = 1;
	else if(on == "radioEtalon2")
		valRole = 2;
	else
		valRole = 3;
}


void DialIniTune::freqToggled(bool val)
{
	if(! val)
		return;
	QRadioButton * rb = qobject_cast<QRadioButton*>(sender());
    if (!rb) 
		return;
	QString on = rb->objectName();
	if(on == "radioF12")
		m_freq = 0;
	else
		m_freq = 1;
}


void DialIniTune::ramToggled(bool val)
{
	if(! val)
		return;
	QRadioButton * rb = qobject_cast<QRadioButton*>(sender());
    if (!rb) 
		return;
	QString on = rb->objectName();
	if(on == "radioRamExt")
		memo = 1;
	else
		memo = 0;
}


void DialIniTune::usbToggled(bool val)
{
	if(! val)
		return;
	QRadioButton * rb = qobject_cast<QRadioButton*>(sender());
    if (!rb) 
		return;
	QString on = rb->objectName();
	if(on == "radioUSBPowerSupply")
		m_power = 1;
	else
		m_power = 0;
}

CLOCK_OF_DEVICE 
DialIniTune::GetFrequency()
{
	return ((m_freq == 0) ?  CLOCK_12MHz : CLOCK_16MHz);
}

void DialIniTune::enDis(void)
{
    /*
	if(!usb) // pci
		{
		ui.checkBoxCache->setChecked(false);
		ui.checkBoxCache->setEnabled(false);
		ui.groupBox_USB->setEnabled(false);
        }
	else // для USB устройства
		{
		ui.radioF16->setChecked(true);
		ui.radioF12->setEnabled(false);
		ui.radioRamInt->setChecked(true);
		ui.radioRamExt->setEnabled(false);
		memo = 0;
		m_freq = 1;
		}
*/
    ui.checkBoxCache->setChecked(usb);
    ui.checkBoxCache->setEnabled(usb);
    ui.groupBox_USB->setEnabled(usb);
    ui.radioF12->setEnabled(!usb);
    ui.radioRamExt->setEnabled(!usb);
}

void DialIniTune::onButDefault(void)
{
    memo = 0;
	valRole = 3;
	m_freq = 1;
	m_cash = true;
    m_power = 0;
	enDis();
	valueToDisplay();
}