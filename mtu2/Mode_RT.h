// Mode_RT.h: interface for the Mode_RT class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MODE_RT_H__E150459C_2E50_409E_9D34_D8638662A2D4__INCLUDED_)
#define AFX_MODE_RT_H__E150459C_2E50_409E_9D34_D8638662A2D4__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Mode.h"

class Mode_RT : public Mode  
{
	
	int LoadRT(LaunchParameters* params);
	int BlockMsgCounter = 0;
	int BufMsgCounter = 0;
	WORD oldCsp = 0;

public:
	Mode_RT(DeviceMDCh* pdev);
	virtual ~Mode_RT();

	//
	virtual bool Configuration(LaunchParameters* params);

	virtual bool writeNewMsg();
	bool writeBlockMsg(ADDR Begin, size_t Size);

	virtual bool Recording(QTextStream* parc, size_t count);
	
	virtual bool SaveFormatMessage(QString& strOut, BlockOfStack block, int count_mess);

	virtual void Dump(QString & out);

	virtual QString  DecodeBSW(WORD bsw);

};

#endif // !defined(AFX_MODE_RT_H__E150459C_2E50_409E_9D34_D8638662A2D4__INCLUDED_)
