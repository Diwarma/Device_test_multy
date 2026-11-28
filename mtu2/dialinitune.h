#ifndef SETUPDIALOG_H
#define SETUPDIALOG_H

#include <QDialog>
#include "ui_DialIniTune.h"
#include "includer.h"

class DialIniTune : public QDialog
{
	Q_OBJECT

	int slot;
	int m_freq;
	int	m_power;
	bool m_cash;
	int memo;
	int valRole;
	bool usb;
	QString name;

public:
	DialIniTune(QWidget *parent = 0);
	~DialIniTune();

	void SetTune(INI_TUNE tune);
	void GetTune(INI_TUNE& tune);

private:
	Ui::DialIniTune ui;

	void enDis(void);

public slots:
	void rolesToggled(bool val);
	void freqToggled(bool val);
	void ramToggled(bool val);
	void usbToggled(bool val);
	void onButDefault(void);

public:
	void updateValues(void);
	void valueToDisplay(void);
	CLOCK_OF_DEVICE GetFrequency();

};

#endif // SETUPDIALOG_H
