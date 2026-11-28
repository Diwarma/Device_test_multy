// Mode_WM.cpp: implementation of the Mode_WM class.
//
//////////////////////////////////////////////////////////////////////


#include "Mode_WM.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif


Mode_WM::Mode_WM(DeviceMDCh* pdev) : Mode(pdev, "режим СМ(словный монитор)", MD_WM)
{

}

Mode_WM::~Mode_WM()
{

}

bool Mode_WM::writeBlockMsg(ADDR Begin, size_t Size){
	return false;
}

bool 
Mode_WM::Configuration(LaunchParameters* params)
{
	return !!LoadStart(params);
}

int Mode_WM::LoadStart(LaunchParameters* params)
{
	exception.setFunc("LoadStart");
	ERR_CODE er = 0;

	for (int i = 0; i < 0xfff; i++) {
		er = device_->sc_AddRam(i, 0);
		if (er)
			exception.eject("sc_AddRam", er);
	}
	er = device_->sc_WriteAddRam();
	if (er)
		exception.eject("sc_WriteAddRam", er);

	bool isTarget = (device_->getRole() == ROLE_TD);

// Программный сброс
	if (er = device_->sc_WriteReg(AN_COMMAND, 0x0001))
		exception.eject("WriteReg COMMAND", er);

// Включение расширенного режима работы ОУ
	if (er = device_->sc_AddReg(AN_CONFIG3, 0x8000))
		exception.eject("WriteReg CONFIG3", er);
// Включение
	if (er = device_->sc_AddReg(AN_CONFIG1, 0x4000))
		exception.eject("WriteReg CONFIG1", er);
// Инициализация IMR	
	//	cash_CashInterruption(hd);	
	if (er = device_->sc_WriteRam(0x0100, 0))
		exception.eject("sc_WriteRam 0x0100", er);
	//	cash_CashWorkResumption(hd);
	if(params->modeExtended)
		SetFrequency();
// CFG6_
	if(isTarget) {
		er = device_->sc_AddReg(AN_CONFIG6, Glo::my()->getTune()->exParams.cfg6_.word);// Config 6
		if(er) exception.eject("WriteReg CONFIG6", er);
	}

	er = device_->sc_WriteAllRegs();
	if (er) exception.eject("sc_WriteAllRegs", er);

	emit write("/******* Режим СМ (словный монитор)  *******/\n\n", 0);

// Программный старт
	if (er = device_->sc_WriteReg(AN_COMMAND, 0x0002))
		exception.eject("WriteReg COMMAND", er);

	//FillValidateMess(channel);
	
	WORD reg[0x27];
	device_->sc_ReadAllRegs();
	for (int i = 0; i < 0x27; i++)
		reg[i] = device_->sc_GetReg(i);

	return 0;
}

QString Mode_WM::ConvertWM(WORD word, WORD id, int number)
{
	static int k = 0;
	static int c = 0;
	QString  str, str1, zag, dop; //decode;
//	int count = 0;

	WORD mc = 0, cd = 0, channel = 0, com = 0;
	WORD er = 0, brcst = 0, wf = 0, error = 0;

	mc = id & 0x0001;
	cd = id & 0x0002;
	channel = id & 0x0004;
	com = id & 0x0008;
	er = id & 0x0010;
	brcst = id & 0x0020;
	wf = id & 0x0080;

	if(!wf || er) error = 1;

	if(!cd)
		{ 
		if(k) str1 = "\r\n";
		dop = QString("*************** Сегмент # %1 *************** Пауза = %2 мкс\r<br>").arg(counter++).arg(HIBYTE(id)/2);
		str1 += dop;
		}
//	decode = QString("%s ")
	if(com) 
		{
		if(!k && cd && !c) zag = "\r\n";
		dop = QString("%1: COM = %2  ID = %3 (%4) \r<br>")
						.arg(channel ? 'B' : 'A')
						.arg(word, 4, 16, QLatin1Char('0')).arg(id, 4, 16, QLatin1Char('0'))
						.arg(error ? "ERROR" : "OK!");
		zag += dop;
		c = 1;
		k = 0;
		}
	else
	{
	if(!k && c)	zag = QString("   DATA   %1:%2(%3)%4").arg(channel ? 'B' : 'A')
								.arg(word, 4, 16, QLatin1Char('0')).arg(id, 4, 16, QLatin1Char('0')).arg(error ? "-E" : "  ");
	else if(!k) zag = QString("          %1:%2(%3)%4").arg(channel ? 'B' : 'A')
								.arg(word, 4, 16).arg(id, 4, 16, QLatin1Char('0')).arg(error ? "-E" : "  ");														  
	else zag = QString("  %1:%2(%3)%4").arg(channel ? 'B' : 'A')
								.arg(word, 4, 16, QLatin1Char('0')).arg(id, 4, 16, QLatin1Char('0')).arg(error ? "-E" : "  ");														  
	k++;
	if(k >= 4) {k=0; zag +="\r\n";}
	c = 0;
	}

	str += str1 + zag; 

	return str;

}

bool Mode_WM::writeNewMsg(){
	return false;
}

bool Mode_WM::Recording(QTextStream* parc, size_t count)
{
	exception.setFunc("Recording");
	ERR_CODE er=0;  
	bool ret = true;
	counter = 1;

	WORD cnt = device_->sc_ReadReg(AN_DATA_STACK_ADDRESS);
  
	WORD* tb = new WORD [cnt + 2];

	if(device_->sc_ReadRamBlock(0, cnt + 2, *tb) && cnt != 0) {
		QString  str;
		str = QString("sc_ReadRamBlock from 0x0000 size=%1").arg(cnt + 2, 5, 16);
		exception.eject(str.toStdString(), er);
	}

	QString  str("/******* Режим СМ (словный монитор)  *******/\n\n");	

	WORD word, id;
	try {
		(*parc) << (str);
		for (int i = 0; i < cnt; i += 2) {
			word = tb[i];
			id = tb[i + 1];
			(*parc) << (ConvertWM(word, id, i/2));
		}
	}
	catch(ExCh e) {
		delete [] tb;
		throw e;
	}

	delete [] tb;

	return ret;
}


QString  
Mode_WM::MessageTrace(WORD beginMessInRAM, size_t sizeInWord, size_t numMess)
{
	QString  value;
	ERR_CODE er = 0;
	size_t size = 2 * sizeInWord;
	value = QString("адрес: 0x%1 слов в ОЗУ: %2\n").arg(beginMessInRAM, 4, 16).arg(size);
	if (er = device_->sc_callRamBlock(beginMessInRAM, size))
		exception.eject("sc_callRamBlock", er);
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	for (WORD i = beginMessInRAM; i < (beginMessInRAM + size); i += 2) {
		WORD word = device_->sc_getRam(i);
		WORD id = device_->sc_getRam(i + 1);
		value += ConvertWM(word, id, i/2);
	}
	return value;
}


void 
Mode_WM::Dump(QString & out)
{
	if(! device_->isOpen())
		return;
	Mode::DumpReg(out);
	Mode::DumpRam(out, 0x0, 0x7FF, 32, "ОЗУ в формате: 1.Принятое слово. 2.ID слова.");
}

