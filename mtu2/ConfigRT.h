#pragma once

#include "Config.h"

class ConfigRT : public Config
{
	Q_OBJECT

	QScopedPointer<QTimer> Timer;

	virtual void closeDev();

public:
	explicit ConfigRT(DeviceMDCh* pDev, QDialog *parent = 0);
	~ConfigRT();

	private slots:
	void onStart(LaunchParameters* params);
};