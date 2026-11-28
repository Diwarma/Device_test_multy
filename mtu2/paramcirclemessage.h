#ifndef PARAMCIRCLEMESSAGE_H
#define PARAMCIRCLEMESSAGE_H

#include <QDialog>
#include "ui_paramcirclemessage.h"
#include "includer.h"

class ParamCircleMessage : public QDialog
{
	Q_OBJECT

public:
	ParamCircleMessage(QWidget *parent = 0);
	~ParamCircleMessage();

	ValidateMess inOutMess;
	circle_params tempParams;

private:
	Ui::ParamCircleMessage ui;
};

#endif // PARAMCIRCLEMESSAGE_H
