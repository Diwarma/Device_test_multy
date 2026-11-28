#pragma once

#include "Mode.h"

class Mode_Idle: public Mode  
{
public:
	Mode_Idle(DeviceMDCh* pdev);
	~Mode_Idle(void);

	virtual bool Configuration(LaunchParameters* params);
	virtual bool writeBlockMsg(ADDR Begin, size_t Size);
	virtual bool Recording(QTextStream* parc, size_t count);
	virtual void Dump(QString & out);

};

