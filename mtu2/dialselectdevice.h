#ifndef DIALSELECTDEVICE_H
#define DIALSELECTDEVICE_H

#include <QDialog>
#include "ui_dialselectdevice.h"
#include "includer.h"

class DialSelectDevice : public QDialog
{
	Q_OBJECT

	ROLE_OF_DEVICE rd;

public:
	DialSelectDevice(QWidget *parent = 0);
	~DialSelectDevice();

	ROLE_OF_DEVICE getRole() { return rd;}

	int count = 0;

private:
	Ui::DialSelectDevice ui;

public slots:
		void onOk(void);
};

#endif // DIALSELECTDEVICE_H
