#ifndef PARAMSMESSAGE_H
#define PARAMSMESSAGE_H

#include <QDialog>
#include "ui_paramsmessage.h"
#include "includer.h"

class ParamsMessage : public QDialog
{
	Q_OBJECT

	TMessP fmts;

	// установка из tempMess
	void initial(void);
	void checkAndSetMessType(void);
	void setWcVectorOnType(void);
	void calcCommandWords(void);
	void setTimeSlot(void);
	void updateDatas(void);
	//
	WORD getWC(void);
	void NormalizeMessage(void);
	void TitleMess(void);

	ValidateMess* pmess;
	//ValidateMess outMess;

public:
	ParamsMessage(ValidateMess* pMmess, QWidget *parent = 0);
	~ParamsMessage();
	
	//ValidateMess getMessage(void) {return outMess;}

public slots:
	void onOK(void);
	void onChangeComboType();
	void onChangeComboWc();
	void onChangeTimeSlot();

private:
	Ui::ParamsMessage ui;
};

#endif // PARAMSMESSAGE_H
