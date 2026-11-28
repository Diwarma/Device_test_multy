#ifndef DIALTRANSMTSETUP_H
#define DIALTRANSMTSETUP_H

#include <QDialog>
#include "ui_dialtransmtsetup.h"
#include "includer.h"

class DialTransmtSetup : public QDialog
{
	Q_OBJECT

	void onDisplay();
	MessagesArray tmpArr;
	MessagesArray* pArray;
	tun_struct_trm my_tune;

public:
	DialTransmtSetup(MessagesArray* pMA, tun_struct_trm tune, QWidget *parent = 0);
	~DialTransmtSetup();

	tun_struct_trm* getTune() {return &my_tune;}

public slots:
	void onSaDiapason();
	void onButMessageSetup();
	void onOk(void);

private:
	Ui::DialTransmtSetup ui;

	void showMessNumber(void);
};

#endif // DIALTRANSMTSETUP_H
