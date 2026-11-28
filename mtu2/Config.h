#pragma once

#include <QObject>
#include <QScopedPointer>

#include "Mode.h"

class ConfigUI;

class Config : public QObject
{
	Q_OBJECT

public:
	explicit Config(DeviceMDCh* pDev, QDialog *parent = 0);
	~Config();

protected:
	QScopedPointer<Mode> pModeTarget;
	DeviceMDCh* pDevice;
	ConfigUI* pUi;

	virtual void closeDev();

protected slots:
	virtual void onStart(LaunchParameters* params) = 0;
	void onStop();
	void onClose();

signals:
	void setLed(bool Green);
};