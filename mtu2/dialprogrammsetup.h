#ifndef DIALPROGRAMMSETUP_H
#define DIALPROGRAMMSETUP_H

#include <QDialog>
#include "ui_dialprogrammsetup.h"
#include "includer.h"

class DialProgrammSetup : public QDialog
{
	Q_OBJECT

public:
	DialProgrammSetup(FilesOfSerial* fls, QWidget *parent = 0);
	~DialProgrammSetup();

	FilesOfSerial* pFilesList;

private slots:

	void onBrowseOfdat(void);
	void onBrowseBC(void);
	void onBrowseRT(void);
	void onBrowseMM(void);
	void onBrowseWM(void);
	void onBrowseLog(void);

	void onCheckOFDAT(bool);
	void onCheckBC(bool);
	void onCheckRT(bool);
	void onCheckMM(bool);
	void onCheckWM(bool);
	void onCheckLog(bool);

	void onOk(void);

private:
	Ui::DialProgrammSetup ui;

	QString getFilename(QString title);
};

#endif // DIALPROGRAMMSETUP_H
