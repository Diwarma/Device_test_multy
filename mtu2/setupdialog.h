#ifndef SETUPDIALOG_H
#define SETUPDIALOG_H

#include <QDialog>
#include "ui_setupdialog.h"
#include "includer.h"

class SetupDialog : public QDialog
{
	Q_OBJECT

	tun_struct my_tune;	
	MessagesArray arr;
	TwoDimensional rtBuff;

	void ShowNumberMessages(void);

public:
	SetupDialog(QWidget *parent = 0);
	~SetupDialog();

	void Initial(tun_struct tune);
	void onDisplay(void);
	tun_struct tune(void) { return my_tune;}

public slots:
	void onButMessageSetup(void);
	void onSaDiapason(void);
	void onDatasRtBufferChange(void);
	void onOk(void);
	void onDefault(void);
	void onCheckModes(void);
	void onExtParams(void);

private:
	Ui::SetupDialog ui;

};

#endif // SETUPDIALOG_H
