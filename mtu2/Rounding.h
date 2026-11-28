#pragma once
#include "BaseOfThread.h"

class Rounding :
	public BaseOfThread
{

	//void ReactionToStopButton();

public:
	Rounding(QDialog* pDlg);
	~Rounding(void);

	virtual void start();
};

