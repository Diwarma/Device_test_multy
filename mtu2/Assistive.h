#pragma once

#include "includer.h"
#include "ExCh.h"


class Assistive
{

	ValidateMess targetMessage;
	ValidateMess etalonMessage; 
	ExCh exception;
	MessagesArray* pCurrentArray;
	MessagesArray monitorAnalysis;
	

public:
	Assistive(void);
	~Assistive(void);

	const QString  STR_BSW;
	const QString  STR_BSW2;
	const QString  STR_BSW_ETALON_DEVICE;
	const QString  STR_CMD;
	const QString  STR_STATUS;
	const QString  STR_STATUS2;
	const QString  STR_DATA;
	const QString  STR_CMD2;
	const QString  STR_SELFCONTROL;
	//
	const QString  STR_BAD_WORD;
	const QString  STR_BAD_ID;
	//
	const QString  STR_UNDEF_TYPE_MESS;
	//
	const QString  STR_SPACE;
	//
	QString  saveString;
	//
	QString GetTime();
	QString DecodeTime(const QTime& time);
	QTime	DiffTimes(const QTime & beg, const QTime & end);
	//
	short GetNumberRoundsForSA(tun_struct* tune = NULL );
	short GetNumberRoundsForSA(tun_struct_trm* tune);
	//
	short GetInitialValueOfSA(tun_struct* tune = NULL );
	short GetInitialValueOfSA(tun_struct_trm* tune);
	void SimpleWait();
	//
	int CheckForErrors(LaunchParameters* params, MessagesArray* arr);
	//
	bool WriteSaveString(QString  filename);
	///
	QString  modeToString(int mode, bool large = false);
	//
	void checkSAs(WORD& sa1, WORD& sa2);
	//
	void titleToDump(DeviceMDCh* pTarget, LaunchParameters* pParm);

protected:
	// Валидация принятых данных (сравнение с эталоном)
	bool MessageDataValidation(LaunchParameters* params, ValidateMess *pvm, QString & errDetail);
	//
	// Запись результатов сравнения в строку save_string
	void WriteComparisonResultToDetailStr(MODES_DEVICE mode, QString  detail);

	void WriteComparisonResultToDetailStrToWM(QString  errDetail);

	// Проверка равенства и запись детализации ошибки при несовпадении
	bool check(bool equal, QString & err, const QString  desc);
	//
	// Добавить к строке новую, через разделитель
	void addToLine(QString & oldStr, QString  newStr, const QString & delim = ", ");
	// Выработка эталонного значения 
	void CreateEtalonMessage(ValidateMess& pVM, CURRCHANNEL ch, MODES_DEVICE mode);
	// Восстанавливаем сообщения для target - КШ, etalon - ОУ.
	TypeOfMess ReconstructMessageBC(DeviceMDCh* pDevBC, ValidateMess& mess);
	//
	void CorrectBCMessageForEtalon(ValidateMess& mess);
	//
	void ReconstructMessageRT(DeviceMDCh* hdevRT, ValidateMess& mess, bool extendedMode = true);
	//
	void ReconstructMessageWM(DeviceMDCh* hdevWM, ValidateMess& mess);
	//
	void ReconstructMessageMM(DeviceMDCh* hdevWM, ValidateMess& mess);
	//
	ValidateMess MonitorAnalize(DeviceMDCh* hdevWM, size_t number);
	//
	void PreapareAllCashes();

	// return - true - нет ошибок, false - иначе
	bool GetErrorCompareMessageWm(QString & errDetail);
	// return - true - нет ошибок, false - иначе
	bool GetErrorCompareMessageMm(QString & errDetail);
	//
	bool GetErrorCompareMessageBcRt(LaunchParameters* params, QString & errDetail);
	//
	void ReconstructMessage(LaunchParameters* params);
	//
	TypeOfMess DetermineBcTypeMessage(ValidateMess& mess, WORD bcMessageControlWord);

	void ReadMessagePartsBC(ValidateMess& mess, DeviceMDCh* hdevBC, WORD ramAddress);

	void ParsingEntireWmStack(DeviceMDCh* hdevWM);

	QString ExplanationOfDifferences(WORD bswRec, WORD bswEtl, MODES_DEVICE mode);

};

