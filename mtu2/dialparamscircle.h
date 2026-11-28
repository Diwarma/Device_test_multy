#ifndef DIALPARAMSCIRCLE_H
#define DIALPARAMSCIRCLE_H

#include <QDialog>
#include "ui_dialparamscircle.h"
#include "includer.h"

class DialParamsCircle : public QDialog
{
	Q_OBJECT

	TMessP fmts;
	ValidateMess tempMess;
	ValidateMess outMess;
	circle_params* pLP;

	void checkAndSetMessTypeAndParams(void);
	void calcCommandWords(void);
	void updateDatas(void);
	void TitleMess(void);
	void ChangeAddrSaWcCombo(int pos);

public:
	DialParamsCircle(ValidateMess* pMess, circle_params* pCP, QWidget *parent = 0);
	~DialParamsCircle();
	
	ValidateMess getMessage(void) {return outMess;}

	public slots:
	void onOK(void);
	void onChangeComboType();
	void onChangeComboWc();
	void onChangeTimeSlot();
	void onChangeAdress();
	void onChangeSA();

private:
	Ui::DialParamsCircle ui;
};

#endif // DIALPARAMSCIRCLE_H
