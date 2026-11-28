#include "Testing.h"
#include "Mode_BC.h"
#include "Mode_RT.h"
#include "Mode_WM.h"
#include "Mode_MM.h"
#include "Mode_Idle.h"
#include "ce.hpp"


Testing::Testing(QDialog* pDlg):
	BaseOfThread(pDlg)
{
	exception.set(ExCh::MODULE, "Testing");
	global_ers = 0;
	errors = 0;
}

Testing::~Testing(void)
{
}


void 
Testing::start(void)
{

	timebegin = QTime::currentTime();
	try{
		LAS("* Время начала тестирования : " + as.GetTime());
		startTesting();
	}
	catch(ExCh e)
	{
		QString str;
		str = QString("%1 %2").arg(e.noError ? "" : "Ошибка: ").arg(e.out().c_str());
		LAS(str);				
	}
	catch(...) {
		Log::getLog()->rec("Необрабатываемое исключение в ф-ции Testing::start !");		
	}
}


void 
Testing::startTesting(void)
{
	int numbersRounds = as.GetNumberRoundsForSA();
	global_ers = 0;
	tun_struct tuning = *Glo::my()->getTune();
	
	if(tuning.channel == ECHANNEL_AB || tuning.channel == ECHANNEL_A) {
		launchParams.curChannel = CUR_CH_A;
		launchParams.sa = as.GetInitialValueOfSA();
		StartSATesting(numbersRounds);
	}
	if(tuning.channel == ECHANNEL_AB || tuning.channel == ECHANNEL_B) {
		launchParams.curChannel = CUR_CH_B;
		launchParams.sa = as.GetInitialValueOfSA();
		StartSATesting(numbersRounds);
	}

	OnStopTestingReport();
}


void 
Testing::StartSATesting(size_t numberRounds)
{
	for(size_t i=0; i<numberRounds; i++)  { //по подадресам
		StartSATest();
		launchParams.sa ++;
	}
}


void 
Testing::OnStopTestingReport()
{
	if(Glo::my()->getFiles()->ofdat) {
		as.WriteSaveString(Glo::my()->getFiles()->ofdatFile);
	}
	QString hs;
	QTime timeend = QTime::currentTime();
	LAS("* Время окончания тестирования : " + as.GetTime());
	QString strt = as.DecodeTime(as.DiffTimes(timebegin, timeend));
	LAS(" ...");
	hs = QString("Результат тестирования : %1 (Ошибок : %2).")
			.arg(global_ers ? "Тесты не пройдены" : "Тесты пройдены").arg(global_ers);
	LAS(hs, !!global_ers);
	LAS(" (общее время тестирования : " + strt +" )");		
	
}

void Testing::ReactionToStopButton()
{
	OnStopTestingReport();
	BaseOfThread::ReactionToStopButton();
}


void 
Testing::StartSATest()
{
	tun_struct tuning = *Glo::my()->getTune();
	
	launchParams.address = tuning.address;
	launchParams.onLine = true;
	launchParams.messageKnowsOwnChannel = true;
	launchParams.modeExtended = tuning.exParams.mode_extended;
	launchParams.alterSwMode = tuning.mode_alter_status;
	launchParams.timeMess = tuning.time_gap;

	if(tuning.mode & MODE_BC) {		
		launchParams.targetMode = MD_BC;
		if(tuning.bc.on) {				
			LaunchTestAndWriteResult();			
		}
		if(tuning.bc.off)  {
			launchParams.onLine = false;
			LaunchTestAndWriteResult();
		}
	}
	launchParams.onLine = true;
	if(tuning.mode & MODE_RT) {
		launchParams.targetMode = MD_RT;
		LaunchTestAndWriteResult();
	}
	if(tuning.mode & MODE_MM) {
		launchParams.targetMode = MD_MM;
		LaunchTestAndWriteResult();
	}
	if(tuning.mode & MODE_MW) {
		launchParams.targetMode = MD_WM;
		LaunchTestAndWriteResult();
	}
}


void 
Testing::LaunchTestAndWriteResult()
{

	if(stopped)
		ReactionToStopButton();	
	RESULT res = TestShell();
	QString str = ErToStrConvert(res, launchParams.targetMode);
	LAS(str, res != RES_OK);
	if(Glo::my()->getTune()->stopTestsOnError && res == RES_ERROR) {
		LAS("Остановка тестирования, включёна остановка тестирования при наличии ошибки!");
		ReactionToStopButton();
	}

}


QString Testing::ErToStrConvert(RESULT i, int mode)
{
  QString ret_val, smode, sres, ne;

  smode = as.modeToString(mode);

	switch(i) {
		case RES_OK:  
				sres = RES_NORMA; 
				break;
		case RES_EXCEPTION:  
				sres = "! Исключительная ситуация:"; 
				errors ++; 
				break; 
		case RES_FAIL_CONDITION:  
				sres = "! Недопустимая конфигурация устройств(а):"; 
				errors ++; 
				break;
		case RES_BAD_PARAMETER:  sres = "! Внутренняя ошибка";
				errors ++;
				break;
		case RES_ERROR:  
				sres = RES_FAIL; 
				break;
		default: 
				sres  = "!!! Внутренняя ошибка";
				errors ++;
	}
  
  ne = QString("Ошибок: %1").arg(errors);
  ret_val = QString("%1:  %2      %3 (sa=%4%5)   %6")
				.arg((launchParams.curChannel == ECHANNEL_A) ? "А" : "Б")
				.arg(sres)
				.arg(smode)
				.arg(launchParams.sa, 2, 10)
				.arg((launchParams.targetMode == MD_BC) ? (launchParams.onLine ? "" : ", off-line") : "")
				.arg((i == 0) ? "" : ne);
  
  global_ers += errors;

  return ret_val;
}

RESULT Testing::TestShell()
{
	RESULT ret_val = RES_OK;
	exception.setFunc("TestShell");
	DeviceMDCh* pTarget = Glo::my()->getTarget();
	DeviceMDCh* pEtalon = Glo::my()->getEtalon();
	DeviceMDCh* pEtalon2 = Glo::my()->getEtalon2();	

	if( ! CheckDevicesTypesOk()) 		
		exception.eject("устройства не найдены");

	// Инициализация, конфигурирование и запуск устройств + дамп и лог
	errors = 0;
	TestInFact();	

	if(!!errors) 
		ret_val = RES_ERROR;
	
	//// Сброс устройств
	//pTarget->reset();
	//pEtalon->reset();
	//pEtalon2->reset();

	return ret_val;
}

bool Testing::CheckDevicesTypesOk()
{  
  return (Glo::my()->getTarget()->isOpen() && Glo::my()->getEtalon()->isOpen());
}

std::string 
Testing::ToFormFileName()
{
	std::string extension;
	extension += (launchParams.curChannel == CUR_CH_A) ? "_a" : "_b";
	extension += (launchParams.onLine) ? "_online" : "_offline";
	extension += ".txt";
	return extension;
}

void 
Testing::TestInFact()
{
	dumpParams.Reset();
	FilesOfSerial* pFiles = Glo::my()->getFiles();
	if(pFiles) {
		debug_ok = pFiles->ofdat;
		dump = pFiles->dump;
	}

	DeviceMDCh* pTarget = Glo::my()->getTarget();
	DeviceMDCh* pEtalon = Glo::my()->getEtalon();
	DeviceMDCh* pEtalon2 = Glo::my()->getEtalon2();	

	Mode* pModeTarget = NULL;
	Mode* pModeEtalon = NULL;
	Mode* pModeEtalon2 = NULL;

	LaunchParameters etalParams(launchParams);
	etalParams.alterSwMode = true;
	etalParams.onLine = true;
	etalParams.modeExtended = true;
	etalParams.mmFilterOff = true;

	LaunchParameters etalParams2; 
	etalParams2 = etalParams; 
	etalParams2.address = MAKE_ADDR2(etalParams2.address);

	as.titleToDump(pTarget, &launchParams);

	switch(launchParams.targetMode) { 

		case MD_BC: 
			pModeTarget = new Mode_BC(pTarget);
			pModeEtalon = new Mode_RT(pEtalon);
			pModeEtalon2 = new Mode_RT(pEtalon2);
			break;
		case MD_RT:
			pModeTarget = new Mode_RT(pTarget);
			pModeEtalon = new Mode_BC(pEtalon);
			pModeEtalon2 = new Mode_RT(pEtalon2);			
			break;
		case MD_WM:
			pModeTarget = new Mode_WM(pTarget);
			pModeEtalon = new Mode_BC(pEtalon);
			pModeEtalon2 = new Mode_Idle(pEtalon2); // пока оставлен режим ХХ
			break;
		case MD_MM:
			pModeTarget = new Mode_MM(pTarget);
			pModeEtalon = new Mode_BC(pEtalon);
			pModeEtalon2 = new Mode_RT(pEtalon2);
			etalParams2 = etalParams;
			break;
	}
	
	pModeTarget->Configuration(&launchParams);	  
	pModeEtalon->Configuration(&etalParams);	
	pModeEtalon2->Configuration(&etalParams2);
	
	if(debug_ok) {		  
		pModeTarget->Dump(dumpParams.dump_target_before);
		pModeEtalon->Dump(dumpParams.dump_etalon_before);		  
		pModeEtalon2->Dump(dumpParams.dump_etalon2_before);
	}

	pModeTarget->Start();
	if(launchParams.targetMode != MD_BC) 
			pModeEtalon->Start();

	as.SimpleWait();	  		  

	if(debug_ok) {
		pModeTarget->Dump(dumpParams.dump_target_after);
		pModeEtalon->Dump(dumpParams.dump_etalon_after);
		pModeEtalon2->Dump(dumpParams.dump_etalon2_after);

		pModeTarget->SaveToFile();
		pModeEtalon->SaveToFile();
		pModeEtalon2->SaveToFile();
	}

	// Сравнение данных, чтение BSW, LB 
	errors = as.CheckForErrors(&launchParams, Glo::my()->getArray());
	if(pFiles) {		
		dump = pFiles->dump || (!!errors && pFiles->dumpOnlyError);
	}

	delete pModeTarget;
	delete pModeEtalon;
	delete pModeEtalon2;

	if(dump) 
		WriteDump();


}


void  Testing::WriteDump() 
{
	QString part = LINE_DASH;
	
	if(!dumpParams.dump_target_before.isEmpty()) {
		as.saveString += part;
		as.saveString += " ЦУ : дамп ОЗУ/регистров ЦУ до запуска:\n";
		as.saveString += part;
		as.saveString += dumpParams.dump_target_before + "\n";
		as.saveString += part;
	}
	if(!dumpParams.dump_etalon_before.isEmpty()) {
		as.saveString += part;
		as.saveString += " ЭУ : дамп ОЗУ/регистров ЭУ до запуска:\n";
		as.saveString += part;
		as.saveString += dumpParams.dump_etalon_before + "\n";
		as.saveString += part;
	}
	if(!dumpParams.dump_etalon2_before.isEmpty()) {
		as.saveString += part;
		as.saveString += " ЭУ-2 : дамп ОЗУ/регистров ЭУ-2 до запуска:\n";
		as.saveString += part;
		as.saveString += dumpParams.dump_etalon2_before + "\n";
		as.saveString += part;
	}
	if(!dumpParams.dump_target_after.isEmpty()) {
		as.saveString += part;
		as.saveString += " ЦУ : дамп ОЗУ/регистров ЦУ после запуска:\n";
		as.saveString += part;
		as.saveString += dumpParams.dump_target_after + "\n";
		as.saveString += part;
	}
	if(!dumpParams.dump_etalon_after.isEmpty()) {
		as.saveString += part;
		as.saveString += " ЭУ : дамп ОЗУ/регистров ЭУ после запуска:\n";
		as.saveString += part;
		as.saveString += dumpParams.dump_etalon_after + "\n";
		as.saveString += part;
	}
	if(!dumpParams.dump_etalon2_after.isEmpty()) {
		as.saveString += part;
		as.saveString += " ЭУ -2 : дамп ОЗУ/регистров ЭУ-2 после запуска:\n";
		as.saveString += part;
		as.saveString += dumpParams.dump_etalon2_after + "\n";
		as.saveString += part;
	}
}

bool Testing::stopTesting(void)
{
	return false;
}

QString Testing::GetLastStrErr(void)
{
	return QString();
}





