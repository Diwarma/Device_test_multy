
#include "ExCh.h"
#include <iostream>
#include <sstream>


ExCh::ExCh(string cur_module, string form_):
		module(cur_module),
		form(form_),
		numAnLibError(0),
		noError(false)
{}	
	
ExCh::ExCh():
	module("-"),
	form(" "),
	numAnLibError(0),
	noError(false)
{}

string 
ExCh::get(GETEN what) 
{		
	switch(what) {
		case MODULE: return module; 
		case FUNCTION: return function;
		case MOFU: return (module + string("::") + function);
		case DESCRIPTION: return description; 
		case FULL: return full;
	}
	return string("?");
}

void 
ExCh::eject(const string descr, int en)
{
	description = descr; 
	numAnLibError = en;
	ostringstream os;
	os << string(" (Error AnLib #") << dec << numAnLibError << ")";
	full = module + string("::") + function + string(", ") + form + description;
	anlibErr = os.str();
	if(numAnLibError != 0)
		full += anlibErr;
	Log::getLog()->rec(full);
	throw *this;
}	

void 
ExCh::set(GETEN what, string val)
{
	switch(what) {
		case MODULE: module = val; break;
		case FUNCTION: function = val; break;		
		case DESCRIPTION: description = val; break; 
	}	
}

string 
ExCh::format_1()
{
	string retVal = "Ошибка в функции " + module + string("::") + function + string("\nОписание : ") \
		+ description + string("(") + anlibErr + string(")");
	return retVal;
}