// Mode.h: interface for the Mode class.
//
//////////////////////////////////////////////////////////////////////

#if !defined(AFX_MODE_H__A7D2342E_5017_42BC_9A3E_7F127509EF57__INCLUDED_)
#define AFX_MODE_H__A7D2342E_5017_42BC_9A3E_7F127509EF57__INCLUDED_

#if _MSC_VER > 1000
#pragma once
#endif // _MSC_VER > 1000

#include "ExCh.h"
#include "includer.h"
#include "qtextstream.h"
#include "qfile.h"

class Mode : public QObject
{
	Q_OBJECT

protected:
	ExCh exception;
	DeviceMDCh* device_;
	
	QString  GetTypeMess(int mode, WORD BSW, WORD command);

	MODES_DEVICE mode_;

signals:
	void write(QString, bool);

public:
	//
	bool ConfigMode = false;

	virtual bool Configuration(LaunchParameters* params) = 0;

	virtual MODES_DEVICE getMode(void) {return mode_;}
	//
	void Start();
	void Stop();

	bool SetFrequency();

	bool IS_MODE_CODE(WORD x);
	
	virtual bool SaveFormatMessage(QString& strOut, BlockOfStack block, int count_mess);

	void DumpReg(QString & str);
	void DumpRam(QString & str, WORD begin, WORD end, size_t columns, const QString & nameLocale);

public:	
	
	Mode(DeviceMDCh* pdev, QString  mode, MODES_DEVICE md = MD_IDLE, QObject *obj = 0);
	virtual ~Mode();

	
	bool SaveToFile(bool rounding = false, bool append = false);

	virtual bool writeNewMsg();
	virtual bool writeBlockMsg(ADDR Begin, size_t Size) = 0;

	virtual bool Recording(QTextStream* parc, size_t count) = 0;

	virtual void Dump(QString & out) = 0;

	WORD Reg(WORD number);

	bool Reg(WORD number, WORD value);

	virtual TypeOfMess getType(WORD bsw, WORD cmd);

	virtual QString  DecodeBSW(WORD bsw);

	virtual DeviceMDCh* GetDevice() {return device_;};

	QString DecodeCW(WORD cw);
	QString DecodeSW(WORD sw);

public slots:

	void writeToConsole();
};

#endif // !defined(AFX_MODE_H__A7D2342E_5017_42BC_9A3E_7F127509EF57__INCLUDED_)
