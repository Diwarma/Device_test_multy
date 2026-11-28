// Mode_BC.cpp: 
//
//////////////////////////////////////////////////////////////////////


#include "Mode_BC.h"
#include "qthread.h"

#ifdef _DEBUG
#undef THIS_FILE
static char THIS_FILE[]=__FILE__;
#endif


Mode_BC::Mode_BC(DeviceMDCh* pdev) : 
		Mode(pdev, "Mode_BC", MD_BC),
		count_messages(1)
{

}

Mode_BC::~Mode_BC()
{

}


bool 
Mode_BC::Configuration(LaunchParameters* params)
{
	return LoadBC(params);
}

int Mode_BC::LoadBC(LaunchParameters* params)
{
	MessagesArray* marr;
	if (ConfigMode)
		return UniversalLoadBC(params, *Glo::my()->getConfigArray());
	else
		return UniversalLoadBC(params, * Glo::my()->getArray());
}


int Mode_BC::UniversalLoadBC(LaunchParameters* params, MessagesArray& arrMess)
{
	if(!device_->isOpen())
		return 0;	
	int ret_val = 0;
	WORD ctrl = 0;
	//if(params->repit) 
	//	ctrl |= CTRL_RETRY_MAX;
	ctrl |= CTRL_TIME;
	if(params->frameAutoRepit) 
		ctrl |= CTRL_AUTO_FRAME;
	if(params->stopOn.messStopOnErr)
		ctrl |= CTRL_ERROR_STOP_MESS;
	if(params->stopOn.frameStopOnErr)
		ctrl |= CTRL_ERROR_STOP_FRAME;
	if(params->stopOn.messStopOnSs)
		ctrl |= CTRL_STATUS_SET_STOP_MESS;
	if(params->stopOn.frameStopOnSs)
		ctrl |= CTRL_STATUS_SET_STOP_FRAME;

	BCConfigurate(ctrl, params->timeFrame, arrMess.size(), params->modeExtended);

	if(params->modeExtended)
		SetFrequency();

	WORD data[MAX_DATA_COUNT];
	WORD rdata[MAX_DATA_COUNT];
		for(int i=0; i<MAX_DATA_COUNT; i++) 
				{data[i] = i + 1; rdata[i] = 0x1000 + i + 1;}
	
	WORD option = 0;
	if(!params->onLine) 
		option |= OFFLINE;
	BYTE adr2 = MAKE_ADDR2(params->address);;
	
	size_t messIndex = 0;

	for(size_t i=0; i<arrMess.size(); i++) {
		
		ValidateMess* pMess = arrMess[i];
		pMess->number = i;
		pMess->indexRt = messIndex ++;

		switch (pMess->type) {
		case BC_RT:
		case RT_BC:
		case BC_RT_BROAD:
			if(params->messageKnowsOwnAddress)
				pMess->com1.partsCW.address = params->address;
			if (params->messageKnowsOwnSubaddress){
				pMess->com2.partsCW.sa = params->sa;
				pMess->com1.partsCW.sa = params->sa;
			}
			if(params->messageKnowsOwnAddress) {
				pMess->stat1.partsSW.address = params->address;
				pMess->stat2.partsSW.address = adr2;
			}
			pMess->com2.partsCW.wc = pMess->com1.partsCW.wc;

			option = (~(0x0002)) & option;
			if(params->messageKnowsOwnChannel)
				option |= params->curChannel == CUR_CH_A ? 0 : CHANNEL_B;
			else
				option |= pMess->channel == CUR_CH_A ? 0 : CHANNEL_B;
			if (pMess->type == RT_BC)
				pMess->com1.partsCW.t_r = 1;
			if (pMess->type == BC_RT_BROAD)
				pMess->com1.partsCW.address = 31;
			break;
		case RT_RT:
		case RT_RT_BROAD:
			if(params->messageKnowsOwnAddress) {
				pMess->com1.partsCW.address = (pMess->type == RT_RT_BROAD) ? 31 : adr2;			
				pMess->com2.partsCW.address = params->address;
			}
			if(params->messageKnowsOwnSubaddress)
				pMess->com2.partsCW.sa = params->sa;
			if(params->messageKnowsOwnAddress) {
				pMess->stat1.partsSW.address = params->address;
				pMess->stat2.partsSW.address = adr2;
			}
			pMess->com2.partsCW.wc = pMess->com1.partsCW.wc;			
			if(params->messageKnowsOwnSubaddress)
				pMess->com1.partsCW.sa = params->sa;
			pMess->com1.partsCW.t_r = 0;
			pMess->com2.partsCW.t_r = 1;

			if (pMess->type == RT_RT_BROAD){
				pMess->com1.partsCW.address = 31;
				messIndex++;
			}
			break;
		case MC:
		case MC_BROAD:
		case MC_DATA_TX:
		case MC_DATA_RX:
		case MC_DATA_BROAD:
			pMess->com1.partsCW.t_r = 0;
			if (params->messageKnowsOwnAddress){
				pMess->com1.partsCW.address = params->address;
				pMess->stat1.partsSW.address = params->address;
			}
			if(pMess->com1.partsCW.wc <= 15 || pMess->type == MC_DATA_TX) 
				pMess->com1.partsCW.t_r = 1;
			if(pMess->type == MC_BROAD || pMess->type == MC_DATA_BROAD)
				pMess->com1.partsCW.address = 31;
			break;
		}
		
		pMess->option = option;
		LoadMessage(*pMess, i);			
	}

	WORD reg[0x27];
	device_->sc_ReadAllRegs();
	for (int i = 0; i < 0x27; i++)
		reg[i] = device_->sc_GetReg(i);

	return ret_val;
}

bool Mode_BC::writeNewMsg(){

	if (!device_->isOpen())
		return false;
	exception.setFunc("Recording");

	bool result = true;
	ADDR count;

	if (ConfigMode)
		count = Glo::my()->getConfigArray()->size();
	else
		count = Glo::my()->getArray()->size();

	result = writeBlockMsg(0, count);

	return result;
}

bool Mode_BC::writeBlockMsg(ADDR Begin, size_t Size){
	if (!Size)
		return true;

	bool result = true;
	ERR_CODE er = 0;
	WORD btpc[4];
	WORD ptr;
	BlockOfStack Block;

	device_->sc_ReadRamBlock(Begin, Size * 4);
	if (er) exception.eject("sc_ReadRamBlock", er);

	for (int i = Begin; i < Begin + Size; i++) {
		ptr = device_->sc_getRam(i * 4 + 3);
		if (ptr < 0x1000){
			er = device_->sc_callRamBlock(ptr, 38);
			if (er) exception.eject("sc_callRamBlock", er);
		}
	}
	er = device_->sc_readCallRam();
	if (er) exception.eject("sc_readCallRam", er);

	for (size_t i = Begin; i < Begin + Size; i++) {
		er = device_->sc_getRamBlock(i * 4, 4, btpc);
		if (er)
			exception.eject("sc_getRamBlock", er);

		Block.bsw = btpc[0];
		Block.time = btpc[1];
		Block.pointer = btpc[3];
		Block.command = btpc[2];

		QString str;
		if (!SaveFormatMessage(str, Block, i))
			result = false;
		emit write(str, (Block.bsw & 0x16EF));
	}

	return result;
}

bool Mode_BC::Recording(QTextStream* parc, size_t count)
{
	if(!device_->isOpen())
		return false;
	exception.setFunc("Recording");
	bool ret_val = true;
	ERR_CODE er=0;
	WORD btpc[4];

	device_->sc_ReadRamBlock(0, count * 4);

    for (size_t i = 0; i<count; i++) {
		if (er = device_->sc_getRamBlock(i * 4, 4, btpc))
			exception.eject("sc_getRamBlock", er);
		BlockOfStack bos;
		bos.bsw = btpc[0];	
		bos.time = btpc[1];	
		bos.pointer = btpc[3];
		bos.command = btpc[2];
		QString str;
		if (!SaveFormatMessage(str, bos, i))
			ret_val = false;
		*parc << str;
	}

	return ret_val;
}


void Mode_BC::Dump(QString & out)
{
	if(! device_->isOpen())
		return;

	Mode::DumpReg(out);
	Mode::DumpRam(out, 0, 0xFF, 16, "Стек команд области А");
	Mode::DumpRam(out, 0x100, 0x103, 4, "Указатели/счетчики сообщений КШ");
	Mode::DumpRam(out, 0x108, 0xFFF, 19, "Блоки сообщений КШ");
}


bool Mode_BC::SaveFormatMessage(QString& strOut, BlockOfStack block, int count_mess)
{
	if(!device_->isOpen())
		return false;
	QString  str, sbsw, tr_rec, strmode, sErr, sDop, sTemp;
	
	WORD BSW = block.bsw;
	WORD TIME = block.time;
	WORD pnt = block.pointer;
	WORD gap = block.command;
	WORD data[38];
	device_->sc_ReadRamBlock(pnt, 38, data);
	WORD status(0);
	WORD status2(0);
	WORD command = data[1];
	WORD command2(0);
	WORD shift = 2;
	WORD loopback = 0;
	WORD bccw = data[0];
	
	tr_rec = (BSW & 0x2000) ? "B" : "A";
	sErr = (BSW & 0x16EF) ? "ERROR! " : "OK";

	if(!count_mess) {
		str = ("/******* Режим КШ (контроллер шины)  *******/<br><br>");
		//arc << (str);
		strOut += str;
	}

	str = QString("*********** Сообщение # %1   <channel %2> ***********  - %3<br>")
		.arg(count_mess)
		.arg(tr_rec)
		.arg(sErr);
	//arc << (str);
	strOut += str;
	
	MessagesArray* marr;
	if (ConfigMode)
		marr = Glo::my()->getConfigArray();
	else
		marr = Glo::my()->getArray();

	ValidateMess* pMess = (*marr)[count_mess];
	TypeOfMess type = pMess->type;

	short wordCount = WC_CODE(command);
	short x = shift;

	switch(type) {
		case BC_RT:
		case BC_RT_BROAD:
			loopback = data[shift + wordCount];
			status = data[shift + wordCount + 1];
			break;
		case RT_BC:
			loopback = data[x++];
			status = data[x++];
			shift += 2;
			break;
		case RT_RT:
		case RT_RT_BROAD:
			command2 = data[2];
			loopback = data[3];
			status = data[4];
			shift = 5;
			status2 = data[shift + wordCount];
			break;
		case MC:
		case MC_BROAD:
			wordCount = 0;
			loopback = data[shift];
			status = data[shift + 1];
			break;
		case MC_DATA_TX:
			wordCount = 1;
			loopback = data[shift];
			status = data[shift + 1];
			shift = 4;
			break;
		case MC_DATA_RX:
			wordCount = 1;
			//loopback = data[shift + 2];//ошибка?
			loopback = data[shift + 1];
			//status = data[shift + 4];//ошибка?
			status = data[shift + 2];
			shift = 3;
			break;
		case MC_DATA_BROAD:
			wordCount = 1;
			//loopback = data[shift + 2];//ошибка?
			loopback = data[shift + 1];
			//status = data[shift + 4];//ошибка?
			status = data[shift + 2];
			shift = 3;
			break;
	}

	QString begs = QString("%1, TIME = %2, BSW = %3 : (%4)  <br> \
	SLOT = %5 mks, LOOPBACK = %6, BCCW = %7 <br>")
		.arg(Utilitarian::GetDescriptionOfMessageType(type))
		.arg(TIME, 4, 16, QLatin1Char('0'))
		.arg(BSW, 4, 16, QLatin1Char('0'))
		.arg(DecodeBSW(BSW))
		.arg(gap)
		.arg(loopback, 4, 16, QLatin1Char('0'))
		.arg(bccw, 4, 16, QLatin1Char('0'));

	switch(type) {
		case BC_RT:
		case RT_BC:		
			sDop = QString("COM = %1, STAT = %2 <br>")
			.arg(DecodeCW(command))
			.arg(DecodeSW(status));
			break;
		case BC_RT_BROAD:
			sDop = QString("COM = %1   <br>").arg(DecodeCW(command));		
			break;
		case RT_RT:
			sDop = QString("COM1 = %1, COM2 = %2 <br> \
	STAT1 = %3, STAT2 = %4 <br>")
			.arg(DecodeCW(command))
			.arg(DecodeCW(command2))
			.arg(DecodeSW(status))
			.arg(DecodeSW(status2));
			break;
		case RT_RT_BROAD:
			sDop = QString("COM1 = %1, COM2 = %2 <br> \
	STAT1 = %3   <br> ")
			.arg(DecodeCW(command))
			.arg(DecodeCW(command2))
			.arg(DecodeSW(status));
			break;
		case MC:
		case MC_DATA_TX:
		case MC_DATA_RX:
			sDop = QString("COM = %1, STAT = %2, CODE = %3 <br>")
			.arg(DecodeCW(command))
			.arg(DecodeSW(status))
			.arg(Utilitarian::MCtoStr(CODE(command)));		
			break;
		case MC_BROAD:
		case MC_DATA_BROAD:
			sDop = QString("COM = %1, CODE = %2 <br>")
			.arg(DecodeCW(command))
			.arg(Utilitarian::MCtoStr(CODE(command)));			
			break;
	}
	
	//arc << begs;
	strOut += begs;
	//arc << (sDop);
	strOut += sDop;

	bool skip = true;
	sDop = "DATA {<br>";
	for(int i=0; i <wordCount; i++) {
		skip = false;
		sTemp = QString("%1 ").arg(data[shift + i], 4, 16, QLatin1Char('0'));
		if(!(i % 8) && i) 
			sDop += "<br>";
		sDop += sTemp;
		}
	sDop += "<br>}";

	sDop += "<br>";
	if(!skip)
		strOut += sDop;
		//arc << (sDop);
	return true;	
}


QString  
Mode_BC::DecodeBSW(WORD bsw)
{
	QString  dop;
	bsw = bsw & (Glo::my()->getTune()->exParams.mode_extended ? 0xFFFF : 0xFF00);
	QString  ctrl;
	if(bsw & 0x8000) dop += "EOM, ";
	if(bsw & 0x4000) dop += "SOM, ";
	if(bsw & 0x1000) dop += "ERROR, ";
	if(bsw & 0x0800) dop += "STATUS SET, ";
	if(bsw & 0x0400) dop += "FORMAT ERROR, ";
	if(bsw & 0x0200) dop += "RTO, ";
	if(bsw & 0x0100) dop += "LB FAIL, ";
	if(bsw & 0x0080) dop += "MASK STATUS SET, ";
	if(bsw & 0x0060) {
		ctrl = QString("RC = %1, ").arg((bsw & 0x0060) >> 5);
		dop += ctrl;
	}
	if(bsw & 0x0010) dop += "GOOD DATA, ";
	if(bsw & 0x0008) dop += "WRONG STATUS ADDR/NO GAP, ";
	if(bsw & 0x0004) dop += "WORD COUNT ERROR, ";
	if(bsw & 0x0002) dop += "SYNCHRO, ";
	if(bsw & 0x0001) dop += "INVALID WORD, ";
	int l = dop.length();
	dop.remove(l-2,2);
	return dop;
}



int Mode_BC::BCConfigurate(WORD ctrl, WORD time, size_t num_mess, bool ext_mode)
{
	if(!device_->isOpen())
		return false;
	//DEVHANDLE hcell = device_->getHandle();
	bool isTarget = (device_->getRole() == ROLE_TD);
	tun_struct* pTune = Glo::my()->getTune();

	exception.set(ExCh::FUNCTION, "BCConfigurate");
	ERR_CODE er=0;
	WORD temp = 0;
	WORD em = ext_mode ? 0x8000 : 0;

	for (int i = 0; i < 0xfff; i++) {
		er = device_->sc_AddRam(i, 0);
		if (er)
			exception.eject("sc_AddRam", er);
	}
	er = device_->sc_WriteAddRam();
	if (er)
		exception.eject("sc_WriteAddRam", er);
	
	er = device_->sc_ReadRamBlock(0, 0xfff);
	if (er)
		exception.eject("sc_ReadRamBlock", er);

	WORD reg;

	er = device_->sc_ReadAllRegs();
	if (er) exception.eject("sc_ReadAllRegs", er);
	er = device_->sc_WriteReg(AN_COMMAND, 1);// Reset
	if (er) exception.eject("Сброс", er);
	er = device_->sc_ReadAllRegs();
	if (er) exception.eject("sc_WriteAllRegs", er);

	er = device_->sc_AddReg(AN_INTERRUPT_MASK, 0xFF7F); // IMR
	//er = device_->sc_WriteReg(AN_INTERRUPT_MASK, 0xFF7F);
	if (er) exception.eject("IMR", er);

	//reg = device_->sc_ReadReg(AN_INTERRUPT_MASK);

	er = device_->sc_AddReg(AN_CONFIG3, em);// Extended mode
	//er = device_->sc_WriteReg(AN_CONFIG3, em);
	if (er) exception.eject("WriteReg CONFIG3", er);

	//reg = device_->sc_ReadReg(AN_CONFIG3);

	temp = ctrl & 0x1F78;
	er = device_->sc_AddReg(AN_CONFIG1, temp);// Config 1
	//er = device_->sc_WriteReg(AN_CONFIG1, temp);
	if (er) exception.eject("WriteReg CONFIG1", er);

	//reg = device_->sc_ReadReg(AN_CONFIG1);

	er = device_->sc_AddReg(AN_CONFIG2, 0x0400);// Config 2
	//er = device_->sc_WriteReg(AN_CONFIG2, 0x0400);
	if (er)exception.eject("WriteReg CONFIG2", er);

	//reg = device_->sc_ReadReg(AN_CONFIG2);

	er = device_->sc_WriteAllRegs();
	if (er) exception.eject("sc_WriteAllRegs", er);

	temp = ctrl & 0x6000;
	er = device_->sc_AddReg(AN_CONFIG3, em | temp);// Config 3
	//er = device_->sc_WriteReg(AN_CONFIG3, em | temp);
	if (er) exception.eject("WriteReg CONFIG3", er);

	//reg = device_->sc_ReadReg(AN_CONFIG3);

	er = device_->sc_AddReg(AN_CONFIG4, 0x1000);// 0x1000 Config 4
	//er = device_->sc_WriteReg(AN_CONFIG4, 0x1000);
	if (er) exception.eject("WriteReg CONFIG4", er);

	//reg = device_->sc_ReadReg(AN_CONFIG4);


	temp = ctrl & 0x0600;
	er = device_->sc_AddReg(AN_CONFIG5, 0x0900 | temp);// Config 5
	//er = device_->sc_WriteReg(AN_CONFIG5, 0x0900 | temp);
	if (er) exception.eject("WriteReg CONFIG5", er);

	//reg = device_->sc_ReadReg(AN_CONFIG5);

	if(isTarget) {
		er = device_->sc_AddReg(AN_CONFIG6, pTune->exParams.cfg6_.word);// Config 6
		//er = device_->sc_WriteReg(AN_CONFIG6, pTune->exParams.cfg6_.word);
		if (er) exception.eject("WriteReg CONFIG6", er);

		//reg = device_->sc_ReadReg(AN_CONFIG6);
	}

	if(ctrl & CTRL_AUTO_FRAME){
		er = device_->sc_AddReg(AN_BC_FRAME_TIME, time);// 
		//er = device_->sc_WriteReg(AN_BC_FRAME_TIME, time);
		if (er) exception.eject("WriteReg BC_FRAME_TIME", er);

		reg = device_->sc_ReadReg(AN_BC_FRAME_TIME);

	}

	er = device_->sc_WriteAllRegs();
	if (er) exception.eject("sc_WriteAllRegs", er);
	er = device_->sc_ReadAllRegs();
	if (er) exception.eject("sc_ReadAllRegs", er);

	// Установка адреса ОУ
	er = device_->sc_WriteReg(AN_EXTERNAL_RT_ADDRESS, (device_->sc_GetReg(AN_EXTERNAL_RT_ADDRESS) & 0xFFC0) | 1);
	//er = device_->sc_WriteReg(AN_EXTERNAL_RT_ADDRESS, (device_->sc_GetReg(AN_EXTERNAL_RT_ADDRESS) & 0xFFC0) | 1);
	if (er) exception.eject("EXTERNAL_RT_ADDRESS", er);

	//reg = device_->sc_ReadReg(AN_EXTERNAL_RT_ADDRESS);

	er = device_->sc_AddRam(0x0100, 0);
	if(er) exception.eject("WriteRam 0x0100", er);
	er = device_->sc_AddRam(0x0102, 0);
	if(er) exception.eject("WriteRam 0x0102", er);
	er = device_->sc_AddRam(0x0101, (~num_mess));
	if(er) exception.eject("WriteRam 0x0101", er);
	er = device_->sc_AddRam(0x0103, (~num_mess));
	if(er)exception.eject("WriteRam 0x0103", er);

	er = device_->sc_WriteAddRam();
	if (er) exception.eject("sc_WriteAddRam", er);

	return 0;
}


void 
Mode_BC::getArrayFromMessage(ValidateMess& message, WORD (&arr)[BC_SIZE_BLOCK_MESSAGES])
{
	exception.setFunc("getArrayFromMessage");

	WORD temp = 0;
	switch(message.type) {

		case BC_RT:	;break;
		case RT_BC:	;break;
		case RT_RT:	temp = 1; break;
		case BC_RT_BROAD: temp = 2; break;
		case RT_RT_BROAD: temp = 3; break;
		case MC: temp = 4	;break;
		case MC_DATA_TX: temp = 4; break;
		case MC_DATA_RX: temp = 4; break;
		case MC_BROAD: temp = 6; break;
		case MC_DATA_BROAD:	temp = 6; break;
		default: 
			exception.eject("Неизвестный тип сообщения");
	}
	
	if(message.option & OFFLINE) temp |= 0x0040;
	if(!(message.option & CHANNEL_B)) temp |= 0x0080;
	if(message.option & RETRY_ENABLE) temp |= 0x0100;
	if(!(message.option & RESERV_MASK)) temp |= 0x0200;
	if(message.option & MASK_ER_RT) temp |= 0x0400;
	if(message.option & MASK_ER_SYS) temp |= 0x0800;
	if(message.option & MASK_ER_BUSY) temp |= 0x1000;
	if(message.option & MASK_REQUEST) temp |= 0x2000;
	if(message.option & MASK_ER_MESS) temp |= 0x4000;
	
	size_t count = 0;
	arr[countIncr(count)] = temp;
	arr[countIncr(count)] = message.com1.command;
	if((message.type == RT_RT) || (message.type == RT_RT_BROAD)) 
		arr[countIncr(count)] = message.com2.command;

	if( (message.type == RT_BC) || 
		(message.type == RT_RT) || 
		(message.type == RT_RT_BROAD)) 

		return;

	for(size_t i=0 ; i<message.data_count(); i++)  {

		arr[countIncr(count)] = message.data[i];
	}
	
}

size_t 
Mode_BC::countIncr(size_t& val,  size_t max)
{
	size_t retVal = val;
	if(val >= max)
		exception.eject("Превышение размера массива!");
	val ++;
	return retVal;
}

void 
Mode_BC::LoadMessage(ValidateMess& message, size_t num_mess)
{
	exception.setFunc("LoadMessage");
	if(!device_->isOpen())
		exception.eject("Устройство недоступно!");
	
	ERR_CODE er = 0;

	er = device_->sc_ReadRamBlock(0x0100, 2);
	if (er)
		exception.eject("sc_ReadRamBlock", er);

	if(!num_mess) {
		er = device_->sc_AddRam(0x0100, 0);
		if (er) exception.eject("sc_AddRam 0x0101", er);
		er = device_->sc_AddRam(0x0102, 0);
		if (er) exception.eject("sc_AddRam 0x0102", er);

		er = device_->sc_WriteAddRam();
		if (er) exception.eject("sc_WriteAddRam", er);
	}
	
	WORD addressBlockInStack = num_mess * 4;
	unsigned int addressMessageBlock =  BC_BEGIN_BLOCK_MESSAGES + BC_SIZE_BLOCK_MESSAGES * num_mess;

	er = device_->sc_ReadRamBlock(addressBlockInStack + SHIFT_BC_STACK_BLOCK_GAPTIME, 2);
	if (er)
		exception.eject("sc_ReadRamBlock", er);

	er = device_->sc_AddRam(addressBlockInStack + SHIFT_BC_STACK_BLOCK_POINTER, addressMessageBlock);
	if(er) exception.eject("sc_AddRam", er);
	er = device_->sc_AddRam(addressBlockInStack + SHIFT_BC_STACK_BLOCK_GAPTIME, message.gapTime);
	if(er) exception.eject("sc_AddRam", er);

	WORD dataLoad[BC_SIZE_BLOCK_MESSAGES];
	getArrayFromMessage(message, dataLoad);

	er = device_->sc_WriteAddRam();
	if (er) exception.eject("sc_WriteAddRam", er);

	er = device_->sc_ReadRamBlock(addressMessageBlock, BC_SIZE_BLOCK_MESSAGES);
	if (er)
		exception.eject("sc_ReadRamBlock", er);

	er = device_->sc_AddRamBlock(addressMessageBlock, dataLoad, BC_SIZE_BLOCK_MESSAGES);
	if(er) exception.eject("sc_AddRamBlock", er);

	er = device_->sc_WriteAddRam();
	if (er) exception.eject("sc_WriteAddRam", er);

	num_mess ++;

	er = device_->sc_ReadRamBlock(0x0101, 3);
	if (er)
		exception.eject("sc_ReadRamBlock", er);

	er = device_->sc_AddRam(0x0101, (~num_mess));
	if (er) exception.eject("sc_AddRam 0x0101", er);
	er = device_->sc_AddRam(0x0103, (~num_mess));
	if (er) exception.eject("sc_AddRam 0x0103", er);

	er = device_->sc_WriteAddRam();
	if (er) exception.eject("sc_WriteAddRam", er);

	er = device_->sc_ReadRamBlock(addressMessageBlock, BC_SIZE_BLOCK_MESSAGES, dataLoad);
	if (er) exception.eject("sc_ReadRamBlock", er);
}

void Mode_BC::WaitForEndBC()
{
	if(!device_->isOpen())
		return;
	WORD temp, con;
	ERR_CODE er=0;
	int circ = 0;
	exception.setFunc("WaitForEndBC");
	QThread::msleep(50);
	while(1)  {

		temp = device_->sc_ReadRam(0x0101);
		//if (er = device_->GetLastError())
			//exception.eject("ReadRam 0x0101", er);
		if(temp == 0xFFFF) break;
		// проверка долгого останова
		//Sleep(1);
		if(!circ) con = temp;
		if(con == temp) 
			circ++;
		else {
			circ = 1; 
			con = temp;
		}
		if(circ > 100) 
			return;
	}	
}