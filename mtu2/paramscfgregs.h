#ifndef PARAMSCFGREGS_H
#define PARAMSCFGREGS_H


#include <QDialog>
#include "ui_paramscfgregs.h"
#include "includer.h"


class ParamsCfgRegs : public QDialog
{
	Q_OBJECT

	tun_struct my_tune_;	

public:
    ParamsCfgRegs(tun_struct* pTune, QWidget *parent = 0);
    ~ParamsCfgRegs();

	tun_struct tune(void) { return my_tune_;}

public slots:
	void onDisplay(void);
	void onOk(void);

private:
    Ui::ParamsCfgRegs ui;
	
};


#endif // PARAMSCFGREGS_H