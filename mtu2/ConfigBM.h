#pragma once

#include "Config.h"

class ConfigBM : public Config
{
	Q_OBJECT

	QScopedPointer<QTimer> Timer;

	virtual void closeDev();

public:
	explicit ConfigBM(DeviceMDCh* pDev, QDialog *parent = 0);
	~ConfigBM();

	private slots:
	void onStart(LaunchParameters* params);
};