#pragma once

#include <QTime>
#include "BaseOfThread.h"
#include "Assistive.h"
#include "ramtestincluder.h"

class RamTestThread :
    public BaseOfThread
{
    Q_OBJECT

    QTime timebegin;
    Assistive as;
    int glErr;
    DeviceMDCh* pDev;
    QString detailErrors;

    WORD* pRamWrite;
    WORD* pRamRead;
    RamTest* curTest;
    bool ready;
    bool valid;
    bool fatal;

    void startTesting();
    void OnStopTestingReport(void);
    void FixError(size_t cell, WORD write, WORD read, bool skip);
    void writeLog(QString&) {}

public:
    explicit RamTestThread(DeviceMDCh* pDevice, QDialog* anc);
    virtual ~RamTestThread(void);

    void writeToBuf(size_t ind, WORD val) { pRamWrite[ind] = val; }
    bool testRamBlock(unsigned int begRam, unsigned int endRam, int totalErr, int &err);
    bool testRamSingleCell(unsigned int addr, WORD data, int totalErr, int &err);
    void logDetail(void);
    bool checkStopped(void);
    void checkFatal(void);

    virtual void start();
    virtual void LAS(QString str, bool error = false);
    void LAS_RAM(QString str, bool error, int mode);

    void setCurTest(RamTest* test) { curTest = test; ready = true; }

    bool invalid() { return !valid; }
    int maxErrOut;

public slots:
    void runCurTest();

signals:
    void testFinished();
    void errorFound();
    void write1(QString str, bool err, int mode);
};
