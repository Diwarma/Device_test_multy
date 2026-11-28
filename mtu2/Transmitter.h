#pragma once

#include "includer.h"
#include "Mode.h"
#include "BaseOfThread.h"
#include "Log.h"
#include "Assistive.h"
#include <QTime>


#define ALL_DATA_SET 7

class Transmitter : public BaseOfThread
{

	//
	Assistive as;
	CURRCHANNEL currentChannel;
	QTime timebegin;
	MessagesArray* pArr;
	tun_struct_trm tuning;
	LaunchParameters launchParams;
	WORD valData[ALL_DATA_SET];
	//
	int errors;
	int global_ers;
	int block_ers;
	struct GEN_RESULT {
		QString desc;
		bool isError;
	};
	std::vector<GEN_RESULT> generalResults;

	void StartSATesting(size_t numberRounds);	
	void StartSATest(size_t number);
	RESULT TestShell();
	void RunTest();
	void startTesting(void);
	//
	QString WriteOnScreenErrorForSA(size_t number, RESULT i);
	void FillArrayDatas(MessagesArray& arr, WORD value);
	void OnStopTestingReport();
	void ParametrsTestingOnScreen();
	void BlockResultOnScreen(WORD data);

public:
	Transmitter(QDialog* pDlg);
	~Transmitter(void);
	
	virtual void start();

};
