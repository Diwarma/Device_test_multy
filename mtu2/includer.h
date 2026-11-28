#ifndef _INCLUDER__H
#define _INCLUDER__H

#include <vector>
#include "anlib.h"
#include <QString>
#include "qevent.h"
#include "ExCh.h"

#define ET1 0x8
#define ET2 0x4
#define TRG 0x10

const QString TITLE_NAME_PROGRAMM = "ТЕСТИРОВАНИЕ ИНТЕРФЕЙСНЫХ МОДУЛЕЙ МКПД";

const int VERSION_HIGH = 1;
const int VERSION_LOW = 0;
const QString VERSION_ADDITION("_7");
//
#ifdef _DEBUG
	const QString TVS = "Debug";
#else
	const QString TVS = "Release";
#endif
//
//using namespace std;
//// For serialization
//
const QString TITLE_XML("<?xml version=\"1.0\" encoding=\"UTF-8\"?>");
const QString LABEL_MTU("MTU_CFG");
const int VERSION_MTU = (VERSION_HIGH * 100) + VERSION_LOW;

const QString LINE_DASH = "---------------------------------------------------------------------------------------------\n";
//


#define X_MAX_DEVICES 16 // ограничение на число подключаемых устройств
#define MAX_STD_FORMATS 10

#define ADDRESS(command)  ((command >> 11) & 0x1F)
#define SUBADDR(command)  ((command >> 5) & 0x1F)
#define COMMAND(adr, t_r, sa, wc)  ((adr << 11) & (t_r?0x400:0) & ((sa & 0x1F) << 5) & (((wc>=MAX_DATA_COUNT)?0:wc) & 0x1F))
#define IS_TRANSMIT(x)	 (!!(x & 0x0400))
#define IS_BROADCAST(x)	 (!!((x & 0xF800) == 0xF800))
#define WC_CODE(x) (((x & 0x001F) == 0) ? MAX_DATA_COUNT : (x & 0x001F))
#define CODE(x) (x & 0x001F)
#define BITS_STATUS(x) (x & 0x07FF)
#define MAKE_ADDR2(adr1) ((adr1 + 1) & 0xF)

const size_t MAX_NUM_MESSAGE_IN_FRAME = 64;
const size_t MAX_DATA_COUNT = 32;
const size_t MAX_SA_COUNT = 32;

const size_t RT_CIRCULAR_BUFFER_SIZE = 2048;

const WORD ADDR_TRM_BUFFER_RT = 0x0260;
const WORD ADDR_REC_CIRCULAR_BUFFER_RT = 0x0800;

const WORD SHIFT_BC_STACK_BLOCK_GAPTIME = 2;
const WORD SHIFT_BC_STACK_BLOCK_POINTER = 3;
const WORD BC_BEGIN_BLOCK_MESSAGES = 0x0108;
const WORD BC_SIZE_BLOCK_MESSAGES = 38;

const size_t PROTRACTION_MAX = 2;

const QString DESCRIPTION_TEST_BASE = "Базовые настраиваемые тесты";
const QString DESCRIPTION_TEST_CIRCULAR = "Циклическая передача сообщения";
const QString DESCRIPTION_TEST_TRANSMITER = "Тесты приёмопередатчиков";
//const QString DESCRIPTION_TEST_RAM = "Тесты ОЗУ";

const QString s12MHz = "f12MHz";
const QString s16MHz = "f16MHz";
const QString s24MHz = "f24MHz";
const QString s48MHz = "f48MHz";


#define	MODE_NONE		0
#define	MODE_BC			0x01
#define	MODE_RT			0x02
#define	MODE_MM			0x04
#define	MODE_MW			0x08
#define ALL_MODE        MODE_BC | MODE_RT | MODE_MW | MODE_MM

#define SIZE_BUFFER_CURR_DIRECTORY 2048

// flags
#define ENVIR_TESTER	1
#define ENVIR_ETALONS	2
#define ENVIR_BOTH		3

const QString RES_FAIL  = " - СБОЙ  ";
const QString RES_NORMA = " + Норма ";

static QString DecodeTypeMess [][3] = {
    { QString("UNDEF") , QString(""), "???"}, //0
	{ "BC->RT" , "КШ-ОУ", "BC-RT"}, // 1
	{ "RT->BC" , "ОУ-КШ", "RT-BC"}, //2
	{ "RT->RT" , "ОУ-ОУ", "RT-RT"}, //3
	{ "BC->RT BROADCAST" , "ГРУППОВАЯ КШ-ОУ", "BC-RT-BROAD"}, //4 BC_RT_BROAD
	{ "RT->RT BROADCAST" , "ГРУППОВАЯ ОУ-ОУ", "RT-RT-BROAD"}, // RT_RT_BROAD
	{ "MODECODE" , "КУ", "MC"}, // MC	
	{ "MODECODE TX" , "КУ ПРД.", "MC-TX"}, // MC_DATA_TX
	{ "MODECODE RX" , "КУ ПРМ.", "MC-RX"}, // MC_DATA_RX
	{ "MODECODE BROADCAST" , "ГРУППОВАЯ КУ", "MC-BROAD"}, // MC_BROAD
	{ "MODECODE BROADCAST RX" , "ГРУППОВАЯ КУ ПРМ.", "MC-BROAD-RX"}, //MC_DATA_BROAD
	{ "RT->RT RECIEVE" , "ОУ-ОУ (ПРИЁМ)", "RT-RT-REC"} //
};

static QString DecodeMCTypeMess [][2] = {
    { QString("DBC") , QString("Принять управление интерфейсом")}, //0
	{ "Synchro" , "Синхронизация"}, // 1
	{ "Status" , "Передать ОС"}, //2
	{ "SelfTest" , "Начать самоконтроль ОУ"}, //3
	{ "Shutdown" , "Блокировать передатчик"}, //4 
	{ "OverShut" , "Разблокировать передатчик"}, // 5
	{ "ShutdownTF" , "Блокировать признак неисправности ОУ"}, // 6
	{ "OverShutTF" , "Разблокировать признак неисправности ОУ"}, // 7
	{ "ResetRT" , "Установить ОУ в исходное состояние"}, // 8
	{ "-reserved-" , "-зарезервировано-"}, // 9
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"}, // 15
    { "Vectormsp_WORD" , "Передать векторное слово"}, // 16
	{ "SynchroDW" , "Синхронизация (с СД)"}, // 17
	{ "LastComm" , "Передать последнюю команду"}, //18
	{ "BIT" , "Передать слово ВСК ОУ"}, // 19
	{ "Shutdown_i" , "Блокировать i-й передатчик"}, // 20
	{ "OverShut_i" , "Разблокировать i-й передатчик"}, // 21
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
	{ "-reserved-" , "-зарезервировано-"},
};

const int MyEventType = QEvent::User + 5;

class MyEvent : public QEvent
{
public:
    MyEvent():
		QEvent((QEvent::Type)MyEventType)
	{}
}; 


#define BC_TIMESLOT_MESSAGES 0


typedef union _CFG6_
{
    _CFG6_():word(0){}
	struct bits {
        WORD
			ecod_fp : 1,
			ecod_hp : 1,
			edecb : 1,
			edeca : 1,
			reservs : 9,
			icoe : 1,
			eca : 1,
			reserv : 1;
	} bits;
    WORD word;
} CFG6_;


enum MODES_DEVICE {

	MD_IDLE = 0,
	MD_BC = 1,
	MD_RT = 2,
	MD_MM = 4,
	MD_WM = 8
};

enum CURRCHANNEL {	
	CUR_CH_A = 1,
	CUR_CH_B = 2
};

enum RESULT {
		RES_OK,
		RES_ERROR,
		RES_EXCEPTION,
		RES_BAD_PARAMETER,
		RES_FAIL_CONDITION //
};

enum ROLE_OF_DEVICE {
		ROLE_NONE, 
		ROLE_TD,  
		ROLE_ETALON,
		ROLE_ETALON_2
};

enum ECHANNEL {
		ECHANNEL_A = 1, 
		ECHANNEL_B = 2, 
		ECHANNEL_AB = 3
};

//
enum TYPE_DEVICE_LOGIC {
	TYPE_DEV_UNDEF =  0,
	TYPE_DEV_BU61580 ,
	TYPE_DEV_TFL,
	TYPE_DEV_TESTER,
	TYPE_DEV_MIXER,
	TYPE_DEV_MULTIPORT,
	TYPE_DEV_VIRTUAL_RT,
	//TDB_USB = 7
};

enum TYPE_DEVICE_BUS {
	TDB_UNDEFINE = 0,
	TDB_PCI,
	TDB_USB,
	TDB_VXI,
	TDB_NULL,
	TDB_ETHERNET
};
/*
struct TYPE_DEVICE {
	
	TYPE_DEVICE(TYPE_DEVICE_LOGIC log = TYPE_DEV_UNDEF, TYPE_DEVICE_BUS tbus = TDB_UNDEFINE):
		logic(log),
		bus(tbus)
	{}
	
	bool admissibility();
	bool operator ==(const TYPE_DEVICE& type);
	bool operator !=(const TYPE_DEVICE& type);
	bool change(TYPE_DEVICE type);
	//TYPE_DEVICE_LOGIC logic;
	//TYPE_DEVICE_BUS bus;
};
*/

// clock
enum CLOCK_OF_DEVICE {
		CLOCK_16MHz = 0,
		CLOCK_12MHz = 1,
		CLOCK_24MHz = 2,
		CLOCK_48MHz = 3
};

enum MEMORY {
		MEM_INTERNAL,
		MEM_EXTERNAL
};


typedef struct BlockOfStack_ {
    WORD bsw;
    WORD time;
    WORD pointer;
    WORD command;
} BlockOfStack;


typedef struct AbstractDeviceParamsInfo {

		AbstractDeviceParamsInfo():
			slot(-1),
			modes(ALL_MODE),
			freq(CLOCK_16MHz),
			mem(MEM_INTERNAL),
			cashOn(false),
			usbPwrExtern(true),
			role(ROLE_NONE)
		{}

		bool operator ==(const AbstractDeviceParamsInfo& adp);

		int slot;
		//TYPE_DEVICE typeDevice;
		ROLE_OF_DEVICE role;
		CLOCK_OF_DEVICE freq;	
		MEMORY mem;
		ADDR MemSize = 0;
		size_t modes = 0;
		bool cashOn;
		bool usbPwrExtern;

} AbstractDeviceParams;


struct INI_TUNE {
		INI_TUNE()
			{toDefault();}
		
		AbstractDeviceParams devParams;

		bool findDevice;
		bool findIgnoreTypeDevice;

		//bool busy;
        QString nameDevice = "NameDev";
        QString sn;
		
		signed short vendorID;
		signed short deviceID;
		//signed short subsystemID;
		//

		bool isBusy(){
			Device* dev;
			DeviceManager::self()->getDevice(devParams.slot, dev);
			return dev->isBusy();
		}
	
		void reset() {
			devParams.role = ROLE_NONE;
			devParams.freq = CLOCK_16MHz;
			devParams.mem = MEM_INTERNAL;
		}
		void toDefault() {
			//is_usb = false;
			devParams.mem = MEM_INTERNAL;
			devParams.role = ROLE_NONE;
			devParams.freq = CLOCK_16MHz;
			devParams.slot =-1;
			devParams.cashOn = true;
			devParams.usbPwrExtern = false;
			//busy = false;
			nameDevice = "";
			findDevice = false;
			findIgnoreTypeDevice = false;
			vendorID = 0;
			deviceID = 0;
			//subsystemID = 0;
		}
		bool operator == (const INI_TUNE& r);
};



typedef struct TUNING
{
	TUNING(){
		ini();
		}
	struct bc_tune {
	  bool on;
	  bool off;
	  } bc;
	struct rt_tune {
	  bool diapason;
      WORD	sa1;
      WORD	sa2;
	  } rt;
	ECHANNEL	  channel; // CHANNEL_..
	BYTE  address;
	int	  mode;    // MODE_..
	bool  off_filter;	
	bool  mode_alter_status;
	// для сообщений
	int time_gap;
	bool stopTestsOnError;
	struct extendParams_ {
		bool cfg2_oid;
		bool mode_extended;
		CFG6_ cfg6_;
	} exParams;

	bool operator ==(const TUNING& ts);

	void ini(void)
		{
		bc.on = true;
		bc.off = false;
		rt.diapason = false;
		rt.sa1 = 1;
		rt.sa2 = 30;
		channel = ECHANNEL_AB;
		address = 0;
		mode = MODE_BC | MODE_RT;
		off_filter = false;
		exParams.mode_extended = true;
		exParams.cfg2_oid = true;
		mode_alter_status = true;
		time_gap = BC_TIMESLOT_MESSAGES;
		stopTestsOnError = false;
		//for(int i=0;i<MAX_NUM_SET_MESS;i++)
		//		pres_mess[i] = true;
		}
} tun_struct;


typedef struct TUNING_TRM
{
	TUNING_TRM(){
		ini();
		}
	bool diapason;
	WORD	sa1;
	WORD	sa2;

	ECHANNEL	channel; // CHANNEL_..
	BYTE  address;

	bool operator ==(const TUNING_TRM& ts);

	void ini(void)
		{
		diapason = false;
		sa1 = 1;
		sa2 = 30;
		channel = ECHANNEL_AB;
		address = 0;
		}
} tun_struct_trm;


//class DeviceMDCh;

enum ROUNDER {
        REPEAT,
		INFINITE,
		ONCE
	};

typedef union CSTRUCTmsp_WORD
{
    CSTRUCTmsp_WORD(): command(0){}
	bool operator ==(const CSTRUCTmsp_WORD& w);

	struct sws {
        WORD wc : 5;
        WORD sa : 5;
        WORD t_r : 1;
        WORD address : 5;
	} partsCW;
    WORD command;
} CWordStruct;

typedef union CSTRUCTID
{
	CSTRUCTID(): val(0){}
	struct sws {
        WORD mc : 1;
        WORD cd : 1;
        WORD ch_b_a : 1;
        WORD com_dat : 1;
        WORD error : 1;
        WORD brcst : 1;
        WORD this_rt : 1;
        WORD wf : 1;
        WORD gt : 8;
	} bits;
    WORD val;
} WmIdStruct;

typedef union SSTRUCTmsp_WORD
{
    SSTRUCTmsp_WORD(): status(0){}
	bool operator ==(const SSTRUCTmsp_WORD& w);

	struct sws {
    WORD
		bits : 11,
		address : 5;		
	} partsSW;
    WORD status;
} SWordStruct;


typedef union REG_ISR
{
    REG_ISR():word(0){}
	struct sws {
        WORD eom : 1;
        WORD ss_mc_pt : 1;
        WORD fe : 1;
        WORD bc_eof : 1;

        WORD scw_e : 1;
        WORD rt_cbr : 1;
        WORD tt_rol : 1;
        WORD rt_ape : 1;

        WORD bc_r : 1;
        WORD hf : 1;
        WORD mt_dsr : 1;
        WORD mt_csr : 1;

        WORD bt_csr : 1;
        WORD bt_tt : 1;
        WORD rp_er : 1;
        WORD mi : 1;
	} bits;
    WORD word;
} RegISR;


//// macro for type
enum TypeOfMess {
		UNDEF   =       0,
		BC_RT	=		1,
		RT_BC	=		2,
		RT_RT	=		3,
		BC_RT_BROAD	=	4,
		RT_RT_BROAD	=	5,
		MC			=	6,
		MC_DATA_TX	=	7,
		MC_DATA_RX	=	8,
		MC_BROAD	=	9,
		MC_DATA_BROAD =	10,
		RT_RT_RECIEVE 
};

typedef struct TUNEPROGRAMMFILES
{
	TUNEPROGRAMMFILES():
		logFile(true),
		logFileName("logFile.txt"),
		ofdat(true),
		ofdatFile("ofdat.txt"),
		dump(false),
		dumpOnlyError(false),
		bc(true),
		bcTrace("bc.txt"),
		rt(true),
		rtTrace("rt.txt"),
		mm(true),
		mmTrace("mm.txt"),
		wm(true),
		wmTrace("wm.txt"),
		helpFile("help.html")
	{}
	bool logFile;
	QString logFileName;
	
	bool ofdat;
	QString ofdatFile;
	QString ofdatFolder;

	bool dump;
	bool dumpOnlyError;
	
	bool bc;
	QString bcTrace;
	
	bool rt;
	QString rtTrace;
	
	bool mm;
	QString mmTrace;
	
	bool wm;
	QString wmTrace;

	QString helpFile;

} FilesOfSerial;


typedef struct VALID_MESSAGE
{
	VALID_MESSAGE() : type(UNDEF),		  
		  number(0),
		  bsw(0),
		  bsw_etalonDevice(0),
		  bsw2_rt_rt_brd(0),
		  gapTime(0),
          bsw_SignOfCalculatedWord(false),
          bsw2_rt_rt_brd_SignOfCalculatedWord(false),
          bsw_etalonDevice_SignOfCalculatedWord(false),
          data_SignOfCalculatedWord(false)
			{
				for(size_t i=0; i<MAX_DATA_COUNT;i++) data[i] = i+1;
				com1.partsCW.sa = 1;
				com2.partsCW.sa = 1;
			}
	VALID_MESSAGE(const VALID_MESSAGE& rt ) {
		if(this == &rt)
			return;
		*this = rt;
		for(size_t i=0; i<MAX_DATA_COUNT; i++)
			this->data[i] = rt.data[i];
	}
	bool operator ==(const VALID_MESSAGE& vm);
	bool operator !=(const VALID_MESSAGE& vm) {
		return !(*this == vm);
	}
	bool operator ==(const WORD* pD);

	// Тип сообщения (формат по ГОСТу)
	TypeOfMess type; 
	CURRCHANNEL channel;
	size_t number;
	size_t indexRt; //для корректной обработки сбщ. - ОУ-ОУ ГРУППОВОЕ
	size_t indexWm; //для облегчения работы ReconstructMessageWM
    WORD bsw; // BSW
    bool bsw_SignOfCalculatedWord;
    WORD bsw2_rt_rt_brd; // для сообщений ОУ-ОУ ГРУППОВОЕ
    bool bsw2_rt_rt_brd_SignOfCalculatedWord;
    WORD bsw_etalonDevice; // BSW эталонного у-ва
    bool bsw_etalonDevice_SignOfCalculatedWord;
    bool data_SignOfCalculatedWord;
    WORD loopback;
	WORD etalonLoopback; // для off-line режима
    WORD gapTime;
    WORD option; // опции сообщения режима КШ

    CWordStruct com1;
    CWordStruct com2;
    SWordStruct stat1;
    SWordStruct stat2;
    WORD data[MAX_DATA_COUNT];

	// Число слов в командном сегменте сообщения
    size_t sizeInWordsCommandsSegment(void);
	// Число слов в ответном сегменте сообщения
    size_t sizeInWordsResponseSegment(void);
	// Число слов в сообщении
    size_t sizeInWordsWhole(void);
	// Число слов данных сообщения
	size_t data_count(void);
	// Размер памяти под заданное сообщение в циркулярном буфере ОУ
	size_t getRtCircleBufferSize(void);
	// Число блоков сообщений в стеке ОУ
	size_t getNumBlocksInRtStack(void) ;
	// Заполнить блок данных значением value
    void fillDataBlock(WORD value);
	//
	void defBcRt();

} ValidateMess;


// Инерционное гашение лампочек
class Protraction {
	size_t maxCount;
	size_t count;
	bool currValue;
	bool stableValue;
public:
	Protraction(): 
        maxCount(PROTRACTION_MAX),
        count(PROTRACTION_MAX),
        currValue(false),
        stableValue(false)
	{}
	bool change(bool val);
};


// Устройство 
class DeviceMDCh
{
	ExCh			ex;
	//msp_DEVHANDLE	hdev_;
	Device* hdev_;
	INI_TUNE		tune_;
	size_t			inspectors;
	ERR_CODE er;

	void CalcParameters();
	// Извлечение параметров из устройства
	// \return true - если устройство существует, false - в противном случае
	bool retrieveParamsFromDevice(INI_TUNE& params, size_t slot);

public:
	Protraction protraction;
	bool Selected = false;

	DeviceMDCh();
	~DeviceMDCh();

	bool open(int Number);
	//bool open(INI_TUNE devDescription);
	//bool open(AbstractDeviceParams* params);
	bool close();
	bool isOpen() const { return hdev_ != NULL;}
	ROLE_OF_DEVICE getRole() {return tune_.devParams.role;}
	//TYPE_DEVICE    getType() { return tune_.devParams.typeDevice;}
    QString deviceName() {return tune_.nameDevice;}
	int getSlot() {return tune_.devParams.slot;}
	CLOCK_OF_DEVICE getClock() {return tune_.devParams.freq;}
	//bool busy();
    //const msp_DEVHANDLE getHandle() const {return const_cast<const msp_DEVHANDLE>(hdev_);}
	const Device* getHandle() const { return hdev_; }
	unsigned int memorySize();

	INI_TUNE getParametersDevice();

	void setRole(ROLE_OF_DEVICE role) { tune_.devParams.role = role;}

	void start();
	void reset();
	void softReset();

	void ClearContext();

	ERR_CODE sc_ReadAllRegs();
	WORD sc_GetReg(ADDR number);
	ERR_CODE sc_AddReg(ADDR number, WORD value);
	ERR_CODE sc_WriteAllRegs();

	WORD sc_ReadReg(WORD number);
	ERR_CODE sc_WriteReg(WORD number, WORD value);

	ERR_CODE sc_callRam(ADDR Addr);
	ERR_CODE sc_callRamBlock(ADDR Addr, unsigned int Size = 62);
	ERR_CODE sc_readCallRam();
	WORD sc_getRam(ADDR Addr);
	ERR_CODE sc_getRamBlock(unsigned int begin, unsigned int size, WORD* buffer);

	ERR_CODE sc_AddRam(ADDR Addr, WORD value);
	ERR_CODE sc_AddRamBlock(ADDR Addr, WORD* buffer, unsigned int Size);
	ERR_CODE sc_WriteAddRam();

	ERR_CODE sc_ReadRamBlock(unsigned int begin, unsigned int size, WORD& buffer);
	ERR_CODE sc_WriteRamBlock(unsigned int begin, unsigned int size, WORD& buffer);
	ERR_CODE sc_ReadRamBlock(unsigned int begin, unsigned int size, WORD* buffer = nullptr);
	ERR_CODE sc_WriteRamBlock(unsigned int begin, unsigned int size, WORD* buffer);

    WORD sc_ReadRam(unsigned int cell);
	ERR_CODE sc_WriteRam(unsigned int cell, WORD value);

	void addToInspect();
	void releaseInspect();
	bool isInspected();
};


typedef class MessageInfo
{
	std::vector<ValidateMess> arr;
	size_t rtCBSize;
	bool change; //!
public :
	MessageInfo():
		change(true)
	{}

	bool operator ==(const MessageInfo& vm);

	size_t size() {
		return arr.size();
	}
	//
	bool add(ValidateMess* mess);
	//
	bool insert(ValidateMess* mess, size_t position);
	//
	ValidateMess* operator[] (size_t index) {
		if(index >= arr.size())
			return NULL;
		return &arr[index];
	}
	//
	void clear() { 
		arr.clear(); 
		change = true;
	}
	//
	bool del(size_t index) {
		if(index >= arr.size())
			return false;
		std::vector<ValidateMess>::iterator it = arr.begin();
		arr.erase(it + index);
		change = true;
		return true;
	}
	//
	size_t getRtCircleBufferSize(void) {
		if(!change)
			return rtCBSize;
		rtCBSize = 0;
		for(size_t i=0; i<arr.size(); i++)
			rtCBSize += arr[i].getRtCircleBufferSize();
		change = false;
		return rtCBSize;
	}
	//
	size_t getRtStackSize(void) {
		size_t rtStkSize = 0;
		for(size_t i=0; i<arr.size(); i++)
			rtStkSize += (arr[i].type == RT_RT_BROAD) ? 2 : 1;
		return rtStkSize;
	}

	void copy(MessageInfo* pArr);
} MessagesArray;


typedef struct Struct_StopON {
		Struct_StopON():
			messStopOnErr(false),
			frameStopOnErr(false),
			messStopOnSs(false), 
			frameStopOnSs(false)
		{}
		bool operator ==(const Struct_StopON& s);

		bool messStopOnErr;
		bool frameStopOnErr;
		bool messStopOnSs;
		bool frameStopOnSs;
} StopOn;	


typedef struct PARAMETERS_CIRCLE_FRAME {

	PARAMETERS_CIRCLE_FRAME() : 
		channel(ECHANNEL_AB),
		timeFrame(1),
		timeMess(0) 
	{}
	bool operator ==(const PARAMETERS_CIRCLE_FRAME& ts);

	ECHANNEL channel; // CHANNEL_..
    WORD timeFrame;
    WORD timeMess;
	StopOn stopOn;


} circle_params;



// Параметры устройства для единичного запуска
struct LaunchParameters
{
	LaunchParameters() {
		def();
	}

	MODES_DEVICE targetMode; // режим целевого (тестируемого) устройства	
	CURRCHANNEL curChannel; // текущий канал
	bool onLine; // вкл. приемо-передатчиков	
	BYTE address;
	BYTE sa;	
	bool messageKnowsOwnAddress;
	bool messageKnowsOwnSubaddress;
	bool messageKnowsOwnChannel; // сообщение знает свой канал
	bool modeExtended; //расширенный режим
	bool alterSwMode; // ОУ: альтернативный режим формирования ОС
    //WORD mmFilter;
	bool mmFilterOff;
	bool frameAutoRepit;	
    WORD timeFrame;
    WORD timeMess;
	
	void def(void){
		targetMode = MD_IDLE;
		curChannel = CUR_CH_A;
		address = 0;
		sa = 1;
		onLine = true;
		//mmFilter = 0xFFFF;
		frameAutoRepit = false;
		modeExtended = true;
		alterSwMode = true;
		messageKnowsOwnAddress = true;
		messageKnowsOwnSubaddress = true;
		messageKnowsOwnChannel = false;
		mmFilterOff = false;
		timeFrame = 0;
		timeMess = 0;
	}

	StopOn stopOn;
};

class Utilitarian;

struct TwoDimensional {
    WORD data [MAX_SA_COUNT][MAX_DATA_COUNT];

	size_t fullSize() { return MAX_SA_COUNT * MAX_DATA_COUNT;}
	void set(size_t sa, size_t numData, WORD value);
	void copy(TwoDimensional* pTd);
	void setDefaults(); 
};


//#define MAX_NUM_SET_MESS 40
class Glo {

	static Glo* pGlo_;
	MessagesArray setMessages_;
	MessagesArray messForLooping;
	MessagesArray messForTransmitterTest;
	MessagesArray MsgArrConfig;
	//LaunchParameters params_;
	TwoDimensional dataRtBuffTrm;
	DeviceMDCh target_;
	DeviceMDCh etalon_;
	DeviceMDCh etalon2_;
	tun_struct tuning_;
	circle_params circle_;
	tun_struct_trm tuneTT_;
	FilesOfSerial files_;

	Glo();
	~Glo() {if(pGlo_) delete pGlo_;}
public:

	static Glo* my() {
		if(pGlo_ == NULL)
			pGlo_ = new Glo;
		return pGlo_;		
	}

	MessagesArray* getArray() { return &setMessages_; }
	MessagesArray* getConfigArray() { return &MsgArrConfig; }
	MessagesArray* getArrayTT() {return &messForTransmitterTest;}

	size_t count() {return setMessages_.size();}
	ValidateMess* getMessage(size_t index) {
		if(index < setMessages_.size())
			return setMessages_[index];

		return NULL;
	}
	bool add(ValidateMess* mess) {return setMessages_.add(mess);}
	void clear() {setMessages_.clear();}
	///
	MessagesArray* getMessForLooping() {return &messForLooping;}
	//LaunchParameters* getLaunchParameters() {return &params_;}
	TwoDimensional* dataRtBuffer() 
		{return &dataRtBuffTrm;}
	DeviceMDCh* getTarget() {
		return &target_;}
	DeviceMDCh* getEtalon() {return &etalon_;}
	DeviceMDCh* getEtalon2() {return &etalon2_;}
	DeviceMDCh* getDeviceOnRole(ROLE_OF_DEVICE role);
	tun_struct* getTune() {return &tuning_;}
	tun_struct_trm* getTuneTT() {return &tuneTT_;}
	circle_params* getCircleParams() {return &circle_;}
	FilesOfSerial* getFiles() {return &files_;}
	void setMessDefault();
	//
	DeviceMDCh*  singleDevice(void);
	//
	bool assignDevice(AbstractDeviceParams* params , ROLE_OF_DEVICE role);
};


class Utilitarian
{
public:
    static QString MCtoStr(size_t n, bool rusOK = false) {
        QString retVal("Undefined!");
		return DecodeMCTypeMess[n & 0x1F][rusOK?1:0];
	}

    static QString GetDescriptionOfMessage(ValidateMess* pMess, bool rusOK = false);

    static QString GetDescriptionOfMessageType(TypeOfMess type, bool rusOK = false) {
        QString tp;
		return DecodeTypeMess[type][rusOK?1:0];
	}



    static QString GetIsrDescription(WORD wrd);

	static void SetMessagesDefault(MessagesArray& messArr);
	static short FillArraySameMessages(MessagesArray& messArr, ValidateMess& mess);
	static void SetTwoDimensionalBuffs(TwoDimensional* buff);

	static QString GetDescriptionOfDevice(DeviceMDCh* dev);
	static QString GetShortDescriptionOfDevice(DeviceMDCh* dev);	

    static QString GetDescriptionRole(ROLE_OF_DEVICE role);

    static QString GetDescriptionFrequence(CLOCK_OF_DEVICE freq);

	static bool GetDeviceInfoExParams(size_t slot, INI_TUNE& tune);

	// for serialization
	//static QString LogicToStr(TYPE_DEVICE type);
	//static QString BusToStr(TYPE_DEVICE type);
	static QString RoleToStr(ROLE_OF_DEVICE role);
	static QString ModesToStr(size_t modes);
	static QString ClockToStr(CLOCK_OF_DEVICE freq);
	static QString ChannelToStr(ECHANNEL chs);
	static QString RounderToStr(ROUNDER rnd);
	static QString CurChannelToStr(CURRCHANNEL ch);
	static QString TypeMessToStr(TypeOfMess type, short column = 0);

	//static TYPE_DEVICE TypeDevsFromStr(QString logic, QString bus);
	static ROLE_OF_DEVICE RoleFromStr(QString role);
	static size_t ModesFromStr(QString modes);
	static CLOCK_OF_DEVICE ClockFromStr(QString freq);
	static ECHANNEL ChannelFromStr(QString chs);
	static ROUNDER RounderFromStr(QString rnd);
	static CURRCHANNEL CurChannelFromStr(QString ch);
	static TypeOfMess TypeMessFromString(QString str, short column = 0);

};


typedef struct DEVICESAVEINFO
{
	DEVICESAVEINFO(): 
		present(false)
	{};

	bool operator ==(const DEVICESAVEINFO& dsi);

	bool present;
	AbstractDeviceParams devParams;

} DevSI;


enum TEST_SELECT {
		TS_BASE = 0,
		TS_ROUND = 1,
		TS_TRANSMIT = 2
};

typedef struct TESTS_SETUP
{
	FilesOfSerial files;

	bool operator ==(const TESTS_SETUP& ts);

	TEST_SELECT sel;

	struct BaseTest {
		tun_struct tune;
		MessagesArray arr;
		TwoDimensional trmBuffDatas;
	} base;
	struct RoundsTest {
		circle_params tune;
		MessagesArray arr;
	} round;
	struct TransmitterTest {
		tun_struct_trm tune;
		MessagesArray arr;
	} transm;
	//struct RamsTest {
	//	TestsRamAndRegisters tune;
	//} ram;

} TestsSetup;


typedef struct FULLCFGSTRUCT
{
    bool operator ==(const FULLCFGSTRUCT& fcs);
	bool operator !=(const FULLCFGSTRUCT& fcs);
	
	QString descr;

	DevSI target;
	DevSI etalon;
	DevSI etalon2;

	TestsSetup tests;

} FCS;


typedef struct RS_MESSAGE
{
  int type;
  int adr1; // 0-31
  int adr2;
  int sa1;  // 0-31
  int sa2;
  int msp_WORDcount; // sd
	unsigned short stat1;	
	unsigned short stat2;
  bool channel; // true - ch A, false - ch B;
  unsigned short data[MAX_DATA_COUNT];
// errors ?
} RS_mess;

typedef struct PRESENT_VAL
{
  int val;
  bool present;
} PresentValue;

#define UNDEF_VAL	0xFF

// bitflags for options
#define	RETRY_ENABLE	1 // Разрешение ВПС
#define CHANNEL_B		2
#define OFFLINE			4
#define RESERV_MASK		8 // Маскирование резервных разрядов
#define MASK_ER_RT		0x0010 // Маскирование флага "ошибка ОУ"
#define MASK_ER_SYS		0x0020 // Маскирование флага "ошибка подсистемы"
#define MASK_ER_BUSY	0x0040 // Маскирование ф. "занято"
#define MASK_REQUEST	0x0080 // Маскирование ф. "запрос на обслуживание"
#define MASK_ER_MESS	0x0100 // Маскирование ф. "ошибка в соообщении"

// bitflags for ctrl
#define CTRL_STATUS_SET_STOP 0x0600
#define CTRL_ON_ERROR_STOP 0x1800
// вместо спаренных флагов ^ вводим одиночные v
#define CTRL_STATUS_SET_STOP_MESS 0x0400
#define CTRL_STATUS_SET_STOP_FRAME 0x0200
#define CTRL_ERROR_STOP_MESS 0x1000
#define CTRL_ERROR_STOP_FRAME 0x0800
//
#define CTRL_AUTO_FRAME	0x0140
#define CTRL_FRAME_AUTO_REPIT	0x0100
#define CTRL_TIME		0x0020
#define CTRL_RETRY_1	0x0010 // Разр. ВПС с одним повтором
#define CTRL_RETRY_MAX	0x0018 // Разр. ВПС с двумя повторами
#define CTRL_TIMEOUT_22	0x0200
#define CTRL_TIMEOUT_50	0x0400
#define CTRL_TIMEOUT_130	0x0600



// for authetification
#define AUT_RTO			0x0200
#define AUT_ERROR		0x1000
#define AUT_FORMAT_ERR	0x0400
#define AUT_SYNCHRO		0x0002		
#define AUT_GOOD_DATA	(~0x0010)
#define AUT_INVALID		0x0001
#define AUT_STATUS_SET	0x0800
#define AUT_WRONG_ADDR	0x0008
#define AUT_LT_FAIL		0x0100

#define LOBYTE(w)           ((BYTE)(((WORD)(w)) & 0xff))
#define HIBYTE(w)           ((BYTE)((((WORD)(w)) >> 8) & 0xff))


typedef union BSW_BC_DESCRIPTOR
{
    BSW_BC_DESCRIPTOR():word(0){}
	struct BSW_D_B {
        WORD
			iw : 1,
			ist : 1,
			wce : 1,
			wsa_ng : 1,
			gdbt : 1,
			re_co : 2,
			mss : 1,
			ltf : 1,
			rto : 1,
			fe : 1,
			ss : 1,
			ef : 1,
			ch_a_b : 1,			
			som : 1,
			eom	: 1;			
	} bits;
    WORD word;
} BC_bsw;

typedef union BSW_RT_DESCRIPTOR
{
    BSW_RT_DESCRIPTOR():word(0){}
	struct BSW_D_B {
        WORD
			cwce : 1,
			rt_2cwe : 1,
			rtg_s_ae : 1,
			iw : 1,
			ids : 1,
			wce : 1,
			icw : 1,
			cbr : 1,
			ltf : 1,
			rto : 1,
			fe : 1,
			rt_rt_f : 1,
			ef : 1,
			ch_a_b : 1,
			som : 1,
			eom	: 1;
	} bits;
    WORD word;
} RT_bsw;


typedef union BSW_MM_DESCRIPTOR
{
    BSW_MM_DESCRIPTOR():word(0){}
	struct BSW_D_B {
        WORD
			cwce : 1,
			rt_2cwe : 1,
			rtg_s_ae : 1,
			iw : 1,
			ist : 1,
			wce : 1,
			_empty_ : 1,
			dsr : 1,
			gdbt : 1,
			rto : 1,
			fe : 1,
			rt_rt_f : 1,
			ef : 1,
			ch_a_b : 1,
			som : 1,
			eom	: 1;
	} bits;
    WORD word;
} MM_bsw;




typedef struct _TMessP {
	_TMessP();
	struct iTMessP {
		TypeOfMess itype;
		int adr_size;
		int adr[32];
		int sa_size;
		int sa[32];
		int wc_size; // размер комбо-бокса числа слов данных
		int wc[32];
	};
	iTMessP tmp[MAX_STD_FORMATS + 1];
} TMessP;


#endif
