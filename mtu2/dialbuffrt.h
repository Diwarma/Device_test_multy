#ifndef DIALBUFFRT_H
#define DIALBUFFRT_H

#include <QDialog>
#include "ui_dialbuffrt.h"
#include "includer.h"

class DialBuffRT : public QDialog
{
	Q_OBJECT

	WORD data [MAX_SA_COUNT];
	
	TwoDimensional buffer;
	TwoDimensional* gloBuff_;

public:
	DialBuffRT( TwoDimensional* gloBuff, QWidget *parent = 0);
	~DialBuffRT();

	ValidateMess mess;

public slots:
	void onChangeAll(void);
	void onDefault(void);
	void onOk(void);
	void onSaChanged(int index);
	void ReadDatas(void);

private:
	Ui::DialBuffRT ui;

	void updateDatas(int sa);
	
};

#endif // DIALBUFFRT_H
