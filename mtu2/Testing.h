#pragma once

#include "includer.h"
#include "Mode.h"
#include "BaseOfThread.h"
#include "Log.h"
#include "Assistive.h"
#include <QTime>




class Testing : public BaseOfThread
{
	//	
	QString ErToStrConvert(RESULT i, int mode);
	//
	void WriteDump(void);

	struct FilenamesAndBuffersOfDump {
		QString dump_target_before;
		QString dump_etalon_before;
		QString dump_etalon2_before;
		QString dump_target_after;
		QString dump_etalon_after;
		QString dump_etalon2_after;
		void Reset() {
			dump_target_before = "";
			dump_etalon_before = "";
			dump_etalon2_before = "";
			dump_target_after = "";
			dump_etalon_after = "";
			dump_etalon2_after = "";
		}
	} dumpParams;

	Assistive as;
	QTime timebegin;
	LaunchParameters launchParams;

public:
	int errors;
	int global_ers;
	//

public:
	Testing(QDialog* pDlg);
	~Testing(void);
	
	void startTesting(void);

	bool stopTesting(void);

	QString GetLastStrErr(void);

	virtual void start();
	//
	void StartSATesting(size_t numberRounds);
	//
	void ReactionToStopButton();
	//
	void StartSATest();
	//
	RESULT TestShell();
	//
	void TestInFact();
	//
	void OnStopTestingReport();
	//
	std::string ToFormFileName();
	//
	void LaunchTestAndWriteResult();
	//
	bool CheckDevicesTypesOk();

};
