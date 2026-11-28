// Tests.cpp: определ€ет точку входа дл€ консольного приложени€.
//

#include "../../TaskSerialize.h"
#include "Testing.h"

using namespace GloTest;


void checkStructSerialization(FCS& f1, FCS& f2);

int main(int argc, char* argv[])
{
	TEST_INIT("Test of serialization");

	FCS fcs, fcso;
	QString fake;
	TaskSerialize serial;
	TEST_CHK(serial.SaveTask("temp_file.xml", fcs, fake));
	TEST_CHK(serial.LoadTask("temp_file.xml", fcso, fake));
	TEST_CHK(fcs == fcso);
	if(fcs != fcso) {
		mark("1-st change:");
		checkStructSerialization(fcs, fcso);
	}
	
	fcs.tests.files.bc = !fcs.tests.files.bc;
	fcs.tests.files.dump = !fcs.tests.files.dump;
	fcs.tests.files.dumpOnlyError = !fcs.tests.files.dumpOnlyError;
	fcs.tests.files.logFile = !fcs.tests.files.logFile;
	fcs.tests.files.mm = !fcs.tests.files.mm;
	fcs.tests.files.ofdat = !fcs.tests.files.ofdat;
	fcs.tests.files.rt = !fcs.tests.files.rt;
	fcs.tests.files.wm = !fcs.tests.files.wm;

	fcs.tests.base.tune.bc.on = !fcs.tests.base.tune.bc.on;
	fcs.tests.base.tune.bc.off = !fcs.tests.base.tune.bc.off;
	fcs.tests.base.tune.channel = ECHANNEL_B;
	fcs.tests.base.tune.mode = 0;
	fcs.tests.base.tune.mode_alter_status = !fcs.tests.base.tune.mode_alter_status;
	fcs.tests.base.tune.exParams.mode_extended = !fcs.tests.base.tune.exParams.mode_extended;
	fcs.tests.base.tune.off_filter = !fcs.tests.base.tune.off_filter;
	fcs.tests.base.tune.rt.diapason = !fcs.tests.base.tune.rt.diapason;
	fcs.tests.base.tune.stopTestsOnError = !fcs.tests.base.tune.stopTestsOnError;
	fcs.tests.base.tune.time_gap = 0x333;

	fcs.tests.round.tune.channel = ECHANNEL_B;
	fcs.tests.round.tune.stopOn.frameStopOnErr = !fcs.tests.round.tune.stopOn.frameStopOnErr; 
	fcs.tests.round.tune.stopOn.frameStopOnSs = !fcs.tests.round.tune.stopOn.frameStopOnSs; 
	fcs.tests.round.tune.stopOn.messStopOnErr = !fcs.tests.round.tune.stopOn.messStopOnErr; 
	fcs.tests.round.tune.stopOn.messStopOnSs = !fcs.tests.round.tune.stopOn.messStopOnSs; 
	//fcs.tests.round.mess.type = RT_RT;
	//fcs.tests.round.mess.com1.partsCW.wc = 15;
	//fcs.tests.round.mess.com2.partsCW.wc = 15;
	//
	//fcs.tests.transm.tune.bc.on = !fcs.tests.base.tune.bc.on;
	//fcs.tests.transm.tune.bc.off = !fcs.tests.base.tune.bc.off;
	//fcs.tests.transm.tune.channel = ECHANNEL_B;
	//fcs.tests.transm.tune.mode = 0;
	//fcs.tests.transm.tune.mode_alter_status = !fcs.tests.base.tune.mode_alter_status;
	//fcs.tests.transm.tune.exParams.mode_extended = !fcs.tests.base.tune.exParams.mode_extended;
	//fcs.tests.transm.tune.off_filter = !fcs.tests.base.tune.off_filter;
	//fcs.tests.transm.tune.rt.diapason = !fcs.tests.base.tune.rt.diapason;
	//fcs.tests.transm.tune.stopTestsOnError = !fcs.tests.base.tune.stopTestsOnError;
	//fcs.tests.transm.tune.time_gap = 0x333;

	//fcs.tests.ram.tune.addressAtAddress = !fcs.tests.ram.tune.addressAtAddress;
	//fcs.tests.ram.tune.addressAtReversAddress = !fcs.tests.ram.tune.addressAtReversAddress;
	//fcs.tests.ram.tune.allRam = !fcs.tests.ram.tune.allRam;
	//fcs.tests.ram.tune.cell = !fcs.tests.ram.tune.cell;
	//fcs.tests.ram.tune.constant = !fcs.tests.ram.tune.constant;
	//fcs.tests.ram.tune.modular = !fcs.tests.ram.tune.modular;
	//fcs.tests.ram.tune.roundParam = INFINITE;
	//fcs.tests.ram.tune.rounds = 10;
	//fcs.tests.ram.tune.running0 = !fcs.tests.ram.tune.running0;
	//fcs.tests.ram.tune.running1 = !fcs.tests.ram.tune.running1;	

	fcs.target.present = !fcs.target.present;
	fcs.target.devParams.cashOn = !fcs.target.devParams.cashOn;
	fcs.target.devParams.freq = CLOCK_48MHz;
	fcs.target.devParams.mem = MEM_EXTERNAL;
	fcs.target.devParams.modes = 0;
	fcs.target.devParams.role = ROLE_ETALON_2;
	fcs.target.devParams.slot = 10;
	//fcs.target.devParams.typeDevice = TYPE_DEVICE(TYPE_DEV_VIRTUAL_RT, TDB_VXI);
	fcs.target.devParams.usbPwrExtern = !fcs.target.devParams.usbPwrExtern;

	fcs.etalon.present = !fcs.etalon.present;
	fcs.etalon.devParams.cashOn = !fcs.etalon.devParams.cashOn;
	fcs.etalon.devParams.freq = CLOCK_48MHz;
	fcs.etalon.devParams.mem = MEM_EXTERNAL;
	fcs.etalon.devParams.modes = 0;
	fcs.etalon.devParams.role = ROLE_ETALON_2;
	fcs.etalon.devParams.slot = 10;
	//fcs.etalon.devParams.typeDevice = TYPE_DEVICE(TYPE_DEV_VIRTUAL_RT, TDB_VXI);
	fcs.etalon.devParams.usbPwrExtern = !fcs.etalon.devParams.usbPwrExtern;

	fcs.etalon2.present = !fcs.etalon2.present;
	fcs.etalon2.devParams.cashOn = !fcs.etalon2.devParams.cashOn;
	fcs.etalon2.devParams.freq = CLOCK_48MHz;
	fcs.etalon2.devParams.mem = MEM_EXTERNAL;
	fcs.etalon2.devParams.modes = 0;
	fcs.etalon2.devParams.role = ROLE_ETALON_2;
	fcs.etalon2.devParams.slot = 10;
	//fcs.etalon2.devParams.typeDevice = TYPE_DEVICE(TYPE_DEV_VIRTUAL_RT, TDB_VXI);
	fcs.etalon2.devParams.usbPwrExtern = !fcs.etalon2.devParams.usbPwrExtern;

	TEST_CHK(serial.SaveTask("temp_file2.xml", fcs, fake));
	TEST_CHK(serial.LoadTask("temp_file2.xml", fcso, fake));
	TEST_CHK(fcs == fcso);
	
	if(fcs != fcso) {
		mark("2-nd change:");
		checkStructSerialization(fcs, fcso);
	}

	GloTest::printResult();
	return GloTest::errors();
}


void checkStructSerialization(FCS& f1, FCS& f2)
{
	TEST_CHK(f1.tests.files.bc == f2.tests.files.bc);
	TEST_CHK(f1.tests.files.bcTrace == f2.tests.files.bcTrace);
	TEST_CHK(f1.tests.files.dump == f2.tests.files.dump);
	TEST_CHK(f1.tests.files.helpFile == f2.tests.files.helpFile);
	TEST_CHK(f1.tests.files.dumpOnlyError == f2.tests.files.dumpOnlyError);
	TEST_CHK(f1.tests.files.logFile == f2.tests.files.logFile);
	TEST_CHK(f1.tests.files.logFileName == f2.tests.files.logFileName);
	TEST_CHK(f1.tests.files.mm == f2.tests.files.mm);
	TEST_CHK(f1.tests.files.ofdat == f2.tests.files.ofdat);
	TEST_CHK(f1.tests.files.rt == f2.tests.files.rt);
	TEST_CHK(f1.tests.files.wm == f2.tests.files.wm);
	TEST_CHK(f1.tests.files.mmTrace == f2.tests.files.mmTrace);
	TEST_CHK(f1.tests.files.ofdatFile == f2.tests.files.ofdatFile);
	TEST_CHK(f1.tests.files.rtTrace == f2.tests.files.rtTrace);
	TEST_CHK(f1.tests.files.wmTrace == f2.tests.files.wmTrace);

	TEST_CHK(f1.tests.base.tune.bc.on == f2.tests.base.tune.bc.on);
	TEST_CHK(f1.tests.base.tune.bc.off == f2.tests.base.tune.bc.off);
	TEST_CHK(f1.tests.base.tune.channel == f2.tests.base.tune.channel);
	TEST_CHK(f1.tests.base.tune.mode == f2.tests.base.tune.mode);
	TEST_CHK(f1.tests.base.tune.mode_alter_status == f2.tests.base.tune.mode_alter_status);
	TEST_CHK(f1.tests.base.tune.exParams.mode_extended == f2.tests.base.tune.exParams.mode_extended);
	TEST_CHK(f1.tests.base.tune.off_filter == f2.tests.base.tune.off_filter);
	TEST_CHK(f1.tests.base.tune.rt.diapason == f2.tests.base.tune.rt.diapason);
	TEST_CHK(f1.tests.base.tune.stopTestsOnError == f2.tests.base.tune.stopTestsOnError);
	TEST_CHK(f1.tests.base.tune.time_gap == f2.tests.base.tune.time_gap);

	TEST_CHK(f1.tests.round.tune.channel == f2.tests.round.tune.channel);
	TEST_CHK(f1.tests.round.tune.stopOn.frameStopOnErr == f2.tests.round.tune.stopOn.frameStopOnErr); 
	TEST_CHK(f1.tests.round.tune.stopOn.frameStopOnSs == f2.tests.round.tune.stopOn.frameStopOnSs); 
	TEST_CHK(f1.tests.round.tune.stopOn.messStopOnErr == f2.tests.round.tune.stopOn.messStopOnErr); 
	TEST_CHK(f1.tests.round.tune.stopOn.messStopOnSs == f2.tests.round.tune.stopOn.messStopOnSs); 
    /*   LLL «десь закомментированы ошибки компил€ции
	TEST_CHK(f1.tests.round.mess.type == f2.tests.round.mess.type);
	TEST_CHK(f1.tests.round.mess.com1.partsCW.wc == f2.tests.round.mess.com1.partsCW.wc);
	TEST_CHK(f1.tests.round.mess.com2.partsCW.wc == f2.tests.round.mess.com2.partsCW.wc);
	
	TEST_CHK(f1.tests.transm.tune.bc.on == f2.tests.transm.tune.bc.on);
	TEST_CHK(f1.tests.transm.tune.bc.off == f2.tests.transm.tune.bc.off);
	TEST_CHK(f1.tests.transm.tune.channel == f2.tests.transm.tune.channel);
	TEST_CHK(f1.tests.transm.tune.mode == f2.tests.transm.tune.mode);
	TEST_CHK(f1.tests.transm.tune.mode_alter_status == f2.tests.transm.tune.mode_alter_status);
	TEST_CHK(f1.tests.transm.tune.exParams.mode_extended == f2.tests.transm.tune.exParams.mode_extended);
	TEST_CHK(f1.tests.transm.tune.off_filter == f2.tests.transm.tune.off_filter);
	TEST_CHK(f1.tests.transm.tune.rt.diapason == f2.tests.transm.tune.rt.diapason);
	TEST_CHK(f1.tests.transm.tune.stopTestsOnError == f2.tests.transm.tune.stopTestsOnError);
	TEST_CHK(f1.tests.transm.tune.time_gap == f2.tests.transm.tune.time_gap);
    */
	//TEST_CHK(f1.tests.ram.tune.addressAtAddress == f2.tests.ram.tune.addressAtAddress);
	//TEST_CHK(f1.tests.ram.tune.addressAtReversAddress == f2.tests.ram.tune.addressAtReversAddress);
	//TEST_CHK(f1.tests.ram.tune.allRam == f2.tests.ram.tune.allRam);
	//TEST_CHK(f1.tests.ram.tune.cell == f2.tests.ram.tune.cell);
	//TEST_CHK(f1.tests.ram.tune.constant == f2.tests.ram.tune.constant);
	//TEST_CHK(f1.tests.ram.tune.modular == f2.tests.ram.tune.modular);
	//TEST_CHK(f1.tests.ram.tune.roundParam == f2.tests.ram.tune.roundParam);
	//TEST_CHK(f1.tests.ram.tune.rounds == f2.tests.ram.tune.rounds);
	//TEST_CHK(f1.tests.ram.tune.running0 == f2.tests.ram.tune.running0);
	//TEST_CHK(f1.tests.ram.tune.running1 == f2.tests.ram.tune.running1);	

	TEST_CHK(f1.target.present == f2.target.present);
	TEST_CHK(f1.target.devParams.cashOn == f2.target.devParams.cashOn);
	TEST_CHK(f1.target.devParams.freq == f2.target.devParams.freq);
	TEST_CHK(f1.target.devParams.mem == f2.target.devParams.mem);
	TEST_CHK(f1.target.devParams.modes == f2.target.devParams.modes);
	TEST_CHK(f1.target.devParams.role == f2.target.devParams.role);
	TEST_CHK(f1.target.devParams.slot == f2.target.devParams.slot);
	//TEST_CHK(f1.target.devParams.typeDevice == f2.target.devParams.typeDevice);
	TEST_CHK(f1.target.devParams.usbPwrExtern == f2.target.devParams.usbPwrExtern);

	TEST_CHK(f1.etalon.present == f2.etalon.present);
	TEST_CHK(f1.etalon.devParams.cashOn == f2.etalon.devParams.cashOn);
	TEST_CHK(f1.etalon.devParams.freq == f2.etalon.devParams.freq);
	TEST_CHK(f1.etalon.devParams.mem == f2.etalon.devParams.mem);
	TEST_CHK(f1.etalon.devParams.modes == f2.etalon.devParams.modes);
	TEST_CHK(f1.etalon.devParams.role == f2.etalon.devParams.role);
	TEST_CHK(f1.etalon.devParams.slot == f2.etalon.devParams.slot);
	//TEST_CHK(f1.etalon.devParams.typeDevice == f2.etalon.devParams.typeDevice);
	TEST_CHK(f1.etalon.devParams.usbPwrExtern == f2.etalon.devParams.usbPwrExtern);

	TEST_CHK(f1.etalon2.present == f2.etalon2.present);
	TEST_CHK(f1.etalon2.devParams.cashOn == f2.etalon2.devParams.cashOn);
	TEST_CHK(f1.etalon2.devParams.freq == f2.etalon2.devParams.freq);
	TEST_CHK(f1.etalon2.devParams.mem == f2.etalon2.devParams.mem);
	TEST_CHK(f1.etalon2.devParams.modes == f2.etalon2.devParams.modes);
	TEST_CHK(f1.etalon2.devParams.role == f2.etalon2.devParams.role);
	TEST_CHK(f1.etalon2.devParams.slot == f2.etalon2.devParams.slot);
	//TEST_CHK(f1.etalon2.devParams.typeDevice == f2.etalon2.devParams.typeDevice);
	TEST_CHK(f1.etalon2.devParams.usbPwrExtern == f2.etalon2.devParams.usbPwrExtern);
}