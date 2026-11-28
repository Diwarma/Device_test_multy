#ifndef MULTY_H
#define MULTY_H

#include <QDialog>
#include "ui_multy.h"

class Multy : public QDialog
{
	Q_OBJECT

	size_t nums;

public:
	Multy(QWidget *parent = 0);
	~Multy();

	size_t get(void);

public slots:
	void onOK(void);

private:
	Ui::Multy ui;
};

#endif // MULTY_H
