#ifndef DIALOG_H
#define DIALOG_H

#include <QDialog>
#include <qicon.h>
#include "includer.h"
#include "BaseOfThread.h"
#include "initialization.h"
#include <qtimer.h>
#include <qlabel.h>

namespace Ui {
class Dialog;
}

class BaseOfThread;
//class Mode;

#define MAIN_TIMER_TIMEOUT 200

typedef struct StructTest_{

	StructTest_(QString nm, QIcon pct):
		name(nm),
		pict(pct){}
	QString name;
	QIcon pict;
} StructTest;

struct StructTests {
	StructTests();
	std::vector<StructTest> tsts;
};

class Dialog : public QDialog
{
    Q_OBJECT

	int comboboxTestSelect;
	bool stopTesting;
    int inspectors;
	QIcon pictTest1;
	QPixmap ledGray;
	QPixmap ledGreen;
	struct SQ {

		QString str;
		bool err;
	};
	vector<SQ> StrQueue;

	BaseOfThread* pWorkThr;
	QThread* thread;
	QApplication* pApp;

	FCS fcs_;

public:
    explicit Dialog(QApplication* app, QWidget *parent = 0);
    ~Dialog();

	QTimer* pTimer;

private slots:
    void on_butSelectDevice_clicked();
	void onParameters();
	void onStart();
	void onLoad();
	void onSave();
	void onStopThread();
	void onButStop();
	void onChangeTest();
	void onButProgrammSetup();
	void inspected();
	void onButConfigRt();
	void onButConfigBC();
	void onButConfigBM();
	void actTimer();
	void onWrite(QString str, bool err);
	void viewerCurr(void);
	void displayClear(void);
	void displaySave(void);
	void onHelp(void);
    void onCloseInsp();

signals:
	void stopThread();

public:
	//tun_struct tune_PP;
	//MessagesArray arr_PP;
	void ListAddString(QString str, bool error = false);
	//void connectMode(Mode* Mode);

private:
    Ui::Dialog *ui;
	Initialization* Initial;

	DeviceMDCh* selectDev();
	void LockButtonsAndFields(void);
	void PrintDevice(void);
	QString FormStringDevice(DeviceMDCh* pDev);
	bool RolesCorrespondingForTest(void);
	void PrintWarn(QString str, bool onDisplay = false);
	void LedRoleUpdate();
	void FlashLED(DeviceMDCh* device, QLabel* roleLed);
	void BaseTestsParamsDialog();
	void CircleParamsDialog();
	void TransmiterParamsDialog();
	//void RamTestDialog(void);
	void PrintSetup(tun_struct& tune);
	QString GetModeStr(int mode);
	void onSerialization(bool write = false);
	void viewer(QString filename = "");
	bool changeGlo(bool toGlo = true);
	bool checkDevice();

	public slots:
	void checkDeviceAndUpdateButtons();
};

#endif // DIALOG_H
