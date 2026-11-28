// Mode_RT.cpp: implementation of the Mode_RT class.
//
//////////////////////////////////////////////////////////////////////



#include "Mode_RT.h"

#include "includer.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif


Mode_RT::Mode_RT(DeviceMDCh* pdev) : Mode(pdev, "режим ОУ", MD_RT)
{

}

Mode_RT::~Mode_RT()
{

}

bool 
Mode_RT::Configuration(LaunchParameters* params)
{
	if(!device_->isOpen())
		return false;
	return !!LoadRT(params);
}


int Mode_RT::LoadRT(LaunchParameters* params)
{
	ERR_CODE er=0;
	exception.setFunc("LoadRT");

	bool isTarget = (device_->getRole() == ROLE_TD);
	
	try {

		int er = 0;

		for (int i = 0; i < 0xfff; i++) {
			er = device_->sc_AddRam(i, 0);
			if (er)
				exception.eject("sc_AddRam", er);
		}
		er = device_->sc_WriteAddRam();
		if (er)
			exception.eject("sc_WriteAddRam", er);

		WORD cfg3_value = params->modeExtended ? (params->alterSwMode ? 0x8020 : 0x8000) : 0;
		WORD cfg1_value = (!params->modeExtended) ? 0x8FF7 : (params->alterSwMode ? 0x8000 : 0x8FF7);
		cfg3_value |= 1; // emch - включение "расширенного управления КУ"
		

		if (er = device_->sc_WriteReg(AN_COMMAND, 0x0001))
			exception.eject("COMMAND", er);

		/*if (er = device_->sc_AddReg(AN_CONFIG3, cfg3_value))
			exception.eject("CONFIG3", er);*/

		// Включение режима работы ОУ
		if (er = device_->sc_AddReg(AN_CONFIG1, cfg1_value)) //0x8F80
			exception.eject("CONFIG1", er);

		// Включение расширенного режима работы ОУ
		if (er = device_->sc_AddReg(AN_CONFIG3, cfg3_value))
			exception.eject("CONFIG3", er);

		// Инициализация IMR	
		if (er = device_->sc_AddReg(AN_INTERRUPT_MASK, 0x9000))
			exception.eject("INTERRUPT_MASK", er);	

		if (er = device_->sc_WriteAllRegs())
			exception.eject("sc_WriteAllRegs", er);

		// Загрузка стартового адреса стека
		if (er = device_->sc_AddRam(0x0100, 0x0000))
			exception.eject("sc_AddRam", er);	
		if (er = device_->sc_AddRam(0x0104, 0x0f00))
			exception.eject("sc_AddRam", er);

		const WORD addrTrmBuff = ADDR_TRM_BUFFER_RT;
		const WORD addrCircleBuff = ADDR_REC_CIRCULAR_BUFFER_RT; // 0x0400 <- ошибка;
		WORD rt_cw = 0x00A0; // круговой буфер на сообщения приёма, одиночный на передачу

		// Загрузка начальных значений в "поисковую таблицу" активной области
		// Область А
		// Область В не используем 
		/// Поисковая таблица на приём данных (прописываем все ПА одним адресом 0х0400 кольцевого буфера)
		/// Поисковая таблица на передачу данных (прописываем все ПА одним адресом addrTrmBuff)
		/// Поисковая таблица слов управления
		for (int i = 0; i < 32; i++) {
			er = device_->sc_AddRam(0x0140 + i, addrCircleBuff);
			if (er)
				exception.eject("sc_AddRam", er);
			er = device_->sc_AddRam(0x0160 + i, addrTrmBuff);
			if (er)
				exception.eject("sc_AddRam", er);
			er = device_->sc_AddRam(0x01A0 + i, rt_cw);
			if (er)
				exception.eject("sc_AddRam", er);
		}

		// Заполнение данных на передачу	
		TwoDimensional* ptd = Glo::my()->dataRtBuffer();
		if (er = device_->sc_AddRamBlock(addrTrmBuff, ptd->data[params->sa], 32))
			exception.eject("sc_AddRamBlock", er);
		er = device_->sc_WriteAddRam();
		if (er) exception.eject("sc_WriteAddRam", er);

		// Инициализация конфигурационного регистра cfg2_.
		if (er = device_->sc_AddReg(AN_CONFIG2, 0x8012/* & cfg3_value*/))
			exception.eject("WriteReg CONFIG2", er);

		// Инициализация конфигурационного регистра cfg3_.
		if (er = device_->sc_AddReg(AN_CONFIG3, cfg3_value | 0x0081))
			exception.eject("WriteReg CONFIG3", er);

		// Инициализация конфигурационного регистра cfg4_.
		if (er = device_->sc_AddReg(AN_CONFIG4, 0x8000)) // разрешение внешнего ВСК
			exception.eject("WriteReg CONFIG4", er);

		// Инициализация конфигурационного регистра cfg5_.
		if (er = device_->sc_AddReg(AN_CONFIG5, 0x0900)) // 0x0900
			exception.eject("WriteReg CONFIG5", er);

		// Инициализация конфигурационного регистра cfg6_.
		if(isTarget) {
			WORD val = 0x8012 | (Glo::my()->getTune()->exParams.cfg2_oid ? 0x0800 : 0);
			if (er = device_->sc_AddReg(AN_CONFIG2, val))
				exception.eject("WriteReg CONFIG2", er);
			if (er = device_->sc_AddReg(AN_CONFIG6, Glo::my()->getTune()->exParams.cfg6_.word))
				exception.eject("WriteReg CONFIG6", er);	
		}

		er = device_->sc_WriteAddRam();
		if (er) exception.eject("sc_WriteAddRam", er);
		er = device_->sc_WriteAllRegs();
		if (er) exception.eject("sc_WriteAllRegs", er);

		if(params->modeExtended)
			SetFrequency();
	
		// Установка бита четности адреса ОУ
		short p = params->address;
		int x = 0;
		for (size_t i = 0; i < 5; i++) {
			if(p & 1) 
				x ++;
			p = p >> 1;
		}
		p = params->address | ((x % 2) ? 0 : 0x0020);

		er = device_->sc_ReadAllRegs();
		if (er) exception.eject("sc_ReadAllRegs", er);
		
		WORD reg = (device_->sc_GetReg(AN_EXTERNAL_RT_ADDRESS) & 0xFFC0) | p;
		if (device_->sc_AddReg(AN_EXTERNAL_RT_ADDRESS, (device_->sc_GetReg(AN_EXTERNAL_RT_ADDRESS) & 0xFFC0) | p))
			exception.eject("EXTERNAL_RT_ADDRESS", er);
		reg = (device_->sc_GetReg(AN_EXTERNAL_RT_ADDRESS)) | 1 << 7;
		if (device_->sc_AddReg(AN_EXTERNAL_CONFIG, (device_->sc_GetReg(AN_EXTERNAL_RT_ADDRESS)) | 1 << 7))
			exception.eject("EXTERNAL_CONFIG", er);

		er = device_->sc_WriteAllRegs();
		if (er) exception.eject("sc_WriteAllRegs", er);

		if(device_->sc_WriteRam(0x280, 0x1234))
			exception.eject("WriteRam", er);

	} // try
	catch(int i) {
		QString  s;
		s = QString("Режим ОУ. Ошибка AnLib №%d").arg(i);
		exception.eject("Ошибка AnLib", er);
		Log::getLog()->rec(s.toStdString());
	}

	WORD reg[0x27];
	device_->sc_ReadAllRegs();
	for (int i = 0; i < 0x27; i++)
		reg[i] = device_->sc_GetReg(i);

	return 1;
}

bool Mode_RT::writeNewMsg(){
	if (!device_->isOpen())
		return false;
	exception.setFunc("writeNewMsg");
	
	bool result = true;
	ERR_CODE er = 0;

	er = device_->sc_ReadAllRegs();
	if (er)
		exception.eject("sc_ReadAllRegs", er);

	WORD isr = device_->sc_GetReg(AN_INTERRUPT_STATUS);
	WORD csp = device_->sc_GetReg(AN_COMMAND_STACK_POINTER);
	if (isr & 0x1000)
		isr = isr;
	if (csp == oldCsp && !(isr & 1))
		return true;
	oldCsp = csp;

	if (isr & 0x1000){
		result = writeBlockMsg(BufMsgCounter, 64 - BufMsgCounter);
		BufMsgCounter = 0;
		BlockMsgCounter += 64;
	}

	WORD cnt = device_->sc_ReadRam(0x0100) / 4;
	if (er)
		exception.eject("sc_ReadRam", er);

	result = writeBlockMsg(BufMsgCounter, cnt - BufMsgCounter);
	BufMsgCounter = cnt;
	return result;
}

bool Mode_RT::writeBlockMsg(ADDR Begin, size_t Size){

	if (!Size)
		return true;

	bool result = true;
	ERR_CODE er = 0;
	WORD btpc[4];

	er = device_->sc_callRamBlock(Begin * 4, Size * 4);
	if (er) exception.eject("sc_callRamBlock", er);
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	WORD ptr;
	for (int i = Begin; i < Begin + Size; i++) {
		ptr = device_->sc_getRam(i * 4 + 2);
		if (ptr < 0x1000){
			er = device_->sc_callRamBlock(ptr, 32);
			if (er) exception.eject("sc_callRamBlock", er);
		}
	}
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	for (int i = Begin; i < Begin + Size; i++) {
		er = device_->sc_getRamBlock(i * 4, 4, btpc);
		if (er)
			exception.eject("sc_getRamBlock", er);

		BlockOfStack block;
		block.bsw = btpc[0];
		block.time = btpc[1];
		block.pointer = btpc[2];
		block.command = btpc[3];

		QString str;
		if (!SaveFormatMessage(str, block, BlockMsgCounter + i))
			result = false;

		emit write(str, (block.bsw & 0x1000));
	}

	return result;
}

bool Mode_RT::Recording(QTextStream* parc, size_t count)
{
	if(!device_->isOpen())
		return false;
	exception.setFunc("Recording");
	bool ret_val = true;
	ERR_CODE er = 0;
	WORD btpc[4];

	size_t cnt = device_->sc_ReadRam(0x0100);

	er = device_->sc_ReadAllRegs();
	if (er) exception.eject("sc_WriteAddRam", er);

	WORD isr = device_->sc_GetReg(AN_INTERRUPT_STATUS);
	WORD dsa = device_->sc_GetReg(AN_DATA_STACK_ADDRESS);

	if(cnt == 0) {
		if(isr & 0x1000 || dsa != 0)
			cnt = 0x0100;
	}

	cnt = cnt/4; // + 1;
	er = device_->sc_callRamBlock(0, cnt * 4);
	if (er) exception.eject("sc_callRamBlock", er);
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	WORD ptr;
	for (int i = 0; i < cnt; i++) {
		ptr = device_->sc_getRam(i * 4 + 2);
		if (ptr < 0x1000){
			er = device_->sc_callRamBlock(ptr, 32);
			if (er) exception.eject("sc_callRamBlock", er);
		}
	}
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	for (size_t i = 0; i < cnt; i++) {
		if (er = device_->sc_getRamBlock(i * 4, 4, btpc))
			exception.eject("sc_getRamBlock", er);
		BlockOfStack bos;
		bos.bsw = btpc[0];	
		bos.time = btpc[1];	
		bos.pointer = btpc[2];
		bos.command = btpc[3];

		QString str;
		if (!SaveFormatMessage(str, bos, i))
			ret_val = false;
		*parc << str;
	}

	return ret_val;
}

void Mode_RT::Dump(QString & out)
{
	if(! device_->isOpen())
		return;

	Mode::DumpReg(out);
	Mode::DumpRam(out, 0, 0xFF, 16, "Стек команд области А");	
	Mode::DumpRam(out, 0x100, 0x104, 4, "Указатель на стек команд области А");
	Mode::DumpRam(out, 0x0110, 0x013F, 16, "Таблица слов данных КУ");
	Mode::DumpRam(out, 0x140, 0x180, 16, "Поисковая таблица для ПА ОУ области А");
	Mode::DumpRam(out, ADDR_TRM_BUFFER_RT, 0x0280, 16, "Буфер передачи для текущего ПА ОУ области А");	
	Mode::DumpRam(out, ADDR_REC_CIRCULAR_BUFFER_RT, 0xFFF, 16, "Блоки данных ОУ кольцевого буфера приёма");
}


bool 
Mode_RT::SaveFormatMessage(QString& strOut, BlockOfStack block, int count_mess)
{
	if(!device_->isOpen())
		return false;
	ERR_CODE er = 0;
	QString  str, sbsw, tr_rec, strmode, sErr, sDop, sTemp;
	WORD BSW = block.bsw;
	WORD TIME = block.time;
	WORD pnt = block.pointer;
	WORD command = block.command;
	WORD data[32];

	if (pnt < 0x1000){
		er = device_->sc_getRamBlock(pnt, 32, data);
		if (er) exception.eject("sc_callRamBlock", er);
	}
	
	tr_rec = (BSW & 0x2000) ? "B" : "A";
	sErr = (BSW & 0x163F) ? "ERROR! " : "OK";

	if(!count_mess) {
		str = QString("/******* Режим ОУ (оконечное устройство)  *******/<br><br>");
		//arc << (str);
		strOut += str;
	}

	str = QString("*********** MESSAGE # %1   <channel %2> ***********  - %3\r<br>")
		.arg(count_mess)	
		.arg(tr_rec)
		.arg(sErr);
	//arc << (str);
	strOut += str;
	  
	TypeOfMess type = getType(BSW, command);
	short shift = 0;
	short wordCount = WC_CODE(command);

	if(type == RT_BC && (BSW & 0x0800))
		type = RT_RT_RECIEVE;

	QString begs = QString("%1, TIME = %2, BSW = %3 : (%4)  <br> ")
		.arg(Utilitarian::GetDescriptionOfMessageType(type))
		.arg(TIME, 4, 16, QLatin1Char('0'))
		.arg(BSW, 4, 16, QLatin1Char('0'))
		.arg(DecodeBSW(BSW));

	switch(type) {
		case BC_RT:
		case RT_BC:
		case BC_RT_BROAD:
		case RT_RT_RECIEVE:	
			sDop = QString("COM = %1<br>")
				.arg(DecodeCW(command));			
			break;
		case RT_RT:
		case RT_RT_BROAD:
			sDop = QString("COM1 = %1<br>")
			.arg(DecodeCW(command));
			break;
		case MC:
		case MC_BROAD:
			wordCount = 0;
			sDop = QString("COM = %1, CODE = %2<br>")
			.arg(DecodeCW(command))
			.arg(Utilitarian::MCtoStr(CODE(command)));		
			break;
		case MC_DATA_TX:
		case MC_DATA_RX:
		case MC_DATA_BROAD:
			wordCount = 1;
			data[0] = pnt;
			sDop = QString("COM = %1, CODE = %2<br>")
			.arg(DecodeCW(command))
			.arg(Utilitarian::MCtoStr(CODE(command)));					
			break;
	}
	
	str +=begs;
	str += sDop;
	//arc << (sDop);
	strOut += sDop;

	bool skip = true;
	sDop = "DATA {<br>";
	for (int i = 0; i < wordCount; i++) {
		skip = false;
		sTemp = QString("%1 ").arg(data[shift + i], 4, 16, QLatin1Char('0'));
		if (!(i % 8) && i)
			sDop += "<br>";
		sDop += sTemp;
		}
	sDop += "<br>}";

	if(!skip)
		strOut += sDop;

	//strOut += "data ptr: 0x" + QString::number(pnt, 16) + "<br>";
	strOut += "<br>";

	return true;	
}


QString  
Mode_RT::DecodeBSW(WORD bsw)
{
	QString  dop;
	bsw = bsw & (Glo::my()->getTune()->exParams.mode_extended ? 0xFFFF : 0xFF00);
	QString  ctrl;
	if(bsw & 0x8000) dop += "EOM, ";
	if(bsw & 0x4000) dop += "SOM, ";
	if(bsw & 0x1000) dop += "ERROR, ";
	if(bsw & 0x0800) dop += "RT-RT FORMAT, ";
	if(bsw & 0x0400) dop += "FORMAT ERROR, ";
	if(bsw & 0x0200) dop += "RTO, ";
	if(bsw & 0x0100) dop += "LB FAIL, ";
	if(bsw & 0x0080) dop += "CIRC.BUFF ROLLOVER, ";
	if(bsw & 0x0040) dop += "ILLEGAL COMMAND, ";
	if(bsw & 0x0020) dop += "WC ERROR, ";
	if(bsw & 0x0010) dop += "DATA SYNC, ";
	if(bsw & 0x0008) dop += "INVALID WORD, ";
	if(bsw & 0x0004) dop += "RT-RT ERROR, ";
	if(bsw & 0x0002) dop += "RT-RT ERROR COM2, ";
	if(bsw & 0x0001) dop += "COM.WORD ERROR, ";
	int l = dop.length();
	dop.remove(l-2, 2);
	return dop;
}