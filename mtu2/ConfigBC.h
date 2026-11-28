#pragma once

#include "Config.h"

class ConfigBC : public Config
{
	Q_OBJECT

public:
	explicit ConfigBC(DeviceMDCh* pDev, QDialog *parent = 0);
	~ConfigBC();

private slots:
	void onStart(LaunchParameters* params);
};