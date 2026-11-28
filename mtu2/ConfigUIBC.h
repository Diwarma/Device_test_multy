#pragma once

#include "ConfigUI.h"

class ConfigUIBCWidget;

class ConfigUIBC : public ConfigUI
{
	Q_OBJECT

public:
	explicit ConfigUIBC(DeviceMDCh* pDev, QWidget *parent = 0);
	~ConfigUIBC();

private:
	ConfigUIBCWidget *UiWidget;
	bool BusA = true;

	virtual void ButBlock(bool Block);

private slots:
	virtual void onButStart();

private slots:
	void onButMsg();
	void onButBusA();
	void onButBusB();
	void onBoxAddr(int Index);
	void onBoxAddr_2(int Index);
};