#include "Transmitter.h"
#include "Mode_BC.h"
#include "Mode_RT.h"
#include "Mode_WM.h"
#include "Mode_MM.h"
#include "ce.hpp"


#define MB(c) LAS(c)

Transmitter::Transmitter(QDialog* pDlg):
	BaseOfThread(pDlg),
	currentChannel(CUR_CH_A),
	pArr(NULL),
	block_ers(0)
{
//	errors = 0;
	global_ers = 0;
	errors = 0;
	valData[0] = 0x8000;
	valData[1] = 0x7FFF;
	valData[2] = 0x0000;
	valData[3] = 0xFFFF;
	valData[4] = 0x5555;
	valData[5] = 0xAAAA;
	valData[6] = 0x0001;

	if(pDial) {
		tuning = *Glo::my()->getTuneTT();
		pArr = Glo::my()->getArrayTT();
	}

	exception.set(ExCh::MODULE, "Transmitter");
}

Transmitter::~Transmitter(void)
{

}


void 
Transmitter::start(void)
{

	timebegin = QTime::currentTime();
	try{
		LAS("* Начало тестирования : " + as.GetTime());
		ParametrsTestingOnScreen();
		startTesting();
	}
	catch(ExCh e)
	{
		QString str;
		str = QString("%1 %2").arg(e.noError ? "" : "Ошибка: ").arg(e.out().c_str());
		block_ers ++;
		LAS(str, true);				
	}
	catch(...) {
		//MessageBox(::AfxGetMainWnd()->m_hWnd,  "Обнаружена ошибка (исключение)", "!!!", MB_ICONERROR);
		Log::getLog()->rec("Необрабатываемое исключение в ф-ции Transmitter::start !");		
	}
}



void
Transmitter::startTesting(void)
{
	int numbersRounds = 1;

	Assistive as;
	as.checkSAs(tuning.sa1, tuning.sa2);

	if(tuning.diapason) 
	  numbersRounds = abs(tuning.sa2 - tuning.sa1) + 1;
	
	if(!pArr)
		exception.eject("Не сформирован кадр из сообщений!");

	if(tuning.channel == ECHANNEL_AB || tuning.channel == ECHANNEL_A) {
		launchParams.curChannel = CUR_CH_A;
		StartSATesting(numbersRounds);
	}
	if(tuning.channel == ECHANNEL_AB || tuning.channel == ECHANNEL_B) {
		launchParams.curChannel = CUR_CH_B;
		StartSATesting(numbersRounds);
	}

	OnStopTestingReport();
}


void 
Transmitter::StartSATesting(size_t numberRounds)
{
	for(size_t indx=0; indx<ALL_DATA_SET; indx++) {	
		QString str;
		str = QString("* Тестирование с набором данных из слов - 0х%1, канал %2:") 
					.arg(valData[indx], 4, 16, QLatin1Char('0'))
					.arg((launchParams.curChannel == CUR_CH_A) ? "А" : "Б");
		LAS(str);
		block_ers = 0;
		FillArrayDatas(*pArr, valData[indx]);
		launchParams.sa = as.GetInitialValueOfSA(&tuning);
		for(size_t i=0; i<numberRounds; i++)  { //по подадресам
			StartSATest(i + 1);
			launchParams.sa ++;
		}
		BlockResultOnScreen(valData[indx]);
	}
}


void 
Transmitter::StartSATest(size_t number)
{
	launchParams.address = tuning.address;
	launchParams.onLine = true;
	launchParams.messageKnowsOwnChannel = true;
	launchParams.modeExtended = true;
	launchParams.alterSwMode = false;
	launchParams.timeMess = 0;
	launchParams.targetMode = MD_BC;

	if(stopped) {	
		
		OnStopTestingReport();	
		ReactionToStopButton();	
	}

	QString str;
	RESULT res;
	try {

		res = TestShell();
		str = WriteOnScreenErrorForSA(number, res);
	}
	catch(ExCh e) {

		QString stmp;
		str = QString("%1. Канал %2, ПА=%3   Результат тестирования :  ОШИБКА (выброшено исключение):")
					.arg(number, 2, 10)
					.arg((launchParams.curChannel == CUR_CH_A) ? "А" : "Б")
					.arg(launchParams.sa);
		LAS(str, true);
		str = QString("        - %1").arg(e.out().c_str());
		LAS(str, true);
		block_ers ++;
		return;
	}

	LAS(str, res == RES_OK ? false : true);	
}


RESULT 
Transmitter::TestShell()
{
	RESULT ret_val = RES_OK;
	exception.setFunc("TestShell");
	DeviceMDCh* pTarget = Glo::my()->getTarget();
	DeviceMDCh* pEtalon = Glo::my()->getEtalon();
	DeviceMDCh* pEtalon2 = Glo::my()->getEtalon2();	

	// Инициализация, конфигурирование и запуск устройств + дамп и лог
	RunTest();

	errors = 0;
	// Сравнение данных, чтение BSW, LB 
	errors = as.CheckForErrors(&launchParams, pArr);

	if(!!errors) 
		ret_val = RES_ERROR;
	
	// Сброс устройств
	//pTarget->reset();
	//pEtalon->reset();
	//pEtalon2->reset();

	return ret_val;
}


void 
Transmitter::RunTest()
{
	const QString targetName = "target_tt.txt";
	const QString etalonName = "etalon_tt.txt";
	const QString etalon2Name = "etalon2_tt.txt";

	DeviceMDCh* pTarget = Glo::my()->getTarget();
	DeviceMDCh* pEtalon = Glo::my()->getEtalon();
	DeviceMDCh* pEtalon2 = Glo::my()->getEtalon2();	

	Mode_BC modeTarget(pTarget);
	Mode_RT modeEtalon(pEtalon);
	Mode_RT modeEtalon2(pEtalon2);

	LaunchParameters etalParams(launchParams);
	etalParams.alterSwMode = true;
	etalParams.onLine = true;
	etalParams.modeExtended = true;
	etalParams.mmFilterOff = true;

	LaunchParameters etalParams2; 
	etalParams2 = etalParams; 
	etalParams2.address = MAKE_ADDR2(etalParams2.address);

	as.titleToDump(pTarget, &launchParams);
		
	modeTarget.UniversalLoadBC(&launchParams, *pArr);	  
	modeEtalon.Configuration(&etalParams);	
	modeEtalon2.Configuration(&etalParams2);
	
	modeTarget.Start();

	as.SimpleWait();	  		  

	if(debug_ok) {
		modeTarget.SaveToFile();
		modeEtalon.SaveToFile();
		modeEtalon2.SaveToFile();
	}
}



void 
Transmitter::OnStopTestingReport()
{
	FilesOfSerial* pFiles = Glo::my()->getFiles();
	if(pFiles && pFiles->ofdat)
		as.WriteSaveString(pFiles->ofdatFile);
	QString tots;
	LAS("*** Результирующий список по тестам  : ");
	for(size_t i=0; i<generalResults.size(); i++)
		LAS(generalResults[i].desc, generalResults[i].isError);
	QString hs;
	hs = QString("Обнаружено ошибок в тестах : %1").arg(global_ers);
	LAS(hs);
	QTime timeend = QTime::currentTime();
	//CTimeSpan s = timeend - timebegin;
	LAS("* Окончание тестирования : " + as.GetTime());	
	LAS(" ...");
	hs = QString("Результат тестирования : %1 (Ошибок : %2).")
		.arg(global_ers ? "Тесты не пройдены" :	"Тесты пройдены").arg(global_ers);
	LAS(hs);
	QString strt = as.DecodeTime(as.DiffTimes(timebegin, timeend));
	LAS(" (общее время тестирования : " + strt +" )");		
	
}


QString Transmitter::WriteOnScreenErrorForSA(size_t number, RESULT i)
{
  QString ret_val, sres, ne;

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
  
	global_ers += errors;
	block_ers += errors;
	ne = QString("( ошибок : %1 )").arg(errors);
	ret_val = QString("%1. канал %2, ПА=%3  :  %4    %5 ") 
					.arg(number, 2, 10)
					.arg((launchParams.curChannel == CUR_CH_A) ? "А" : "Б")
					.arg(launchParams.sa, 2, 10)
					.arg(ne)
					.arg(sres);
  
   return ret_val;
}



void 
Transmitter::FillArrayDatas(MessagesArray& arr, WORD value)
{
	for(size_t i=0; i<arr.size(); i++)
		arr[i]->fillDataBlock(value);
}

void
Transmitter::ParametrsTestingOnScreen()
{
	LAS("** Параметры запуска:");
	LAS(QString("1. Сообщений в кадре : %1 ").arg((pArr != 0) ? pArr->size() : 0));
	LAS(QString("2. Число тестов в блоке : %1 ").arg(as.GetNumberRoundsForSA(&tuning)));
	LAS("");
}

void 
Transmitter::BlockResultOnScreen(WORD data)
{

	QString str, stmp1, stmp2, gen;
	stmp1 = QString(" %1").arg((block_ers==0) ? RES_NORMA : RES_FAIL);
	stmp2 = QString("( ошибок - %1 )").arg(block_ers);
	str = QString("** Итог по каналу %1, СД = 0x%2  :   %3    %4") 								
					.arg((launchParams.curChannel == CUR_CH_A) ? "А" : "Б")
					.arg(data, 4, 16, QLatin1Char('0'))
					.arg(stmp2)
					.arg(stmp1);
	gen = QString("    %1: \tСД= 0x%2\t  - %3  %4")
					.arg((launchParams.curChannel == CUR_CH_A) ? "А" : "Б")
					.arg(data, 4, 16, QLatin1Char('0'))
					.arg(stmp1)
					.arg(stmp2);
	bool wasErr = block_ers != 0;
	GEN_RESULT gr;
	gr.desc = gen;
	gr.isError = wasErr;
	generalResults.push_back(gr);
	LAS(str, wasErr);
	LAS("");
}