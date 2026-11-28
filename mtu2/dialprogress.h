#ifndef DIALPROGRESS_H
#define DIALPROGRESS_H

#include <QDialog>
#include "ui_dialprogress.h"

class DialProgress : public QDialog
{
	Q_OBJECT

public:
	DialProgress(QWidget *parent = 0);
	~DialProgress();

public slots:
	void onSetProc(int prc);

private:
	Ui::DialProgress ui;
};

#endif // DIALPROGRESS_H
