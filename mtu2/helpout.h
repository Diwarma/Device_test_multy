#ifndef HELPOUT_H
#define HELPOUT_H

#include <QDialog>
#include "ui_helpout.h"

class HelpOut : public QDialog
{
	Q_OBJECT

public:
	HelpOut(QWidget *parent = 0);
	~HelpOut();

private:
	Ui::HelpOut ui;
public:
	void setFile(QString file);
};

#endif // HELPOUT_H
