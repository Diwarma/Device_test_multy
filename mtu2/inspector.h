#ifndef INSPECTOR_H
#define INSPECTOR_H

#include <QDialog>
#include "ui_inspector.h"
#include "includer.h"
#include "ramtestincluder.h"
#include "Mode_Idle.h"
#include <qtimer.h>

#define MAX_CELLS_WINDOW 104
#define COLUMN_IN_LINE 8 
#define MAX_INT_REGS 20
#define MAX_EXT_REGS 7
#define BUFF_SLOT 2

struct RegistersIn {
	int address;
	bool enable;
	QString name;
	QString reduct;
	WORD value;
	bool write;
} ;



static RegistersIn GlRegInter [] = 
{
	0, true, "Регистр маскирования прерывания", "imr", 0, true,
	1, true, "Первый конфигурационный регистр", "cfg1_", 0, true,
	2, true, "Второй конфигурационный регистр", "cfg2_", 0, true,
	3, true, "Регистр запуска/сброса", "srr", 0, true,
	3, true, "Регистр  указателя на стек команд", "csp", 0, false,
	4, true, "Регистр слова управления сообщением КШ", "bc_cw", 0, true,
	4, true, "Регистр слова управления подадресом ОУ", "rt_cw", 0, true, 
	5, true, "Регистр счетчика  метки времени ", "tt_reg", 0, true,
	6, true, "Регистр состояния прерывания", "isr", 0, true,
	7, true, "Третий конфигурационный регистр", "cfg3_", 0, true,
	8, true, "Четвёртый конфигурационный регистр", "cfg4_", 0, true,
	9, true, "Пятый конфигурационный регистр", "cfg5", 0, true,
	10, true, "Регистр указателя буфера данных ОУ/МШ", "rm_dsa", 0, true,
	11, true, "Регистр остатка времени кадра КШ", "bc_ftr", 0, false,
	12, true, "Регистр остатка времени текущего сообщения КШ", "bc_trnm", 0, false,
	13, true, "Регистр длительности кадра КШ\nРегистр командного слова сообщения ОУ\nРегистр слова срабатывания («монитор слов»)", "bcft_rtlc_mttw", 0, true,
	14, true, "Регистр ответного слова ОУ", "rt_sw", 0, false,
	15, true, "Регистр слова ВСК", "rt_bit_w", 0, false,
	17, true, "Идентификатор версии функциональной логики", "rev_id", 0, false,
	0x18, true, "Шестой конфигурационный регистр", "cfg6_", 0, true,
	-1, false, "", "", 0, false
};


static RegistersIn GlRegExtern [] = 
{
	AN_EXTERNAL_CONFIG, true, "Внешний конфигурационный регистр (РДС)", "xe[", 0, true,
	AN_EXTERNAL_RT_ADDRESS, true, "Регистр адреса ОУ", "xe[", 0, true,
	AN_EXTERNAL_CDIVIDER, true, "Делитель частоты", "xe[!", 0, true,
	AN_EXTERNAL_FLOG_ID, true, "Идентификатор логики", "", 0, false,

	AN_EXTERNAL_USB_POWER, true, "Питание USB модуля", "", 0, true,
	AN_EXTERNAL_USB_FIRMWARE_VERSION, true, "Версия прошивки USB модуля", "", 0, false,
	-1, false, "", "", 0, false,
	AN_EXTERNAL_USB_COMMAND, true, "", "", 0, true
};


class Inspector : public QDialog
{
	Q_OBJECT

	DeviceMDCh* pDevice;

	Mode_Idle* pMode;
	unsigned int maxMemory;
	const short maxRegInt;
	WORD* data;
	WORD regInt[MAX_INT_REGS];
	bool swUpdtCell;
	QTimer* pTimer;
	unsigned int currentAddress;
	bool stopTimer;
    RamTests* pRamTests;

	//RegistersIn regsIn[MAX_INT_REGS];
	//RegistersIn regsEx[MAX_EXT_REGS];

	void updateScreenRectangleRam();
	void updateScreenRectangleIntReg();
	void updateScreenRectangleExtReg();
	void updateTable(unsigned int addr, size_t size);
	unsigned int getCurrentAddress();
	void setFieldsAddrAndPtr(unsigned int addr);
	void goToAddress(unsigned int addr);
	bool checkAddress(unsigned int addr);
	//void fillTablesOfRegs(void);
	void extRegDecode(void);
	void updateScreens();
    void blockButtons(bool inRun);

public:
	Inspector(DeviceMDCh* pDev, QWidget *parent = 0);
	~Inspector();

    void getRamTestStartParam(struct STestRamStartParam&) const;

public slots:
	void selChanged(void);
	void goAddr(void);
	void onChangeCellValue(void);
	void onChangeCurrentCell(void);
	void actTimer(void);
	void findValue(void);
	void onChangeRegIntValue(int raw, int col);
	void onChangeRegExtValue(int raw, int col);
    void onClose(void);
    void enaStartTest(bool);

	virtual void reject();

    void onStartRamTest();
    void onStopRamTest();
    void onStopButton();
    void onChooseSelect(bool);
    void onChooseAll(bool);

	void onDump(void);
	void onFillRam(void);


signals:
    void fin();

private:
	Ui::Inspector ui;
};

#endif // INSPECTOR_H
