#include "paramscfgregs.h"



ParamsCfgRegs::ParamsCfgRegs(tun_struct* pTune, QWidget *parent) :
	QDialog(parent),
	my_tune_(*pTune)
{
	ui.setupUi(this);

	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOk()));

	onDisplay();
}


 ParamsCfgRegs::~ParamsCfgRegs()
 {
 }


 void ParamsCfgRegs::onDisplay(void)
{

	ui.checkExtendedOff->setChecked(!my_tune_.exParams.mode_extended);
	ui.ch_ecod_fp->setChecked(my_tune_.exParams.cfg6_.bits.ecod_fp);
	ui.ch_ecod_hp->setChecked(my_tune_.exParams.cfg6_.bits.ecod_hp);
	ui.ch_edecb->setChecked(my_tune_.exParams.cfg6_.bits.edecb);
	ui.ch_edeca->setChecked(my_tune_.exParams.cfg6_.bits.edeca);
	ui.ch_icoe->setChecked(my_tune_.exParams.cfg6_.bits.icoe);
	ui.ch_eca->setChecked(my_tune_.exParams.cfg6_.bits.eca);

	ui.ch_oid->setChecked(my_tune_.exParams.cfg2_oid);
}


void ParamsCfgRegs::onOk()
{
	update();

	my_tune_.exParams.mode_extended = ! ui.checkExtendedOff->isChecked();

	my_tune_.exParams.cfg2_oid = ui.ch_oid->isChecked();

	my_tune_.exParams.cfg6_.bits.ecod_fp = ui.ch_ecod_fp->isChecked();
	my_tune_.exParams.cfg6_.bits.ecod_hp = ui.ch_ecod_hp->isChecked();
	my_tune_.exParams.cfg6_.bits.edecb = ui.ch_edecb->isChecked();
	my_tune_.exParams.cfg6_.bits.edeca = ui.ch_edeca->isChecked();
	my_tune_.exParams.cfg6_.bits.icoe = ui.ch_icoe->isChecked();
	my_tune_.exParams.cfg6_.bits.eca = ui.ch_eca->isChecked();

	Glo::my()->getTune()->exParams = my_tune_.exParams;

	accept();
}