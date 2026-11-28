#include "Mode_MM.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#define new DEBUG_NEW
#endif

Mode_MM::Mode_MM(DeviceMDCh* pdev) : Mode(pdev, "режим МС(монитор сообщений)", MD_MM) {

}

Mode_MM::~Mode_MM(){

}

bool Mode_MM::Configuration(LaunchParameters* params){
	return !!LoadStart(params);
}

// Не может работать в нерасширенном режиме, но ext_mode оставлен для однообразности!
int Mode_MM::LoadStart(LaunchParameters* params){
	exception.setFunc("LoadStart");
	ERR_CODE er = 0;
	WORD em = 0x8000;// ext_mode ? 0x8000 : 0;
	bool isTarget = (device_->getRole() == ROLE_TD);

	for (int i = 0; i < 0xfff; i++) {
		er = device_->sc_AddRam(i, 0);
		if (er)
			exception.eject("sc_AddRam", er);
	}
	er = device_->sc_WriteAddRam();
	if (er)
		exception.eject("sc_WriteAddRam", er);

// Программный сброс
	if (er = device_->sc_WriteReg(AN_COMMAND, 0x0001))
		exception.eject("WriteReg COMMAND", er);
// Включение расширенного режима работы ОУ & config
	if (er = device_->sc_AddReg(AN_CONFIG3, em))
		exception.eject("WriteReg CONFIG3", er);
	if (er = device_->sc_AddReg(AN_CONFIG3, em | 0x0D00))
		exception.eject("WriteReg CONFIG3", er);
// CONFIG1	
	if (er = device_->sc_AddReg(AN_CONFIG1, 0x5000))
		exception.eject("WriteReg CONFIG3", er);
// pointers
	if (er = device_->sc_AddRam(0x0102, 0x0400))
		exception.eject("WriteRam 0x0102", er);
	if (er = device_->sc_AddRam(0x0103, 0x0800))
		exception.eject("WriteRam 0x0103", er);
// Инициализация поисковой таблицы
	WORD Val = params->mmFilterOff ? 0 : 0xffff;
	for (int i = 0; i < 128; i++) {
		if (device_->sc_AddRam(0x0280 + i, Val))
			exception.eject("sc_AddRam", er);
	}
// CONFIG2
	if (er = device_->sc_AddReg(AN_CONFIG2, 0x0010))
		exception.eject("WriteReg CONFIG2", er);
// IMR	?
	if (er = device_->sc_AddReg(AN_INTERRUPT_MASK, 0x0001))
		exception.eject("WriteReg INTERRUPT_MASK", er);
// CFG6_
	if(isTarget) {
		er = device_->sc_AddReg(AN_CONFIG6, Glo::my()->getTune()->exParams.cfg6_.word);// Config 6
		if(er) exception.eject("WriteReg CONFIG6", er);
	}
	er = device_->sc_WriteAddRam();
	if (er) exception.eject("sc_WriteAddRam", er);
	er = device_->sc_WriteAllRegs();
	if (er) exception.eject("sc_WriteAllRegs", er);
	
	if(params->modeExtended)
		SetFrequency();
// Программный старт
	if (er = device_->sc_WriteReg(AN_COMMAND, 0x0002))
		exception.eject("sc_WriteReg COMMAND", er);

	//FillValidateMess(channel);
	
	WORD reg[0x27];
	device_->sc_ReadAllRegs();
	for (int i = 0; i < 0x27; i++)
		reg[i] = device_->sc_GetReg(i);

	return 0;
}

bool Mode_MM::writeNewMsg(){
	if (!device_->isOpen())
		return false;
	exception.setFunc("writeNewMsg");

	bool result = true;
	WORD Buf[0x120];
	WORD temp = device_->sc_ReadRam(0x102);

	ERR_CODE er = device_->sc_ReadRamBlock(MsgPtr, 0x120, Buf);

	WORD reg[0x27];
	device_->sc_ReadAllRegs();
	for (int i = 0; i < 0x27; i++)
		reg[i] = device_->sc_GetReg(i);

	result = writeBlockMsg(MsgPtr, temp - MsgPtr);
	MsgPtr = temp;

	return result;
}

bool Mode_MM::writeBlockMsg(ADDR Begin, size_t Size){
	if (!Size)
		return true;

	bool result = true;
	ERR_CODE er = 0;
	WORD ptr;
	BlockOfStack block;

	er = device_->sc_callRamBlock(Begin, Size);
	if (er) exception.eject("sc_callRamBlock", er);
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	for (int i = Begin; i < Begin + Size; i += 4) {
		ptr = device_->sc_getRam(i + 2);
		if (ptr < 0x1000){
			er = device_->sc_callRamBlock(ptr, 36);
			if (er) exception.eject("sc_callRamBlock", er);
		}
	}
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	for (int i = Begin; i < Begin + Size; i += 4) {
		block.bsw = device_->sc_getRam(i);
		block.time = device_->sc_getRam(i + 1);
		block.pointer = device_->sc_getRam(i + 2);
		block.command = device_->sc_getRam(i + 3);
		QString str;
		if (!SaveFormatMessage(str, block, 0, (i - 0x400) / 4))
			result = false;
		emit write(str, (block.bsw & 0x1000));
	}

	return result;
}

bool Mode_MM::Recording(QTextStream* parc, size_t count)
{
	exception.setFunc("Recording");
	bool ret_val = true;
	ERR_CODE er=0;
	WORD lb = 0;
	WORD temp;
	WORD bsc = 0x0400;
	BlockOfStack blk;

	temp = device_->sc_ReadRam(0x0102);

	int cnt = (temp - bsc)/4;
	
	er = device_->sc_callRamBlock(bsc, cnt * 4);
	if (er) exception.eject("sc_callRamBlock", er);
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	for (int i = 0; i < cnt; i++) {
		blk.bsw = device_->sc_getRam(bsc + i * 4);
		blk.time = device_->sc_getRam(bsc + i * 4 + 1);
		blk.pointer = device_->sc_getRam(bsc + i * 4 + 2);
		blk.command = device_->sc_getRam(bsc + i * 4 + 3);
		QString str;
		if(!SaveFormatMessage(str, blk, lb, i)) 
			ret_val = false;
		*parc << str;
	}

	return ret_val;
}

void Mode_MM::Dump(QString & out){
	if(! device_->isOpen())
		return;

	Mode::DumpReg(out);
	Mode::DumpRam(out, 0x102, 0x102, 8, "Указатели на стек и буфер области А МС");
	Mode::DumpRam(out, 0x280, 0x2FF, 4, "Таблица определения избранных сообщений МС");
	Mode::DumpRam(out, 0x400, 0x7FF, 24, "Стек команд области А МС");
	Mode::DumpRam(out, 0x800, 0xFFF, 24, "Буфер данных области А МС");
}

bool Mode_MM::SaveFormatMessage(QString& strOut, BlockOfStack block, WORD lb, int count_mess){
	QString  str, sbsw, tr_rec, strmode, sErr, sDop, sTemp;
	WORD BSW = block.bsw;
	WORD TIME = block.time;
	WORD pnt = block.pointer;
	WORD command = block.command;
	WORD command2;
	WORD status, status2;
	WORD data[36];
	bool stat1_ok = true;
	bool stat2_ok = false;
	bool rtrt_ok = false;
	device_->sc_getRamBlock(pnt, 36, data);
	
	tr_rec = (BSW & 0x2000) ? "B" : "A";
	sErr = (BSW & 0x163F) ? "ERROR! " : "OK";

	if(count_mess == 0) {
		str = QString("/******* Режим MC (монитор сообщений)  *******/<br><br>");
		//arc << (str);
		strOut += str;
	}

	str = QString("*********** MESSAGE # %1   <channel %2> ***********  - %3<br>")
		.arg(count_mess)
		.arg(tr_rec)
		.arg(sErr);
	  
	TypeOfMess type = getType(BSW, command);
	short shift = 0;
	short wordCount = WC_CODE(command);

	switch(type) {
		case BC_RT:
			status = data[wordCount + 1]; 
			break;
		case RT_BC:
			status = data[0];
			shift = 1;
			break;
		case BC_RT_BROAD:
			stat1_ok = false;
			break;
		case RT_RT:
			stat2_ok = true;
			rtrt_ok = true;
			command2 = data[0];
			status = data[1];
			shift = 2;
			status2 = data[wordCount + shift];
			break;
		case RT_RT_BROAD:
			rtrt_ok = true;
			command2 = data[0];
			status = data[1];
			shift = 2;
			break;
		case MC:
			status = data[0];
			wordCount = 0;
			break;
		case MC_BROAD:
			stat1_ok = false;
			wordCount = 0;
			break;
		case MC_DATA_TX:
			wordCount = 1;
			status = data[1];
			break;
		case MC_DATA_RX:
			wordCount = 1;
			status = data[0];
			shift = 1;
			break;
		case MC_DATA_BROAD:
			wordCount = 1;
			break;
	}

	sDop = QString("%1, TIME = %2, BSW = %3 : (%4)<br> ")
		.arg(Utilitarian::GetDescriptionOfMessageType(type))
		.arg(TIME, 4, 16, QLatin1Char('0'))
		.arg(BSW, 4, 16, QLatin1Char('0'))
		.arg(DecodeBSW(BSW));		

	str += sDop;
	sDop = QString("COM = %1").arg(DecodeCW(command));
	str += sDop;
	if(stat1_ok) {
		sDop = QString(", STAT = %1 <br>").arg(DecodeSW(status));
		str += sDop;
	}
	else {
		str += "<br>";
	}
	if(rtrt_ok) {
		sDop = QString("COM2 = %1").arg(DecodeCW(command2));
		str += sDop;
	}
	if(stat2_ok) {
		sDop = QString(", STAT2 = %1)<br>").arg(DecodeSW(status2));
		str += sDop;
	}
	else if(rtrt_ok){
		str += "<br>";
	}

	strOut += str;

	bool skip = true;
	sDop = "DATA {<br>";
	for (int i = 0; i < wordCount; i++) {
		skip = false;
		sTemp = QString("%1 ").arg(data[shift + i], 4, 16, QLatin1Char('0'));
		if (!(i % 8) && i)
			sDop += "<br>";
		sDop += sTemp;
		}
	sDop += "<br>}<br>";

	sDop += "<br>";
	if(!skip)
		strOut += sDop;

	return true;
}

QString Mode_MM::DecodeBSW(WORD bsw){
	QString  dop;
	QString  ctrl;
	if(bsw & 0x8000) dop += "EOM, ";
	if(bsw & 0x4000) dop += "SOM, ";
	if(bsw & 0x1000) dop += "ERROR, ";
	if(bsw & 0x0800) dop += "RT-RT FORMAT, ";
	if(bsw & 0x0400) dop += "FORMAT ERROR, ";
	if(bsw & 0x0200) dop += "RTO, ";
	if(bsw & 0x0100) dop += "GOOD DATA BLOCK, ";
	if(bsw & 0x0080) dop += "DATA STACK ROLLOVER,";
	//if(bsw & 0x0040) dop += "ILLEGAL COMMAND,";
	if(bsw & 0x0020) dop += "WC ERROR,";
	if(bsw & 0x0010) dop += "SYNCHRO,";
	if(bsw & 0x0008) dop += "INVALID WORD, ";
	if(bsw & 0x0004) dop += "RT-RT ERROR, ";
	if(bsw & 0x0002) dop += "RT-RT ERROR COM2, ";
	if(bsw & 0x0001) dop += "COM.WORD ERROR, ";
	int l = dop.length();
	dop.remove(l-2, 2);
	return dop;
}