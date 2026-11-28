#include "Log.h"


Log* Log::spLog = NULL;

using namespace std;

Log::Log(void)
{
	start = false; //true;
	out.open("Logfile.txt");
}

Log::~Log(void)
{
	destroy();
}

void Log::rec(string record)
{
	if(!start)
		return;
	if(out.is_open())
		out << record << endl;
}

void Log::destroy(void)
{

}