#pragma once
#include <string>
#include "Log.h"

using namespace std;

// класс исключения
class ExCh
{
	string module;
	string function;
	string description;
	string full;
	string form;
	string anlibErr;
	int numAnLibError;

public:

	bool noError;

	enum GETEN{
		MODULE,
		FUNCTION,
		MOFU,
		DESCRIPTION,
		FULL
	};

	ExCh(string cur_module, string form_ = "Описание: ");
	ExCh();
	~ExCh(void){};

	virtual void eject(const string descr, int en = 0);
	
	virtual void set(GETEN what, string val);

	void setFunc(string val) {set(FUNCTION, val);}

	string out() {return get(FULL);}

	string format_1(); // "Ошибка в функции"

	string get(GETEN what);
};


