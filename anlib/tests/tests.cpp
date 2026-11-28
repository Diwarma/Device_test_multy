#include <iostream>
#include <iomanip>
#include "api_tests.h"
#include "test1.h"

int main(){

	ERR_CODE Err;
	
	Err = init_close_Lib_Test();
	if (Err)
		std::cout << "ERROR - ";
	else
		std::cout << "SUCCESS - ";
	std::cout << "init_close_Lib_Test" << std::endl << std::endl;
	Err = DeviceManager::self()->closeLib();
	if (Err)
		std::cout << "ERROR END TEST";

	Err = getDevice_Test();
	if (Err)
		std::cout << "ERROR - ";
	else
		std::cout << "SUCCESS - ";
	std::cout << "getDevice_Test" << std::endl << std::endl;
	Err = DeviceManager::self()->closeLib();
	if (Err)
		std::cout << "ERROR END TEST";

	Err = open_close_Dev_Test();
	if (Err)
		std::cout << "ERROR - ";
	else
		std::cout << "SUCCESS - ";
	std::cout << "open_close_Dev_Test" << std::endl << std::endl;
	Err = DeviceManager::self()->closeLib();
	if (Err)
		std::cout << "ERROR END TEST";
	
	test1();

	Err = Call_Test();
	if (Err)
		std::cout << "ERROR - ";
	else
		std::cout << "SUCCESS - ";
	std::cout << "Call_Test" << std::endl << std::endl;
	Err = DeviceManager::self()->closeLib();
	if (Err)
		std::cout << "ERROR END TEST";
	

	Err = RT_Config();
	if (Err)
		std::cout << "ERROR - ";
	else
		std::cout << "SUCCESS - ";
	std::cout << "RT_Config" << std::endl << std::endl;
	Err = DeviceManager::self()->closeLib();
	if (Err)
		std::cout << "ERROR END TEST";

	system("pause");
}