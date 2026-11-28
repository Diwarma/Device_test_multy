// Mode_BC.h: interface for the Mode_BC class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MODE_BC_H__6FAC39E4_5CE3_4A5D_9A2B_262934B64E5E__INCLUDED_)
#define AFX_MODE_BC_H__6FAC39E4_5CE3_4A5D_9A2B_262934B64E5E__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "Mode.h"


class Mode_BC : public Mode  
{
	int count_messages;
	
	int BCConfigurate(WORD ctrl, WORD time, size_t num_mess, bool ext_mode = true);
	
	void LoadMessage(ValidateMess& message, size_t num_mess);

	void WaitForEndBC();

	bool SaveMessage(WORD addr_bsw, WORD addr_mess, QTextStream &arc);

	int LoadBC(LaunchParameters* params);

	void getArrayFromMessage(ValidateMess& message, WORD (&arr)[BC_SIZE_BLOCK_MESSAGES]);

	size_t countIncr(size_t& val,  size_t max = BC_SIZE_BLOCK_MESSAGES);

public:

	Mode_BC(DeviceMDCh* pdev);
	virtual ~Mode_BC();
	
	virtual bool Configuration(LaunchParameters* params);

	int UniversalLoadBC(LaunchParameters* params, MessagesArray& arrMess);

	virtual bool writeNewMsg();
	virtual bool writeBlockMsg(ADDR Begin, size_t Size);

	virtual bool Recording(QTextStream* parc, size_t count);

	virtual bool SaveFormatMessage(QString& strOut, BlockOfStack block, int count_mess);
	
	void Dump(QString & out);

	virtual QString  DecodeBSW(WORD bsw);
	
protected:

};

#endif // !defined(AFX_MODE_BC_H__6FAC39E4_5CE3_4A5D_9A2B_262934B64E5E__INCLUDED_)
