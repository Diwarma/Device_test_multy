
#include "Assistive.h"
#include "Mode.h"
#include "qvariant.h"
#include "qthread.h"
#include <QTime>
#include "Mode_BC.h"
#include "Mode_RT.h"
#include "Mode_MM.h"

Assistive::Assistive(void):
	STR_BSW("слово BSW ЦУ"),
	STR_BSW2("слово BSW2 (для ОУ-ОУ ГРУПП.)"),
	STR_BSW_ETALON_DEVICE("слово BSW ЭУ"),
	STR_CMD("КС"),
	STR_STATUS("ОС"),
	STR_STATUS2("ОС Прм"),
	STR_DATA("СД"),
	STR_CMD2("КС Прд"),
	STR_SELFCONTROL("слово самоконтроля КШ"),
	STR_BAD_WORD("несовпадающее слово"),
	STR_BAD_ID("ошибочный ID"),
	STR_UNDEF_TYPE_MESS("неопределённый тип сообщения!"),
	STR_SPACE(" "),
	pCurrentArray(NULL),
	exception("Assistive")
{
}


Assistive::~Assistive(void)
{
}

// Возврат - количество ошибок
int Assistive::CheckForErrors(LaunchParameters* params, MessagesArray* arr)
{
	int ret_val = 0;
	exception.setFunc("CheckForErrors");

	pCurrentArray = arr;

	//PreapareAllCashes();

	if(arr->size() == 0) 
		exception.eject("\nНет сообщений для обработки (кадр пуст)! ");
	
	monitorAnalysis.clear();

	for(size_t i=0; i<arr->size(); i++) {
	  
		QString  errDetail;
		if(! MessageDataValidation(params, (*arr)[i], errDetail)) 
			ret_val ++; 
	}
	  
	return ret_val;
}

void Assistive::PreapareAllCashes()
{
	DeviceMDCh* hdevTarget = Glo::my()->getTarget();
	DeviceMDCh* hdevEtalon = Glo::my()->getEtalon();

	hdevTarget->sc_ReadAllRegs();
	hdevTarget->sc_ReadRamBlock(0, 0x1000);

	hdevEtalon->sc_ReadAllRegs();
	hdevEtalon->sc_ReadRamBlock(0, 0x1000);
}


bool Assistive::MessageDataValidation(LaunchParameters* params, ValidateMess *pvm, QString & errDetail)
{
	bool ret_val = true;

	targetMessage = *pvm;
	etalonMessage = *pvm;
	tun_struct tuning = *Glo::my()->getTune();
	
	CreateEtalonMessage(etalonMessage, params->curChannel, params->targetMode);

	ReconstructMessage(params);
	
	switch(params->targetMode) { 
		case MD_MM:
			ret_val = GetErrorCompareMessageMm(errDetail);			
			break;
		case MD_WM:
			ret_val = GetErrorCompareMessageWm(errDetail);	
			WriteComparisonResultToDetailStrToWM(errDetail);
			return ret_val;
		default:
			ret_val = GetErrorCompareMessageBcRt(params, errDetail);
	}			

	WriteComparisonResultToDetailStr(params->targetMode, errDetail);

	return ret_val;
}

void 
Assistive::ReconstructMessage(LaunchParameters* params)
{
	DeviceMDCh* devTarget = Glo::my()->getTarget();
	DeviceMDCh* devEtalon = Glo::my()->getEtalon();
	//msp_DEVHANDLE hdevTarget = devTarget->getHandle();
	//msp_DEVHANDLE hdevEtalon = devEtalon->getHandle();
	tun_struct tuning = *Glo::my()->getTune();
	
	switch(params->targetMode)
	{
	case MD_BC : 
		{			
			TypeOfMess typeTarg = ReconstructMessageBC(devTarget, targetMessage);
			WORD temp = etalonMessage.bsw;
			ReconstructMessageRT(devEtalon, etalonMessage);
			targetMessage.bsw_etalonDevice = etalonMessage.bsw;			
			etalonMessage.bsw = temp;
			targetMessage.bsw2_rt_rt_brd = etalonMessage.bsw2_rt_rt_brd;
			//
			if(! params->onLine) {
				etalonMessage = targetMessage;
				etalonMessage.loopback = targetMessage.etalonLoopback;
			}
			//
			switch (typeTarg)
			{
			case RT_RT:
			case RT_RT_BROAD:
				etalonMessage.com1.command = targetMessage.com1.command;
				break;
			}
		} break;
	case MD_RT :
		{
			ReconstructMessageRT(devTarget, targetMessage, tuning.exParams.mode_extended);
			WORD tmpBSW = etalonMessage.bsw;
			WORD tmpBSW_E = etalonMessage.bsw_etalonDevice;
			ReconstructMessageBC(devEtalon, etalonMessage); 
			targetMessage.bsw_etalonDevice = etalonMessage.bsw;
			etalonMessage.bsw = tmpBSW;
			etalonMessage.bsw_etalonDevice = tmpBSW_E;
			// Обход отсутствия данных в ОУ в нерасширенном режиме в командах - LastComm, BITword
			if(! tuning.exParams.mode_extended && targetMessage.type == MC_DATA_TX) {
				if(targetMessage.com1.partsCW.wc == 18 || targetMessage.com1.partsCW.wc == 19)
					targetMessage.data[0] = etalonMessage.data[0];
			}

		} break;
	case MD_WM :
		{
			ReconstructMessageWM(devTarget, targetMessage);
			WORD tmpBSW = etalonMessage.bsw;
			WORD tmpBSW_E = etalonMessage.bsw_etalonDevice;
			ReconstructMessageBC(devEtalon, etalonMessage); 
			targetMessage.type = etalonMessage.type;
			targetMessage.bsw_etalonDevice = etalonMessage.bsw;
			etalonMessage.bsw = tmpBSW;
			etalonMessage.bsw_etalonDevice = tmpBSW_E;


		 } break;
	case MD_MM :
		{
			ReconstructMessageMM(devTarget, targetMessage);
			WORD tmpBSW = etalonMessage.bsw;
			WORD tmpBSW_E = etalonMessage.bsw_etalonDevice;
			ReconstructMessageBC(devEtalon, etalonMessage); 
			targetMessage.bsw_etalonDevice = etalonMessage.bsw;
			etalonMessage.bsw = tmpBSW;
			etalonMessage.bsw_etalonDevice = tmpBSW_E;
		} break;

	}
}


bool 
Assistive::GetErrorCompareMessageBcRt(LaunchParameters* params, QString & errDetail)
{
	size_t errors = 0;
	tun_struct tuning = *Glo::my()->getTune();
	WORD mask = tuning.exParams.mode_extended ? 0xFFFF : 0xFF00;	
	bool offline = !params->onLine && params->targetMode == MD_BC;
	if(offline) 
		mask &= 0x0100;

	// сравнение эталонного и полученного значений
	if(!check((mask & targetMessage.bsw) == (mask & etalonMessage.bsw), errDetail, STR_BSW))
		errors ++;
	if(!check((mask & targetMessage.bsw_etalonDevice) == (mask & etalonMessage.bsw_etalonDevice), errDetail, STR_BSW_ETALON_DEVICE))
		errors ++;
	if(targetMessage.type != RT_RT && params->targetMode != MD_RT) {
		if(!check(targetMessage.com1.command == etalonMessage.com1.command, errDetail, STR_CMD))
			errors ++;
	}
	if(etalonMessage.type != BC_RT_BROAD && etalonMessage.type != MC_BROAD && etalonMessage.type != MC_DATA_BROAD) {
		if(!check(targetMessage.stat1.status == etalonMessage.stat1.status, errDetail, STR_STATUS))
			errors ++;
	}

	switch(etalonMessage.type) {
	
	case RT_RT: 
		if(!check(targetMessage.com2.command == etalonMessage.com2.command, errDetail, STR_CMD2))
			errors ++;
		if(Glo::my()->getEtalon2()->isOpen()) {
			if(!check(targetMessage.stat2.status == etalonMessage.stat2.status, errDetail, STR_STATUS2))
				errors ++;
		}
		break;
	case RT_RT_BROAD:
		if(!check(targetMessage.com2.command == etalonMessage.com2.command, errDetail, STR_CMD2))
			errors ++;
		if(!check((mask & targetMessage.bsw2_rt_rt_brd) == (mask & etalonMessage.bsw2_rt_rt_brd), errDetail, STR_BSW2))
			errors ++;
		break;
	}

	bool dataOK = true;
	for(size_t i=0; i<targetMessage.data_count(); i++) {
		if(targetMessage.data[i] != etalonMessage.data[i]) {
			dataOK = false;
			break;
		}
	}
	
	if(offline)
		dataOK = true;

	if(etalonMessage.type == RT_RT_BROAD) { // <- что тут делается?
		if(Glo::my()->getEtalon2()->isOpen()) {
			if(!check(dataOK, errDetail, STR_DATA))
							errors ++;
		}
	}
	else {
		if(!check(dataOK, errDetail, STR_DATA))
							errors ++;
	}
	
	// проверка loopback'a
	if(params->targetMode == MD_BC) {		
		if(!check((mask & targetMessage.loopback) == (mask & etalonMessage.loopback), errDetail, STR_SELFCONTROL))
			errors ++;

	}

	return (errors == 0);
}


void Assistive::WriteComparisonResultToDetailStr(MODES_DEVICE mode, QString  errDetail)
{
	QString  str = "\n", tmp, sdet;
	
	tmp = QString("               получено      эталон\n");
	str += tmp;
	tmp = QString("  BSW-ЦУ       0x%1        0x%2   %3\n")
		.arg(targetMessage.bsw, 4, 16, QLatin1Char('0'))
		.arg(etalonMessage.bsw, 4, 16, QLatin1Char('0'))
		.arg(ExplanationOfDifferences(targetMessage.bsw, etalonMessage.bsw, mode));
	str += tmp;
	tmp = QString("  BSW-ЭУ       0x%1        0x%2   %3\n")
		.arg(targetMessage.bsw_etalonDevice, 4, 16, QLatin1Char('0'))
		.arg(etalonMessage.bsw_etalonDevice, 4, 16, QLatin1Char('0'))
		.arg(ExplanationOfDifferences(targetMessage.bsw_etalonDevice, etalonMessage.bsw_etalonDevice, mode));
	str += tmp;
	if(etalonMessage.type == RT_RT_BROAD) {
		tmp = QString("  BSW-слово2   0x%1        0x%2   %3\n")
			.arg(targetMessage.bsw2_rt_rt_brd, 4, 16, QLatin1Char('0'))
			.arg(etalonMessage.bsw2_rt_rt_brd, 4, 16, QLatin1Char('0'))
			.arg(ExplanationOfDifferences(targetMessage.bsw2_rt_rt_brd, etalonMessage.bsw2_rt_rt_brd, mode));
		str += tmp;		
	}
	tmp = QString("  КС           0x%1        0x%2\n")
		.arg(targetMessage.com1.command, 4, 16, QLatin1Char('0'))
		.arg(etalonMessage.com1.command, 4, 16, QLatin1Char('0'));
	str += tmp;
	switch(etalonMessage.type) {
		case BC_RT :	
		case RT_BC :
		case BC_RT_BROAD :
		case MC	:		
		case MC_DATA_TX	:
		case MC_DATA_RX	:
		case MC_BROAD	:
		case MC_DATA_BROAD :
			tmp = QString("  Число СД     %1             %2\n")
				.arg(targetMessage.data_count())
				.arg(etalonMessage.data_count());
			str += tmp;
			tmp = QString("  ОС           0x%1        0x%2\n")
				.arg(targetMessage.stat1.status, 4, 16, QLatin1Char('0'))
				.arg(etalonMessage.stat1.status, 4, 16, QLatin1Char('0'));
			if(etalonMessage.type != BC_RT_BROAD && etalonMessage.type != MC_BROAD && etalonMessage.type != MC_DATA_BROAD)
				str += tmp;
			break;
				
		case RT_RT:
		case RT_RT_BROAD :
			tmp = QString("  КС2          0x%1        0x%2\n")
				.arg(targetMessage.com2.command, 4, 16, QLatin1Char('0'))
				.arg(etalonMessage.com2.command, 4, 16, QLatin1Char('0'));
			str += tmp;
			tmp = QString("  Число СД     %1             %2\n")
				.arg(targetMessage.data_count())
				.arg(etalonMessage.data_count());
			str += tmp;
			tmp = QString("  ОСпрм        0x%1        0x%2\n")
				.arg(targetMessage.stat1.status, 4, 16, QLatin1Char('0'))
				.arg(etalonMessage.stat1.status, 4, 16, QLatin1Char('0'));
			str += tmp;
			tmp = QString("  ОСпрд        0x%1        0x%2\n")
				.arg(targetMessage.stat2.status, 4, 16, QLatin1Char('0'))
				.arg(etalonMessage.stat2.status, 4, 16, QLatin1Char('0'));
			if(etalonMessage.type != RT_RT_BROAD)
				str += tmp;
			break;
	}

	if(mode == MD_BC) {
		tmp = QString("  СПВ (LB)     0x%1        0x%2\n")
			.arg(targetMessage.loopback, 4, 16, QLatin1Char('0'))
			.arg(etalonMessage.loopback, 4, 16, QLatin1Char('0'));
		str += tmp;
	}

	if(etalonMessage.data_count() != 0) {
		tmp = QString(" Данные:  #:полученные(эталонные):");
		str += tmp;
		for(size_t i=0; i<etalonMessage.data_count(); i++) {
			if(! (i % 4))
				str += "\n";
			tmp = QString("%1:0x%2(0x%3)%4 ").arg(i+1, 2, 10)
				.arg(targetMessage.data[i], 4, 16, QLatin1Char('0'))
				.arg(etalonMessage.data[i], 4, 16, QLatin1Char('0'))
				.arg((targetMessage.data[i] != etalonMessage.data[i]) ? "*" : " ");
			str += tmp;
		}
		str += "\n";
	}

	bool wasError = false;
	if(!errDetail.isEmpty()) {
		sdet += "*! Ошибочные части сообщения : " + errDetail + "\n";
		wasError = true;
	}

	tmp = QString("\n*%1* Сообщение №%2  тип: %3  %4\n").arg(wasError ? "X" : "*")
		.arg(etalonMessage.number + 1)
		.arg(Utilitarian::GetDescriptionOfMessage(&etalonMessage, true))
		.arg((!errDetail.isEmpty()) ? " - c ОШИБКОЙ !" : "");
	saveString += tmp + sdet + str + "\n";
}


TypeOfMess
Assistive::ReconstructMessageBC(DeviceMDCh* pdev, ValidateMess& mess)
{

	mess.bsw = pdev->sc_ReadRam(4 * mess.number);
	WORD index = pdev->sc_ReadRam(4 * mess.number + 3);
	WORD mcw = pdev->sc_ReadRam(index++);
	mess.com1.command = pdev->sc_ReadRam(index++);

	mess.type = DetermineBcTypeMessage(mess, mcw);
	// вычисляем и считываем остальные параметры	
	ReadMessagePartsBC(mess, pdev, index);
	if(pdev->getRole() == ROLE_ETALON)
		CorrectBCMessageForEtalon(mess);

	return mess.type;
}


void 
Assistive::CorrectBCMessageForEtalon(ValidateMess& mess)
{
	// Буфер данных сообщений на передачу заполняем данными из буферов ОУ
	switch(mess.type) {
		case RT_BC:
		case RT_RT:
		case RT_RT_BROAD:
		case RT_RT_RECIEVE:		
			for(size_t i=0; i<32; i++)
				mess.data[i] = Glo::my()->dataRtBuffer()->data[mess.com1.partsCW.sa][i];
			break;
		case MC_DATA_TX:
			break;
	}
}


TypeOfMess 
Assistive::DetermineBcTypeMessage(ValidateMess& mess, WORD bcMessageControlWord)
{
	// определяем тип сообщения по первым двум словам блока сообщения
	switch(bcMessageControlWord & 0x7) {
	
	case 0: 
		mess.type = (mess.com1.partsCW.t_r == 0) ? BC_RT : RT_BC;
		break;
	case 1:
		mess.type = RT_RT;
		break;
	case 2:
		mess.type = BC_RT_BROAD;
		break;
	case 3:
		mess.type = RT_RT_BROAD;
		break;
	case 4:
		if(mess.com1.partsCW.wc == 16 ||
			mess.com1.partsCW.wc == 18 ||
			mess.com1.partsCW.wc == 19)
				mess.type = MC_DATA_TX;
		else if(mess.com1.partsCW.wc == 17 ||
			mess.com1.partsCW.wc == 20 ||
			mess.com1.partsCW.wc == 21)
				mess.type = MC_DATA_RX;
		else 
			mess.type = MC;
		break;
	case 6:
		if(mess.com1.partsCW.wc == 17 ||
			mess.com1.partsCW.wc == 20 ||
			mess.com1.partsCW.wc == 21)
				mess.type = MC_DATA_BROAD;
		else
			mess.type = MC_BROAD;
		break;
	}

	return mess.type;
}


void Assistive::ReadMessagePartsBC(ValidateMess& mess, DeviceMDCh* hdevBC, WORD ramAddress){
	WORD Size;
	WORD StartAddr;
	WORD Buf[62];
	switch (mess.type)
	{
	case BC_RT:
	case BC_RT_BROAD:
		Size = mess.data_count() + 2;
		StartAddr = ramAddress;
		hdevBC->sc_ReadRamBlock(ramAddress, Size, Buf);

		for (size_t i = 0; i < mess.data_count(); i++)
			mess.data[i] = hdevBC->sc_getRam(ramAddress++);
		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		if(mess.type == BC_RT)
			mess.stat1.status = hdevBC->sc_getRam(ramAddress++);
		break;
	case RT_BC:
		Size = mess.data_count() + 3;
		StartAddr = ramAddress - 1;
		hdevBC->sc_ReadRamBlock(ramAddress - 1, Size, Buf);

		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		mess.stat1.status = hdevBC->sc_getRam(ramAddress++);
		for (size_t i = 0; i < mess.data_count(); i++)
			mess.data[i] = hdevBC->sc_getRam(ramAddress++);
		break;
	case RT_RT:
	case RT_RT_BROAD:
		Size = mess.data_count() + 4;
		StartAddr = ramAddress;
		hdevBC->sc_ReadRamBlock(ramAddress, Size, Buf);

		mess.com2.command = hdevBC->sc_getRam(ramAddress++);
		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		mess.stat1.status = hdevBC->sc_getRam(ramAddress++);
		for (size_t i = 0; i < mess.data_count(); i++)
			mess.data[i] = hdevBC->sc_getRam(ramAddress++);
		if(mess.type == RT_RT)
			mess.stat2.status = hdevBC->sc_getRam(ramAddress++);
		break;
	case MC:
		Size = 3;
		StartAddr = ramAddress - 1;
		hdevBC->sc_ReadRamBlock(ramAddress - 1, Size, Buf);

		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		mess.stat1.status = hdevBC->sc_getRam(ramAddress++);
		break;
	case MC_DATA_TX:
		Size = 4;
		StartAddr = ramAddress - 1;
		hdevBC->sc_ReadRamBlock(ramAddress - 1, Size, Buf);

		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		mess.stat1.status = hdevBC->sc_getRam(ramAddress++);
		mess.data[0] = hdevBC->sc_getRam(ramAddress++);
		break;
	case MC_DATA_RX:
		Size = 4;
		StartAddr = ramAddress - 1;
		hdevBC->sc_ReadRamBlock(ramAddress - 1, Size, Buf);

		mess.data[0] = hdevBC->sc_getRam(ramAddress++);
		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		mess.stat1.status = hdevBC->sc_getRam(ramAddress++);
		break;
	case MC_BROAD:
		Size = 2;
		StartAddr = ramAddress - 1;
		hdevBC->sc_ReadRamBlock(ramAddress - 1, Size, Buf);

		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		break;
	case MC_DATA_BROAD:
		Size = 3;
		StartAddr = ramAddress;
		hdevBC->sc_ReadRamBlock(ramAddress, Size, Buf);

		mess.data[0] = hdevBC->sc_getRam(ramAddress++);
		mess.etalonLoopback = hdevBC->sc_getRam(ramAddress - 1);
		mess.loopback = hdevBC->sc_getRam(ramAddress++);
		break;
	default:
		break;
	}
	Size = Size;
}


void
Assistive::ReconstructMessageRT(DeviceMDCh* hdevRT, ValidateMess& mess, bool extendedMode)
{
	WORD index = mess.indexRt;
	const WORD addrTrmBuff = ADDR_TRM_BUFFER_RT;

	hdevRT->sc_callRamBlock(index * 4);
	hdevRT->sc_readCallRam();
	
	mess.bsw = hdevRT->sc_getRam(index * 4);
	WORD pData = hdevRT->sc_getRam(index * 4 + 2);
	mess.com1.command = hdevRT->sc_getRam(index * 4 + 3);

	if(mess.com1.partsCW.t_r == 0) { // recieve
		if(mess.type == RT_RT_BROAD) {
			mess.bsw2_rt_rt_brd = hdevRT->sc_getRam((index + 1) * 4);
			WORD pData2 = hdevRT->sc_getRam((index + 1) * 4 + 2);
			mess.com2.command = hdevRT->sc_getRam((index + 1) * 4 + 3);

			size_t size = mess.com1.partsCW.wc == 0 ? 32 : mess.com1.partsCW.wc;
			hdevRT->sc_callRamBlock(pData2, size);
			hdevRT->sc_readCallRam();
			for (size_t i = 0; i < size; i++)
				mess.data[i] = hdevRT->sc_getRam(pData2 + i);
		}
		else if(mess.com1.partsCW.sa != 0 && mess.com1.partsCW.sa != 31) {
			size_t size = mess.com1.partsCW.wc == 0 ? 32 : mess.com1.partsCW.wc;
			hdevRT->sc_callRamBlock(pData, size);
			hdevRT->sc_readCallRam();
			for (size_t i = 0; i < size; i++)
				mess.data[i] = hdevRT->sc_getRam(pData + i);
		}
		else { // MC_XXX
			if(extendedMode)
				mess.data[0] = pData;
			else
				mess.data[0] = hdevRT->sc_ReadRam(pData);

			//switch(nc) {
			//case 17: //
			//	mess.data[0] = msp_ReadRam(hdevRT, 0x0131);
			//	break;
			//case 20:
			//	mess.data[0] = msp_ReadRam(hdevRT, 0x0134);
			//	break;
			//case 21: 
			//	mess.data[0] = msp_ReadRam(hdevRT, 0x0135);
			//	break;
			//}
		}
	}
	else { // transmite
		if(mess.com1.partsCW.sa != 0 && mess.com1.partsCW.sa != 31) {
			size_t size = mess.com1.partsCW.wc == 0 ? 32 : mess.com1.partsCW.wc;
			hdevRT->sc_callRamBlock(addrTrmBuff, size);
			hdevRT->sc_readCallRam();
			for (size_t i = 0; i < size; i++)
				mess.data[i] = hdevRT->sc_getRam(addrTrmBuff + i);
		}
		else { // MC_XXX
			if(extendedMode)
				mess.data[0] = pData;
			else 
				mess.data[0] = hdevRT->sc_ReadRam(pData);
			//BYTE nc = mess.com1.partsCW.wc;
			//switch(nc) {
			//case 16: // VectorWord
			//	mess.data[0] = msp_ReadRam(hdevRT, 0x0120);
			//	break;
			//case 17: // SynchroSD
			//	mess.data[0] = msp_ReadRam(hdevRT, (mess.com1.partsCW.address == 31) ? 0x131 : 0x0111);
			//	break;
			//case 18: // LastCommand
			//	mess.data[0] = pData; //msp_ReadRam(hdevRT, 0x0122);
			//	break;
			//case 19: // BITWord
			//	mess.data[0] = msp_ReadRam(hdevRT, 0x0123);
			//	break;
			//case 20: // Block i
			//	mess.data[0] = msp_ReadRam(hdevRT, (mess.com1.partsCW.address == 31) ? 0x0134 : 0x0114);
			//	break;
			//case 21: // Over i
			//	mess.data[0] = msp_ReadRam(hdevRT, (mess.com1.partsCW.address == 31) ? 0x0135 : 0x0115);
			//	break;
			//}
		
		}		
	}

}


void
Assistive::CreateEtalonMessage(ValidateMess& pVM, CURRCHANNEL ch, MODES_DEVICE mode)
{
	//WORD retVal = 0;
	BC_bsw bcBSW;
	bcBSW.bits.eom = 1; 
	bcBSW.bits.ch_a_b = (ch == CUR_CH_A) ? 0 : 1;
	RT_bsw rtBSW;
	rtBSW.bits.eom = 1;
	rtBSW.bits.ch_a_b = (ch == CUR_CH_A) ? 0 : 1;
	MM_bsw mmBSW;
	mmBSW.bits.eom = 1;
	mmBSW.bits.ch_a_b = (ch == CUR_CH_A) ? 0 : 1;

	pVM.stat1.status = 0;
	pVM.stat1.partsSW.address = pVM.com1.partsCW.address;

	if( pVM.type == RT_BC || pVM.type == RT_RT ||  pVM.type == RT_RT_BROAD ||\
		pVM.type == MC_DATA_TX)
			bcBSW.bits.gdbt = 1;

	if(pVM.type == RT_RT || pVM.type == RT_RT_BROAD) {
		pVM.stat2.status = 0;
		pVM.stat2.partsSW.address = pVM.com1.partsCW.address;
		pVM.stat1.partsSW.address = pVM.com2.partsCW.address;
	}

	switch(mode) {
	case MD_BC: 

		if(pVM.type == RT_BC || pVM.type == RT_RT ||  pVM.type == RT_RT_BROAD ||\
			pVM.type == MC_DATA_TX)
			bcBSW.bits.gdbt = 1;
		if(pVM.type == RT_RT) {
			if(!Glo::my()->getEtalon2()->isOpen()) {
				bcBSW.bits.rto = 1;
				bcBSW.bits.ef = 1;
			}
		}
		pVM.bsw = bcBSW.word;
		pVM.bsw_etalonDevice = rtBSW.word;
		if(pVM.type == RT_RT_BROAD) {
			pVM.bsw2_rt_rt_brd = rtBSW.word;
			rtBSW.bits.eom = 0;
			rtBSW.bits.som = 1;
			pVM.bsw_etalonDevice = rtBSW.word;
		}
		switch (pVM.type) {
			case RT_BC:
			case RT_RT:
			case RT_RT_BROAD:
			case MC_DATA_TX:
			//case MC_DATA_BROAD:
				for(size_t i=0; i<pVM.data_count(); i++) // вытаскиваем данные из буферов на передачу ОУ
					pVM.data[i] = Glo::my()->dataRtBuffer()->data[(pVM.com1.partsCW.sa & 0x1F)][i];
				break;
		}
		// loopback
		switch (pVM.type) {
			case BC_RT: 
			case BC_RT_BROAD:
			case MC_DATA_BROAD:
			case MC_DATA_RX:
				pVM.loopback = pVM.data[pVM.data_count() - 1];
				break;
			case RT_BC:
			case MC:
			case MC_DATA_TX:
			case MC_BROAD:
				pVM.loopback = pVM.com1.command;
				break;
			case RT_RT:
			case RT_RT_BROAD:
				pVM.loopback = pVM.com2.command;
				break;
			default:
				pVM.loopback = 0xDEAD;
		}

		break;
	case MD_RT:
		pVM.bsw2_rt_rt_brd = rtBSW.word;
		if(pVM.type == RT_RT && !Glo::my()->getEtalon2()->isOpen()) {
			bcBSW.bits.ef = 1;
			bcBSW.bits.rto = 1;
		}
		if(pVM.type == RT_RT_BROAD) {			
			rtBSW.bits.eom = 0; rtBSW.bits.som = 1;
		}
		pVM.bsw_etalonDevice = bcBSW.word;
		pVM.bsw = rtBSW.word;
		break;
	case MD_MM:
		if(!Glo::my()->getEtalon2()->isOpen() && pVM.type!=BC_RT_BROAD && pVM.type!=MC_BROAD && \
				pVM.type!=MC_DATA_BROAD) {
			mmBSW.bits.ef = 1;
			mmBSW.bits.rto = 1;
			bcBSW.bits.rto = 1;
			bcBSW.bits.ef = 1;
			bcBSW.bits.gdbt = 0;
		}		
		switch (pVM.type) {
		case BC_RT:
		case BC_RT_BROAD:
		case MC_DATA_RX:
		case MC_DATA_BROAD:
		case MC_BROAD:
			mmBSW.bits.gdbt = 1;
			break;
		case RT_BC:
		case RT_RT:
		case RT_RT_BROAD:
		case MC_DATA_TX:
			mmBSW.bits.gdbt = Glo::my()->getEtalon2()->isOpen() ? 1 : 0; 
			break;
		}
		if(pVM.type == RT_RT) {
			mmBSW.bits.ef = 1;
			mmBSW.bits.rto = 1;
			mmBSW.bits.rt_rt_f = 1;
			bcBSW.bits.ef = 1;
			bcBSW.bits.rto = 1;
		}
		if(pVM.type == RT_RT_BROAD) {
			mmBSW.bits.rt_rt_f = 1;
		}
		if(Glo::my()->getEtalon2()->isOpen())
			mmBSW.bits.gdbt = 1;
		pVM.bsw = mmBSW.word;
		pVM.bsw_etalonDevice = bcBSW.word;
		break;
	case MD_WM:
		pVM.bsw = mmBSW.word;
		bcBSW.bits.ef = 1;
		bcBSW.bits.rto = 1;
		bcBSW.bits.gdbt = 0;
		if(pVM.type == BC_RT_BROAD ||  pVM.type == MC_BROAD || pVM.type == MC_DATA_BROAD) {
			bcBSW.bits.ef = 0; bcBSW.bits.rto = 0;
		}
		pVM.bsw_etalonDevice = bcBSW.word;
		break;
	}


}


void Assistive::ReconstructMessageWM(DeviceMDCh* hdev, ValidateMess& mess)
{
	mess = MonitorAnalize(hdev, mess.number);
}

/// Если MessagesArray monitorAnalysis пустая, то анализируем весь стек словного монитора,
/// если нет, то отдаем найденное разобранное сообщение
ValidateMess 
Assistive::MonitorAnalize(DeviceMDCh* hdevWM, size_t number)
{
	if(monitorAnalysis.size() != 0) {
		if(number >= monitorAnalysis.size())
			return ValidateMess();
		return *monitorAnalysis[number];
	}

	ParsingEntireWmStack(hdevWM);

	// и отдаем запрашиваемое сообщение
	if(number >= monitorAnalysis.size())
		return ValidateMess();
	return *monitorAnalysis[number];

}


void 
Assistive::ParsingEntireWmStack(DeviceMDCh* hdevWM)
{
	// Анализ всего стека словного монитора
	WORD index = 0;
	WmIdStruct id;
	ValidateMess mess;
	int Size = 124;
	WORD Buf[124];

	monitorAnalysis.clear();
	if(!pCurrentArray)
		return;

	for (size_t j = 0; j < pCurrentArray->size(); j++) {
		ValidateMess* pM = (*pCurrentArray)[j];
		switch(pM->type) {
		case BC_RT:
		{
			//Size = 4 + pM->data_count() * 2;
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			for (size_t i = 0; i < pM->data_count(); i++) {
				mess.data[i] = hdevWM->sc_getRam(index++);
				id.val = hdevWM->sc_getRam(index++);
			}
			//mess.stat1.status = hdevWM->sc_getRam(index++);
			//id.val = hdevWM->sc_getRam(index++);
			// откат указателя
			//index --; index --;
			break;

		}
		case RT_BC:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index, 2 + pM->data_count() * 2);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			//mess.stat1.status = hdevWM->sc_getRam(index++);
			//id.val = hdevWM->sc_getRam(index++);
			//for (int i = 0; i < (mess.com1.command & 0x1F); i++)
			//index += 2;
			break;
		}
		case RT_RT:
		{
					  hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index, 4 + pM->data_count() * 2);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			mess.com2.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			//mess.stat1.status = hdevWM->sc_getRam(index++);
			//id.val = hdevWM->sc_getRam(index++);
			/*if(!Glo::my()->getEtalon2()->isOpen() || mess.stat1.partsSW.address != mess.com1.partsCW.address || \
				id.bits.cd == 1 || id.bits.brcst == 1 || id.bits.ch_b_a != (currentChannel == CUR_CH_B) || \
				id.bits.com_dat != 1 || id.bits.error == 1 || id.bits.wf == 0)*/ {
					// откат указателя
					//index --; index --;
				//index += 2;
					break;
			}			  					  
			for (size_t i = 0; i < pM->data_count(); i++) {
				mess.data[i] = hdevWM->sc_getRam(index++);
				id.val = hdevWM->sc_getRam(index++);
			}
			//mess.stat2.status = msp_ReadRam(hdevWM, index ++);
			//id.val = msp_ReadRam(hdevWM, index ++);
			//if(!Glo::my()->getEtalon2()->isOpen() || mess.stat1.partsSW.address != mess.com1.partsCW.address || \
			//	id.bits.cd == 1 || id.bits.brcst == 1 || id.bits.ch_b_a != (currentChannel == CUR_CH_B) || \
			//	id.bits.com_dat != 1 || id.bits.error == 1 || id.bits.wf == 0) {
			//		// откат указателя
			//		index --; index --;
			//		break;
			//}			  					  
					  
			break;
		}
		case BC_RT_BROAD:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index, 2 + pM->data_count() * 2);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			for (size_t i = 0; i < pM->data_count(); i++) {
				mess.data[i] = hdevWM->sc_getRam(index++);
				id.val = hdevWM->sc_getRam(index++);
			}
			break;
		}
		case RT_RT_BROAD:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index, 4 + pM->data_count() * 2);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			mess.com2.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			//mess.stat1.status = hdevWM->sc_getRam(index++);
			//id.val = hdevWM->sc_getRam(index++);
			/*if(!Glo::my()->getEtalon2()->isOpen() || mess.stat1.partsSW.address != mess.com1.partsCW.address || \
				id.bits.cd == 1 || id.bits.brcst == 1 || id.bits.ch_b_a != (currentChannel == CUR_CH_B) || \
				id.bits.com_dat != 1 || id.bits.error == 1 || id.bits.wf == 0)*/ {
					// откат указателя
					//index --; index --;
				//index += 2;
					break;
			}			  					  
			for (size_t i = 0; i < pM->data_count(); i++) {
				mess.data[i] = hdevWM->sc_getRam(index++);
				id.val = hdevWM->sc_getRam(index++);
			}						   
			break;
		}
		case MC:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			//mess.stat1.status = hdevWM->sc_getRam(index++);
			//id.val = hdevWM->sc_getRam(index++);
			/*if(!Glo::my()->getEtalon2()->isOpen() || mess.stat1.partsSW.address != mess.com1.partsCW.address || \
				id.bits.cd == 1 || id.bits.brcst == 1 || id.bits.ch_b_a != (currentChannel == CUR_CH_B) || \
				id.bits.com_dat != 1 || id.bits.error == 1 || id.bits.wf == 0)*/ {
					// откат указателя
					//index --; index --;
					//break;
			}				  
			break;
		} 
		case MC_DATA_TX:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			//mess.stat1.status = hdevWM->sc_getRam(index++);
			//id.val = hdevWM->sc_getRam(index++);
			/*if(!Glo::my()->getEtalon2()->isOpen() || mess.stat1.partsSW.address != mess.com1.partsCW.address || \
				id.bits.cd == 1 || id.bits.brcst == 1 || id.bits.ch_b_a != (currentChannel == CUR_CH_B) || \
				id.bits.com_dat != 1 || id.bits.error == 1 || id.bits.wf == 0)*/ {
					// откат указателя
					//index --; index --;
				//index += 2;
					break;
			}
			mess.data[0] = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			break;
		} 

		case MC_DATA_RX:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			mess.data[0] = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			//mess.stat1.status = hdevWM->sc_getRam(index++);
			//id.val = hdevWM->sc_getRam(index++);
			/*if(!pGlo::my()->getEtalon2()->isOpen() || mess.stat1.partsSW.address != mess.com1.partsCW.address || \
				id.bits.cd == 1 || id.bits.brcst == 1 || id.bits.ch_b_a != (currentChannel == CUR_CH_B) || \
				id.bits.com_dat != 1 || id.bits.error == 1 || id.bits.wf == 0)*/ {
					// откат указателя
					//index --; index --;
				//index += 2;
					break;
			}			  
			break;
		}
		case MC_BROAD:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			break;
		}
		case MC_DATA_BROAD:
		{
			hdevWM->sc_ReadRamBlock(index, Size, Buf);

			//hdevWM->sc_callRamBlock(index);
			//hdevWM->sc_readCallRam();
			mess.com1.command = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			mess.data[0] = hdevWM->sc_getRam(index++);
			id.val = hdevWM->sc_getRam(index++);
			break;
		}
		};
		monitorAnalysis.add(&mess);
	}
}


// return - true - нет ошибок, false - иначе
bool 
Assistive::GetErrorCompareMessageWm(QString & errDetail)
{
	size_t errors = 0;
	tun_struct tuning = *Glo::my()->getTune();	
	WORD mask = tuning.exParams.mode_extended ? 0xFFFF : 0xFF00;		

	if(!check((mask & targetMessage.bsw_etalonDevice) == (mask & etalonMessage.bsw_etalonDevice), errDetail, STR_BSW_ETALON_DEVICE))
		errors ++;
	if(!check(targetMessage.com1.command == etalonMessage.com1.command, errDetail, STR_CMD))
			errors ++;

	bool dataOK = true;
	for(size_t i=0; i<targetMessage.data_count(); i++) {
		if(targetMessage.data[i] != etalonMessage.data[i]) {
			dataOK = false;
			break;
		}
	}
		
	if(etalonMessage.type == RT_RT || etalonMessage.type == RT_RT_BROAD || \
		etalonMessage.type == RT_BC || etalonMessage.type == MC_DATA_TX ) 	{
	}
	else {	 
		if(!check(dataOK, errDetail, STR_DATA))
							errors ++;
	}

	return (errors == 0);
}


void
Assistive::WriteComparisonResultToDetailStrToWM(QString  errDetail)
{
	QString  str , tmp;
	
	tmp = QString("Значение:      получено      эталон\n");
	str += tmp;
	tmp = QString("  BSW-ЭУ       0x%1        0x%2\n")
		.arg(targetMessage.bsw_etalonDevice, 4, 16, QLatin1Char('0'))
		.arg(etalonMessage.bsw_etalonDevice, 4, 16, QLatin1Char('0'));
	str += tmp;
	tmp = QString("  КС           0x%1        0x%2\n")
		.arg(targetMessage.com1.command, 4, 16, QLatin1Char('0'))
		.arg(etalonMessage.com1.command, 4, 16, QLatin1Char('0'));
	str += tmp;
	switch(etalonMessage.type) {
			case BC_RT :	
			case RT_BC :
			case BC_RT_BROAD :
			case MC	:		
			case MC_DATA_TX	:
			case MC_DATA_RX	:
			case MC_BROAD	:
			case MC_DATA_BROAD :
				tmp = QString("  Число СД     %1             %2\n")
					.arg(targetMessage.data_count())
					.arg(etalonMessage.data_count());
				str += tmp;
				break;
				
			case RT_RT:
			case RT_RT_BROAD :
				tmp = QString("  КС2          0x%1        0x%2\n")
					.arg(targetMessage.com2.command, 4, 16, QLatin1Char('0'))
					.arg(etalonMessage.com2.command, 4, 16, QLatin1Char('0'));
				str += tmp;
				tmp = QString("  Число СД     %1             %2\n")
					.arg(targetMessage.data_count())
					.arg(etalonMessage.data_count());
				str += tmp;
				break;
	}
	if(etalonMessage.data_count() != 0) {
		tmp = QString(" Данные:  #:полученные(эталонные):");
		str += tmp;
		for(size_t i=0; i<etalonMessage.data_count(); i++) {
			if(! (i % 4))
				str += "\n";
			tmp = QString("%1:0x%2(0x%3)%4 ").arg(i+1,2,10)
				.arg(targetMessage.data[i], 4, 16, QLatin1Char('0'))
				.arg(etalonMessage.data[i], 4, 16, QLatin1Char('0'))
				.arg((targetMessage.data[i] != etalonMessage.data[i]) ? "*" : " ");
			str += tmp;
		}
		str += "\n";
	}

	bool wasError = false;
	if(!errDetail.isEmpty()) {
		str += "*!* Ошибочные части сообщения : " + errDetail + "\n\n";
		wasError = true;
	}


	tmp = QString("\n*%1* Сообщение №%2  тип: %3  %4\n")
				.arg(wasError ? "X" : "*")
				.arg(etalonMessage.number + 1)
				.arg(Utilitarian::GetDescriptionOfMessage(&etalonMessage, true))
				.arg((!errDetail.isEmpty()) ? " - c ОШИБКОЙ !" : "");

	saveString += tmp + str + "\n";
}


void 
Assistive::ReconstructMessageMM(DeviceMDCh* hdevMM, ValidateMess& mess)
{
	/*
	Почему не записываем loopback ?
	*/

	WORD index = mess.number;
	WORD delta = 0x0400;

	//cash_RefreshRamPreparationOnly(hdevMM, 0, 0xFFF);
	//cash_RefreshLatch(hdevMM);
	hdevMM->sc_ReadRamBlock(0, 0xfff);
	
	mess.bsw = hdevMM->sc_getRam(delta + index * 4);
	WORD pData = hdevMM->sc_getRam(delta + index * 4 + 2);
	mess.com1.command = hdevMM->sc_getRam(delta + index * 4 + 3);

	index = pData;

	switch (mess.type)
	{
	case BC_RT:
	case BC_RT_BROAD:
		for(size_t i=0; i<mess.data_count(); i++)
			mess.data[i] = hdevMM->sc_getRam(index++);
		if(mess.type == BC_RT)
			mess.stat1.status = hdevMM->sc_getRam(index++);
		break;
	case RT_BC:
		mess.stat1.status = hdevMM->sc_getRam(index++);
		for(size_t i=0; i<mess.data_count(); i++)
			mess.data[i] = hdevMM->sc_getRam(index++);
		break;
	case RT_RT:
	case RT_RT_BROAD:
		mess.com2.command = hdevMM->sc_getRam(index++);
		//mess.loopback =  msp_ReadRam(hdevMM, index++);
		mess.stat1.status = hdevMM->sc_getRam(index++);
		for(size_t i=0; i<mess.data_count(); i++)
			mess.data[i] = hdevMM->sc_getRam(index++);
		if(mess.type == RT_RT)
			mess.stat2.status = hdevMM->sc_getRam(index++);
		break;
	case MC:		
		//mess.loopback =  msp_ReadRam(hdevMM, index++);
		mess.stat1.status = hdevMM->sc_getRam(index++);
		break;
	case MC_DATA_TX:		
		//mess.loopback =  msp_ReadRam(hdevMM, index++);
		mess.stat1.status = hdevMM->sc_getRam(index++);
		mess.data[0] = hdevMM->sc_getRam(index++);
		break;
	case MC_DATA_RX:				
		mess.data[0] = hdevMM->sc_getRam(index++);
		//mess.loopback =  msp_ReadRam(hdevMM, index++);
		mess.stat1.status = hdevMM->sc_getRam(index++);
	case MC_BROAD:		
		//mess.loopback =  msp_ReadRam(hdevMM, index++);
		break;
	case MC_DATA_BROAD:		
		mess.data[0] = hdevMM->sc_getRam(index++);
		//mess.loopback =  msp_ReadRam(hdevMM, index++);
		break;

	default:
		break;
	}

}


// return - true - нет ошибок, false - иначе
bool 
Assistive::GetErrorCompareMessageMm(QString & errDetail)
{	
	size_t errors = 0;
	tun_struct tuning = *Glo::my()->getTune();	
	WORD mask = tuning.exParams.mode_extended ? 0xFFFF : 0xFF00;		
	QString  str , tmp;
	//QString  errDetail;

	// сравнение эталонного и полученного значений
	if(!check((mask & targetMessage.bsw) == (mask & etalonMessage.bsw), errDetail, STR_BSW))
		errors ++;
	if(!check((mask & targetMessage.bsw_etalonDevice) == (mask & etalonMessage.bsw_etalonDevice), errDetail, STR_BSW_ETALON_DEVICE))
		errors ++;
	if(!check(targetMessage.com1.command == etalonMessage.com1.command, errDetail, STR_CMD))
			errors ++;

	if(etalonMessage.type != BC_RT_BROAD && etalonMessage.type != MC_BROAD && etalonMessage.type != MC_DATA_BROAD && \
		Glo::my()->getEtalon2()->isOpen()) {
		if(!check(targetMessage.stat1.status == etalonMessage.stat1.status, errDetail, STR_STATUS))
			errors ++;
	}
	if(etalonMessage.type != RT_RT && etalonMessage.type != RT_RT_BROAD ) {
		if(!check(targetMessage.com2.command == etalonMessage.com2.command, errDetail, STR_CMD2))
			errors ++;
		if(Glo::my()->getEtalon2()->isOpen()) {
			if(!check(targetMessage.stat2.status == etalonMessage.stat2.status, errDetail, STR_STATUS2))
				errors ++;
		}
	}

	bool dataOK = true;
	for(size_t i=0; i<targetMessage.data_count(); i++) {
		if(targetMessage.data[i] != etalonMessage.data[i]) {
			dataOK = false;
			break;
		}
	}
		
	/// нужно ли проверять данные
	bool dataMustBeChecked = false;
	switch (etalonMessage.type)
	{
	case BC_RT:
	case BC_RT_BROAD:
	case MC_DATA_RX:				
	case MC_DATA_BROAD:		
		dataMustBeChecked = true;
		break;
	case RT_BC:	
	case RT_RT:
	case RT_RT_BROAD:
	case MC_DATA_TX:
		if(Glo::my()->getEtalon2()->isOpen())
			dataMustBeChecked = true;
		break;
	}
	if(dataMustBeChecked) {
		if(!check(dataOK, errDetail, STR_DATA))
							errors ++;
	}

	return (errors == 0);
}


bool Assistive::WriteSaveString(QString  filename)
{
	QFile file(filename);
	if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
		return false;
	QTextStream arc(&file);
	arc.setCodec("UTF-8");
	
	arc << (saveString);
	
	file.close();		
	return true;
}


QString  Assistive::modeToString(int mode, bool large) 
{

	QString   smode;
	if(mode & MODE_BC) {
		smode += large ? "Контроллер шины": "КШ";
	}
	if(mode & MODE_RT) {
		if(!smode.isEmpty())
			smode +=", ";
		smode = large ? "Оконечное устройство" : "ОУ";
	}
	if(mode & MODE_MM) {
		if(!smode.isEmpty())
			smode +=", ";
		smode = large ? "Монитор сообщений" : "МС";
	}
	if(mode & MODE_MW) {
		if(!smode.isEmpty())
			smode +=", ";
		smode = large ? "Словный монитор" : "СМ";
	}

	return smode;
}



QString  Assistive::GetTime()
{
	QString  str;
	QTime time = QTime::currentTime();
	str = QString("%1:%2:%3.%4 ").arg(time.hour()).arg(time.minute()).arg(time.second()).arg(time.msec());

	return str;
}

QString  Assistive::DecodeTime(const QTime& time)
{
	QString  str;
	str = QString("%1:%2:%3.%4 ").arg(time.hour()).arg(time.minute()).arg(time.second()).arg(time.msec());

	return str;
}

#define SEC_MS	1000
#define MIN_MS	(SEC_MS * 60)
#define HOUR_MS	(MIN_MS * 60)

QTime Assistive::DiffTimes(const QTime & beg, const QTime & end )
{
	int diff = beg.msecsTo(end);
	return QTime(diff / HOUR_MS, 
			  (diff % HOUR_MS) / MIN_MS, 
			  (diff % MIN_MS) / SEC_MS,
			   diff % SEC_MS);
}


void Assistive::SimpleWait()
{
	unsigned int tm = Glo::my()->getTune()->time_gap * Glo::my()->getArray()->size() + Glo::my()->getArray()->size();
	QThread::msleep(tm);
}


bool Assistive::check(bool equal, QString & err, const QString  desc) 
{
	if(equal) 
		return true;
	addToLine(err, desc);
	return false;
}

void Assistive::addToLine(QString & oldStr, QString  newStr, const QString & delim)
{
	if(oldStr.isEmpty())
		oldStr = newStr;
	else
		oldStr += (delim + newStr);
}

short Assistive::GetNumberRoundsForSA(tun_struct* tune)
{
	short retVal = 1;
	tun_struct tuning = (tune == NULL) ? (*Glo::my()->getTune()) : (*tune);
	checkSAs(tuning.rt.sa1, tuning.rt.sa2);

	if(tuning.rt.diapason) 
	  retVal = abs(tuning.rt.sa2 - tuning.rt.sa1) + 1;
	
	return retVal;
}


short Assistive::GetNumberRoundsForSA(tun_struct_trm* tune)
{
	short retVal = 1;

	checkSAs(tune->sa1, tune->sa2);

	if(tune->diapason) 
	  retVal = abs(tune->sa2 - tune->sa1) + 1;
	
	return retVal;
}
//
short Assistive::GetInitialValueOfSA(tun_struct* tune)
{
	short retVal = 0;
	tun_struct tuning = (tune == NULL) ? (*Glo::my()->getTune()) : (*tune);
	checkSAs(tuning.rt.sa1, tuning.rt.sa2);

	if(tuning.rt.diapason) 
		retVal = (tuning.rt.sa2 > tuning.rt.sa1) ? tuning.rt.sa1 : tuning.rt.sa2;
	else 
		retVal = tuning.rt.sa1; 	
	return retVal;
}


short Assistive::GetInitialValueOfSA(tun_struct_trm* tune)
{
	short retVal = 0;
	if(tune == NULL)
		return retVal;

	checkSAs(tune->sa1, tune->sa2);

	if(tune->diapason) 
		retVal = (tune->sa2 > tune->sa1) ? tune->sa1 : tune->sa2;
	else 
		retVal = tune->sa1; 	
	return retVal;
}


void
Assistive::checkSAs(WORD& sa1, WORD& sa2)
{
	WORD tmp;
	if(sa1 < 0 || sa1 > 30) 
		sa1 = 1;
	if(sa2 <0 || sa2 > 30) 
		sa2 = 30;
	if(sa1 > sa2) {
		tmp = sa1;
		sa1 = sa2;
		sa2 = tmp;
	}
}

QString 
Assistive::ExplanationOfDifferences(WORD bswRec, WORD bswEtl, MODES_DEVICE mode)
{
	QString retVal;
	WORD diff = bswRec ^ bswEtl;
	switch(mode) {
		case MD_BC: {
			Mode_BC m(NULL);
			retVal =  m.DecodeBSW(diff);
		}break;
		case MD_RT: {
			Mode_RT m(NULL);
			retVal =  m.DecodeBSW(diff);
		}break;
		case MD_MM: {
			Mode_MM m(NULL);
			retVal =  m.DecodeBSW(diff);
		}break;
	}
	if(!retVal.isEmpty())
		retVal = QString("(") + retVal + QString(")");

	return retVal;
}

void 
Assistive::titleToDump(DeviceMDCh* pTarget, LaunchParameters* pParm)
{
	saveString += QString("\n**** Целевое Устройство (ЦУ) : %1, канал %2, режим - %3  (%4),  %5МГц  ПА=%6 \n")
					.arg(pTarget->deviceName())
					.arg((pParm->curChannel == ECHANNEL_A) ? "А" : "Б")
					.arg(modeToString(pParm->targetMode, true))
					.arg(pParm->onLine?"on line":"off line")
					.arg((pTarget->getClock() == CLOCK_16MHz) ? "16" : "12")
					.arg(pParm->sa);

}