#ifndef DUMPANDFILL_H
#define DUMPANDFILL_H


#include <QDialog>
#include "ui_dumpandfill.h"
#include "includer.h"

//namespace Ui {
//class DumpAndFill;
//}

class DumpAndFill : public QDialog
{
    Q_OBJECT

	bool isDump_;
	DeviceMDCh* pDev_;

public:
    DumpAndFill(DeviceMDCh* pDev, bool isDump, QWidget *parent = 0);
    ~DumpAndFill();

public slots:
	void onSet(void);
	void onChangeValue(void);

private:
    Ui::DumpAndFill ui;
};

#endif // DUMPANDFILL_H
