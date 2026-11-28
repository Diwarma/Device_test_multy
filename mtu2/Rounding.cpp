#include "Rounding.h"
//#include "QuickSelect.h"
#include "Mode_BC.h"
#include "Mode_RT.h"
#include "initialization.h"

Rounding::Rounding(QDialog* pDlg):
	BaseOfThread(pDlg)
{
		exception.set(ExCh::MODULE, "Rounding");
}


Rounding::~Rounding(void)
{
}

void
Rounding::start()
{
	bool nonStop = true;
	DeviceMDCh* pdevBC = Glo::my()->getTarget();
	DeviceMDCh* pdevRT =  Glo::my()->getEtalon();
	QString ts;
	//LaunchParameters* pLP = Glo::my()->getLaunchParameters();
	MessagesArray* pArr = Glo::my()->getMessForLooping();

	LaunchParameters lp;
	circle_params* pCp = Glo::my()->getCircleParams();
	//lp.address = pCp->address;
	//lp.messageKnowsOwnAddress = false;
	//lp.sa = pCp->sa;
	lp.messageKnowsOwnSubaddress = false;
	lp.targetMode = MD_BC;
	lp.messageKnowsOwnChannel = true;

	INI_TUNE iniTune;
	Mode_BC mbc(pdevBC);
	Mode_RT mode(pdevRT);

	try{
		lp.targetMode = MD_RT;
		lp.messageKnowsOwnAddress = true;
		lp.messageKnowsOwnSubaddress = true;
		lp.messageKnowsOwnChannel = false;
		lp.alterSwMode = false;
		mode.Configuration(&lp);

		//lp.messageKnowsOwnAddress = false;
		lp.messageKnowsOwnSubaddress = false;		
		lp.frameAutoRepit = true;
		lp.modeExtended = true;
		lp.onLine = true;
		lp.targetMode = MD_BC;
		lp.timeFrame = pCp->timeFrame;
		lp.timeMess = pCp->timeMess;
		lp.stopOn = pCp->stopOn;
		//pLP->repit = false; 
		
		mbc.SetFrequency();
		mbc.UniversalLoadBC(&lp, *pArr) ; //*Glo::my()->getMessForLooping());
		mbc.Start();

		//*enable = true;
		
		while(nonStop) {
			if(stopped) 	{
				mbc.GetDevice()->softReset();
				mbc.SaveToFile("tail.txt", true);
				ReactionToStopButton();	
				nonStop = false;
			}
		}
	
		mbc.GetDevice()->softReset();
		//mbc.SaveToFile("tail.txt", true);

	} //try
	catch(ExCh e) {
		LAS(e.out().c_str());		
	}

	//WORD tmp = mbc.Reg(INTERRUPT_STATUS);

}
