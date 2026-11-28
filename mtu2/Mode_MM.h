// Mode_MM.h: interface for the Mode_MM class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MODE_MM_H__97F4F341_EB0E_4813_BA0B_FDC2F7C9507C__INCLUDED_)
#define AFX_MODE_MM_H__97F4F341_EB0E_4813_BA0B_FDC2F7C9507C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Mode.h"

class Mode_MM : public Mode  
{
	WORD filter_table[128];
	ADDR MsgPtr = 0x400;
	
public:
	Mode_MM(DeviceMDCh* pdev);
	virtual ~Mode_MM();
	
	virtual bool Configuration(LaunchParameters* params);
	
	virtual bool Recording(QTextStream* parc, size_t count);

	virtual bool writeNewMsg();
	virtual bool writeBlockMsg(ADDR Begin, size_t Size);
	
	//int LoadStart(WORD command = 0xFFFF, bool ext_mode = true, ECHANNEL channel = ECHANNEL_A);
	int LoadStart(LaunchParameters* params);
	
	// Дамп ОЗУ и регистров
	void Dump(QString & out);

	virtual bool SaveFormatMessage(QString& strOut, BlockOfStack block, WORD lb, int count_mess);

	virtual QString  DecodeBSW(WORD bsw);

};

#endif // !defined(AFX_MODE_MM_H__97F4F341_EB0E_4813_BA0B_FDC2F7C9507C__INCLUDED_)
