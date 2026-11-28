#pragma once

#include "ConfigUI.h"

class ConfigUIRTWidget;

class ConfigUIRT : public ConfigUI
{
	Q_OBJECT

public:
	explicit ConfigUIRT(DeviceMDCh* pDev, QWidget *parent = 0);
	~ConfigUIRT();

private:
	ConfigUIRTWidget *UiWidget;
	ValidateMess Mess;

	virtual void ButBlock(bool Block);

	private slots:
	virtual void onButStart();

	private slots:
	
};