#pragma once

#include <QDialog>
#include <QThread>
#include <QTimer>
#include <QScopedPointer>

#include "Config.h"

namespace Ui {
	class ConfigUI;
}

class ConfigUI : public QDialog
{
	Q_OBJECT


public:
	explicit ConfigUI(DeviceMDCh* pDev, QWidget *parent = 0);
	~ConfigUI();

protected:
	QScopedPointer<QThread> pThread;
	LaunchParameters* params;
	QTimer Timer;
	Ui::ConfigUI *ui;
	DeviceMDCh* pDevice;
	QPixmap ledGray;
	QPixmap ledOrange;
	QPixmap ledGreen;
	int ledOrangeCounter = 0;

	virtual void ButBlock(bool Block);
	void setLedOrange(bool TurnOn);

protected slots:
	virtual void onButStart() = 0;
	void onButStop();
	void onButExit();
	void onWrite(QString str, bool err);
	void onSetLed(bool Green);
	void ledOrangeTick();

signals:
	void start(LaunchParameters* params);
	void start(LaunchParameters* params, MessagesArray* MsgArr);
	void stop();
	void close();
};