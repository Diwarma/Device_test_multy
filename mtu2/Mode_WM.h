// Mode_WM.h: interface for the Mode_WM class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MODE_WM_H__1CAE27E6_D4FD_49ED_A3FE_5984BD77644C__INCLUDED_)
#define AFX_MODE_WM_H__1CAE27E6_D4FD_49ED_A3FE_5984BD77644C__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Mode.h"

class Mode_WM : public Mode  
{
	int counter = 0;
	WORD OldCnt = 0;
//	bool analyzed;
public:
	Mode_WM(DeviceMDCh* pdev);
	virtual ~Mode_WM();

	//
	virtual bool Configuration(LaunchParameters* params);
	virtual bool writeNewMsg();
	virtual bool writeBlockMsg(ADDR Begin, size_t Size);

	virtual bool Recording(QTextStream* parc, size_t count);
	
	//int LoadStart(bool ext_mode = true, ECHANNEL channel = ECHANNEL_A);
	int LoadStart(LaunchParameters* params);
	
	// Получение трассы одного сообщения
	QString  MessageTrace(WORD beginMessInRAM, size_t sizeInWord, size_t numMess);

	// Дамп ОЗУ и регистров
	void Dump(QString & out);

	//virtual bool SaveFormatMessage(QTextStream& arc, WORD BSW, WORD TIME,
	//					WORD command, WORD lb,WORD *data, int count_mess,
	//					int dop = 0);

protected:
	QString  ConvertWM(WORD word, WORD id, int number);
public:
//	void Analysis(void);
};

#endif // !defined(AFX_MODE_WM_H__1CAE27E6_D4FD_49ED_A3FE_5984BD77644C__INCLUDED_)
