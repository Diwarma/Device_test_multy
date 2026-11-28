#include "Mode.h"

#include "includer.h"
#include "qthread.h"
#include "qbuffer.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif


Mode::Mode(DeviceMDCh* pdev, QString  mode, MODES_DEVICE md, QObject *obj) :
	QObject(obj),
	exception(mode.toStdString()),
	mode_(md)
{
	device_ = pdev;
}

Mode::~Mode()
{

}

void Mode::Start()
{
	exception.setFunc("Start");
	ERR_CODE er;
	if(er = device_->sc_WriteReg(AN_COMMAND, 2))// Start
		exception.eject("COMMAND", er);
}

void Mode::Stop()
{
	exception.setFunc("Stop");
	ERR_CODE er;
	if (er = device_->sc_WriteReg(AN_COMMAND, 1))
		exception.eject("COMMAND", er);
}

bool 
Mode::SaveFormatMessage(QString& strOut, BlockOfStack block, int count_mess)
{
	return false;
}

QString  Mode::GetTypeMess(int mode, WORD BSW, WORD command)
{
	QString  str, dop;
	if((mode == MODE_RT) || /*(mode == MODE_RT2) ||*/ (mode == MODE_MM))
	  {
	  if(BSW & 0x0800) str = "RT->RT (RECIEVE)";
		else
		{
			if(IS_MODE_CODE(command)) { str = "MODECODE : "; str += Utilitarian::MCtoStr(command);}
			else
			{
			if(IS_TRANSMIT(command)) str = "RT->BC";
			else str = "BC->RT";
			}
		}
	  }

	if((command & 0xF800) == 0xF800) dop = " BROADCAST";
	str += dop;

	return str;
}


bool Mode::IS_MODE_CODE(WORD x)
{
		if(((x & 0x03E0) == 0x03E0) || ((x & 0x03E0) == 0)) return true;
			else return false;
}


bool Mode::SetFrequency()
{
	if(!device_->isOpen())
		return false;
	bool ret_val = true;
	ERR_CODE er=0;
	exception.setFunc("SetFrequency");
	CLOCK_OF_DEVICE freq;
	int find = 0;
	WORD temp = 0;

	freq = device_->getClock();
	find++;

	er = device_->sc_WriteReg(AN_EXTERNAL_CDIVIDER, AN_CLOCK_16MHz1);
	if(er)
		exception.eject("sc_WriteReg", er);
	
	switch(freq) {
		case CLOCK_12MHz : temp = 0x8000; break;
		case CLOCK_16MHz : temp = 0; break;
		default: ret_val = false;
	}

	er = device_->sc_WriteReg(AN_CONFIG3, device_->sc_ReadReg(AN_CONFIG3) | 0x8000);
	if(er)
		exception.eject("sc_AddReg CONFIG3", er);
	
	WORD adding = device_->sc_ReadReg(AN_CONFIG5) & (~0x803F);
	er = device_->sc_WriteReg(AN_CONFIG5, adding | temp);
	if(er)
		exception.eject("sc_AddReg CONFIG5", er);
				
	return ret_val;
}

////////////////////////////////////////////////////////////////

bool Mode::writeNewMsg(){
	return false;
}

void Mode::writeToConsole(){
	if (!device_->isOpen())
		return;

	exception.setFunc("writeToConsole");

	if (!writeNewMsg())
		emit write("\nОшибка записи трассы в консоль!\n", true);

	return;
}

bool Mode::SaveToFile(bool rounding, bool append)
{
	if(!device_->isOpen())
		return false;
	bool ret_val = false;
	QString  filename;
	// Определяем файл для сохранения трассы
	FilesOfSerial* pFiles = Glo::my()->getFiles();
	if(pFiles) {
		switch(getMode()) {
		case MD_BC : if(pFiles->bc)
						 filename = pFiles->bcTrace; 
			break;
		case MD_RT : if(pFiles->rt)
						 filename = pFiles->rtTrace; 
			break;
		case MD_MM : if(pFiles->mm)
						 filename = pFiles->mmTrace; 
			break;
		case MD_WM : if(pFiles->wm)
						 filename = pFiles->wmTrace; 
			break;
		}
	}

	if(filename.isEmpty())
		return false;

	QFile file(filename);
	//CFileException fexc;
	exception.setFunc("SaveToFile");
	int counter_opening = 0;
	while(!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
		QString  s, s1;
		s = QString("Файл %1 не может быть открыт. Код ошибки -.").arg(filename);
		counter_opening ++;
		Log::getLog()->rec(s.toStdString());
		s1 = QString("Попытка открытия № %1").arg(counter_opening);
		Log::getLog()->rec(s1.toStdString());
		if(counter_opening > 20)
			exception.eject((s + s1).toStdString());
		QThread::msleep(40);
	}
/*	catch(CFileException* pe) {
		QString  s;
		s = QString("Файл: %s вызвал исключение CFileException при открытии (код ошибки = %d). ", \
					pe->m_strFileName, pe->m_cause);
		MessageBox(::AfxGetMainWnd()->m_hWnd, s, "Исключение", MB_ICONEXCLAMATION);
		pe->Delete();
		return false;
	}*/
			
	QTextStream arc(&file);
	arc.setCodec("UTF-8");
	
	if(!Recording(&arc, (rounding ? Glo::my()->getMessForLooping()->size() : Glo::my()->getArray()->size())))
			arc << ("\nОшибка записи трассы в файл !\n");
	
	file.close();

	return ret_val;
}

void Mode::DumpReg(QString & str)
{
	if(!device_->isOpen())
		return;
	device_->sc_ReadAllRegs();

	QString  tmp = "(REGS)\n";
	tmp = QString("(%1) INT_MASK       = 0x%2	  (%3) FRAME_REMAIN   = 0x%4	\n")
			.arg(AN_INTERRUPT_MASK)
			.arg(device_->sc_GetReg(AN_INTERRUPT_MASK), 4, 16, QLatin1Char('0'))
			.arg(AN_FRAME_TIME_REMAINING)
			.arg(device_->sc_GetReg(AN_FRAME_TIME_REMAINING), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) CONFIG1        = 0x%2	  (%3) MESS_REMAIN    = 0x%4    \n")
		.arg(AN_CONFIG1)
		.arg(device_->sc_GetReg(AN_CONFIG1), 4, 16, QLatin1Char('0'))
		.arg(AN_MESSAGE_TIME_REMAINING)
		.arg(device_->sc_GetReg(AN_MESSAGE_TIME_REMAINING), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) CONFIG2        = 0x%2	  (%3) BC_RT_MT       = 0x%4	\n")
		.arg(AN_CONFIG2)
		.arg(device_->sc_GetReg(AN_CONFIG2), 4, 16, QLatin1Char('0'))
		.arg(AN_BC_FRAME_TIME)
		.arg(device_->sc_GetReg(AN_BC_FRAME_TIME), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) COMMAND        = 0x%2	  (%3) RT_STATUS_WORD = 0x%4	\n")
		.arg(AN_COMMAND)
		.arg(device_->sc_GetReg(AN_COMMAND), 4, 16, QLatin1Char('0'))
		.arg(AN_RT_STATUS_WORD)
		.arg(device_->sc_GetReg(AN_RT_STATUS_WORD), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) CTRL_WORD      = 0x%2	  (%3) RT_BIT_WORD    = 0x%4	\n")
		.arg(AN_CONTROL_WORD)
		.arg(device_->sc_GetReg(AN_CONTROL_WORD), 4, 16, QLatin1Char('0'))
		.arg(AN_RT_BIT_WORD)
		.arg(device_->sc_GetReg(AN_RT_BIT_WORD), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) TIME_TAG       = 0x%2	  (%3) CONFIG6        = 0x%4	\n")
		.arg(AN_TIME_TAG)
		.arg(device_->sc_GetReg(AN_TIME_TAG), 4, 16, QLatin1Char('0'))
		.arg(AN_CONFIG6)
		.arg(device_->sc_GetReg(AN_CONFIG6), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) INT_STATUS     = 0x%2	  (%3) EXT_CONFIG     = 0x%4	\n")
		.arg(AN_INTERRUPT_STATUS)
		.arg(device_->sc_GetReg(AN_INTERRUPT_STATUS), 4, 16, QLatin1Char('0'))
		.arg(AN_EXTERNAL_CONFIG)
		.arg(device_->sc_GetReg(AN_EXTERNAL_CONFIG), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) CONFIG3        = 0x%2	  (%3) EXT_RT_ADDRESS = 0x%4	\n")
		.arg(AN_CONFIG3)
		.arg(device_->sc_GetReg(AN_CONFIG3), 4, 16, QLatin1Char('0'))
		.arg(AN_EXTERNAL_RT_ADDRESS)
		.arg(device_->sc_GetReg(AN_EXTERNAL_RT_ADDRESS), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) CONFIG4        = 0x%2	  (%3) EXT_CDIVIDER   = 0x%4	\n")
		.arg(AN_CONFIG4)
		.arg(device_->sc_GetReg(AN_CONFIG4), 4, 16, QLatin1Char('0'))
		.arg(AN_EXTERNAL_CDIVIDER)
		.arg(device_->sc_GetReg(AN_EXTERNAL_CDIVIDER), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) CONFIG5        = 0x%2	  (%3) EXT_FLOG_ID    = 0x%4	\n")
		.arg(AN_CONFIG5)
		.arg(device_->sc_GetReg(AN_CONFIG5), 4, 16, QLatin1Char('0'))
		.arg(AN_EXTERNAL_FLOG_ID)
		.arg(device_->sc_GetReg(AN_EXTERNAL_FLOG_ID), 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("(%1) DATASTCK_ADDR = 0x%2	\n")
		.arg(AN_DATA_STACK_ADDRESS)
		.arg(device_->sc_GetReg(AN_DATA_STACK_ADDRESS), 4, 16, QLatin1Char('0'));
	str += tmp;
	str += "\n";

}


void Mode::DumpRam(QString & str, WORD begin, WORD end, size_t columns, const QString & nameLocale)
{
	#define MAX_NUM_COLUMNS 24
	ERR_CODE ok = 0;
	if(!device_->isOpen())
		return;
	QString  tmp;
	tmp = QString("(RAM)\"%1\", адреса с 0x%2 по 0x%3 \n")
		.arg(nameLocale)
		.arg(begin, 4, 16, QLatin1Char('0'))
		.arg(end, 4, 16, QLatin1Char('0'));
	str += tmp;

	if(columns > MAX_NUM_COLUMNS)
		columns = MAX_NUM_COLUMNS;

	WORD buf[MAX_NUM_COLUMNS];
	bool brk = false;
	
	ok = device_->sc_callRamBlock(begin, end - begin + 1);
	ok = device_->sc_readCallRam();
	for (size_t i = begin; i <= end; i += columns) {
		QString  cl;
		size_t Size = i + columns <= end ? columns : end - i + 1;
		ok = device_->sc_getRamBlock(i, Size, buf);
		tmp = QString("0x%1 :   ").arg(i, 5, 16, QLatin1Char('0'));
		if(!ok) {
			for (size_t c = 0; c < columns; c++) {
				cl = QString(" %1 ").arg(buf[c], 4, 16, QLatin1Char('0'));
				tmp += cl;
				if(brk)
					if(c >= end - i)
						break;

			}
			tmp += "\n";
			str += tmp;
		}
		else {			
			tmp += QString("  RAM read error! (ANLIB_ERROR#%1)\n").arg(ok);
			str += tmp;
		}
	}
	str += "\n";	
}

WORD 
Mode::Reg(WORD number)
{
	return device_->sc_ReadReg(number);
}


bool 
Mode::Reg(WORD number, WORD value)
{
	return device_->sc_WriteReg(number, value);
}

TypeOfMess Mode::getType(WORD bsw, WORD cmd)
{
	TypeOfMess type(UNDEF);
	if(bsw & 0x0800) 
		type = IS_BROADCAST(cmd) ? RT_RT_BROAD : RT_RT;
	else if(IS_MODE_CODE(cmd)) {

		if(CODE(cmd) < 15) 
			type = (IS_BROADCAST(cmd)) ? MC_BROAD : MC;

		else if(CODE(cmd)) {

			if(IS_BROADCAST(cmd)) 
				type = MC_DATA_BROAD;

			else {
				if(IS_TRANSMIT(cmd))
					type = MC_DATA_TX;
				else
					type = MC_DATA_RX;
			}
		}
	}
	else {
		if(IS_TRANSMIT(cmd)) 
			type = RT_BC;
		else 
			type = 	IS_BROADCAST(cmd) ? BC_RT_BROAD : BC_RT;		
	}

	return type;
}


QString   
Mode::DecodeBSW(WORD bsw)
{
	return QString ("- - -");
}

QString 
Mode::DecodeCW(WORD cw)
{
	QString retVal = QString("%1 (%2-%3-%4-%5)") \
		.arg(cw, 4, 16, QLatin1Char('0'))
		.arg(ADDRESS(cw))
		.arg(IS_TRANSMIT(cw)?"T":"R")
		.arg(SUBADDR(cw))
		.arg(WC_CODE(cw));	
	retVal.toUpper();
	return retVal;
}

QString 
Mode::DecodeSW(WORD sw)
{
	QString retVal = QString("%1 (%2-%3h)") \
		.arg(sw, 4, 16, QLatin1Char('0'))
		.arg(ADDRESS(sw))
		.arg(BITS_STATUS(sw), 3, 16, QLatin1Char('0'));
	retVal.toUpper();
	return retVal;
}