
#include "Mode_Idle.h"


Mode_Idle::Mode_Idle(DeviceMDCh* pdev) : Mode(pdev, "режим ХХ (холостого хода)")
{
}


Mode_Idle::~Mode_Idle(void)
{
}


bool Mode_Idle::writeBlockMsg(ADDR Begin, size_t Size){
	return false;
}
bool Mode_Idle::Configuration(LaunchParameters* params)
{
	if (!device_->isOpen())
		return false;

	ERR_CODE er;
	if (er = device_->sc_WriteReg(AN_COMMAND, 0x0001))
		exception.eject("COMMAND", er);

	return false;
}

bool Mode_Idle::Recording(QTextStream* parc, size_t count)
{
	return false;
}

void Mode_Idle::Dump(QString & out)
{

}