#pragma once

#include "ConfigUI.h"

class ConfigUIBM : public ConfigUI
{
	Q_OBJECT

public:
	explicit ConfigUIBM(DeviceMDCh* pDev, QWidget *parent = 0);
	~ConfigUIBM();

private slots:
	virtual void onButStart();	
};