#pragma once

#include "includer.h"
//#include <QLineEdit>

class RamTest;
class RamTestThread;
class RamTests;

struct ramTestParam
{
    unsigned int begRam;
    unsigned int endRam;
    bool blockMode;
    int  testType;
};

//bool checkRange(QLineEdit* lineBeg, QLineEdit* lineEnd, unsigned int memSize, unsigned int* beg, unsigned int* end, QString& errDescr);

struct STestRamStartParam
{
    bool infinite;
    int  rounds;
    bool allRun;
    bool allPrint;
    int  maxErrOut;
};
