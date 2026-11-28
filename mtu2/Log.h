#pragma once
#include <string>
#include <fstream>
#include <iostream>

using namespace std;

class Log
{

	static Log* spLog;
	bool start;
	//QString path;
	ofstream out;

	Log(void);
	~Log(void);
public:
	
	static Log* getLog()
		{
			if(spLog == NULL)
				spLog = new Log;
			return spLog;
		}
	void rec(string record);
	void destroy(void);
	void stop_log(void)
		{start = false;}
	void start_log(void)
		{start = true;}
	bool is_start(void)
		{return start;}
};
