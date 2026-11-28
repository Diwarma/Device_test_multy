#pragma once

#include <QPixmap>
#include <QTextBrowser>
#include <QTableWidget>
#include "inspector.h"

// типы тестов ОЗУ
#define TEST_RAM_ADDR_ADDR  0
#define TEST_RAM_INV_ADDR   1
#define TEST_RAM_CONST      2
#define TEST_RAM_RUN_1      3
#define TEST_RAM_RUN_0      4
#define TEST_RAM_CHESS      5
#define TEST_RAM_UNKNOWN    6


class RamTest :
    public QObject
{
    Q_OBJECT

public:
    explicit RamTest(RamTestThread** th, WORD beg, WORD end, bool mod);
    virtual ~RamTest() {}
    //void setResult(bool b) { res = b; }
    int runRamTest();
    QString fullDescription() const;
    virtual const QString testTypeStr() const = 0;
    void resetErr() { numErr = numErrAll = 0; }
    void setErr(int err) { numErr = err; numErrAll += err; }
    //int tmpAllErr() const { return numErrAll; }
    QString blockModeStr() const { return blk ? "блочный" : "поячеечный"; }

    //void change(unsigned int newBeg, unsigned int newEnd, bool mode) { blk = mode; begRam = newBeg; endRam = newEnd; }
    void getInfo(ramTestParam& param) const { param.blockMode = blk; param.begRam = begRam; param.endRam = endRam; param.testType = testTypeNum(); }

protected:
    RamTestThread** thrd;

private:
    const bool blk;
    const unsigned int begRam;
    const unsigned int endRam;
    int numErr, numErrAll;
    virtual void runTest() = 0;
    virtual WORD genData(size_t addr) const = 0;
    virtual QString description() const = 0;
    virtual const int testTypeNum() const = 0;

protected:
    void singleRun();
};

class RamTests :
    public QDialog
{
    Q_OBJECT

public:
    explicit RamTests(DeviceMDCh* pDevice, QTableWidget* tab, QTextBrowser* out, QVBoxLayout* layout, Inspector* anc);
    virtual ~RamTests(void);

    bool isValid() const { return valid; }
    void blockButtons(bool inRun);
    bool isRunning();

private:
    vector<RamTest*> tests;
    struct STestRamStartParam param;

    bool valid;
    bool inRunRamTests;

    QTextBrowser* textOut;
    //    QTreeWidget*  testView;
    QTableWidget*  testView;
    QVBoxLayout* layoutForMessage;
    DeviceMDCh* pDev;
    unsigned int maxMemSize;
    Inspector* inspector;

    int curCount;
    uint curTest;
    uint numTest;

    QThread* thread;
    RamTestThread* pWorkThr;

    RamTest* getFirstTest();
    RamTest* getNextTest();
    void editTest();
    void resetCounterItem(QTableWidgetItem* item, bool init);

    QPixmap picAddOne, picAddAll;
    QPushButton* butAddOne;
    QPushButton* butAddAll;

    QAction *actTestDel, *actTestEdit;

    enum RTColName
    {
#if 0
        colNumTestType = 0,
        colNumTestRange = 1,
        colNumTestMode = 2,
        colNumTestReserve = 3,
        colNumTestCycle = 4,
        colNumTestErrLast = 5,
        colNumTestErrAll = 6,
        colNumAllCount = 7
#else        
        colNumTestDescr = 0,
        colNumTestCycle = 1,
        colNumTestErrLast = 2,
        colNumTestErrAll = 3,
        colNumAllCount = 4
#endif
};
    void initTestTable();
    RamTest* createTest(int testType, unsigned int beg, unsigned int end, bool mode);
    void addTest(RamTest* test);

	//virtual void ReactionToStopButton();

private slots:
    void onAddOne();
    void onAddAll();
    void onStart();
    void onStop();
    void onStopThread();
    void onCustomMenu(const QPoint &);
    void processCurAndGetNext();
    void onWrite(QString, bool);
    void onWriteInfo(QString, bool, int);
    void actEditTest();
    void onEditTest(QTableWidgetItem*);
    void selectTest(QTableWidgetItem*);
    void actDelTest();
    void onTestError();
    
signals:
    void threadFinished();
    void numTestChanged(bool);
    void skipped();
    //void doRun(RamTest* pTest);
};

///////////////////////////////////////////////////////
///  Наследники абстрактного класса RamTest
///////////////////////////////////////////////////////

class RamTestAddrAddr : public RamTest
{
    virtual QString description() const { return testTypeStr(); }
    virtual WORD genData(size_t addr) const { return addr; }
    virtual const int testTypeNum() const { return TEST_RAM_ADDR_ADDR;}
    virtual const QString testTypeStr() const { return QString("Адрес по адресу"); }
    virtual void runTest();
public:
    explicit RamTestAddrAddr(RamTestThread** th, WORD beg, WORD end, bool mod) : RamTest(th, beg, end, mod) {}
    ~RamTestAddrAddr() {}
};

class RamTestAddrInvAddr : public RamTest
{
    virtual QString description() const { return testTypeStr(); }
    virtual WORD genData(size_t addr) const { return ~addr; }
    virtual const int testTypeNum() const { return TEST_RAM_INV_ADDR; }
    virtual void runTest();
public:
    explicit RamTestAddrInvAddr(RamTestThread** th, WORD beg, WORD end, bool mod) : RamTest(th, beg, end, mod) {}
    ~RamTestAddrInvAddr() {}
    virtual const QString testTypeStr() const { return QString("Адрес по обратному адресу"); }
};

class RamTestRunning01 : public RamTest
{
    const bool zero;
    WORD value;
    int position;
    virtual QString description() const { return testTypeStr() + QString(" (разряд %1)").arg(position); }
    virtual WORD genData(size_t addr) const { return value; }
    virtual const int testTypeNum() const { return  zero ? TEST_RAM_RUN_0 : TEST_RAM_RUN_1; }
    virtual void runTest();
public:
    explicit RamTestRunning01(RamTestThread** th, WORD beg, WORD end, bool mod, bool is0) : RamTest(th, beg, end, mod), zero(is0) {}
    ~RamTestRunning01() {}
    virtual const QString testTypeStr() const { return zero ? QString("Бегущий ноль") : QString("Бегущая единица"); }
};

class RamTestConst : public RamTest
{
    WORD value;
    virtual QString description() const { return QString("Запись константы 0х%1").arg(value, 4, 16, QLatin1Char('0')); }
    virtual WORD genData(size_t addr) const { return value; }
    virtual const int testTypeNum() const { return TEST_RAM_CONST; }
    virtual void runTest();
public:
    explicit RamTestConst(RamTestThread** th, WORD beg, WORD end, bool mod) : RamTest(th, beg, end, mod) {}
    ~RamTestConst() {}
    virtual const QString testTypeStr() const { return QString("Запись констант"); }
};

class RamTestChess : public RamTest
{
    //WORD value;
    bool direct;
    virtual QString description() const { return testTypeStr() + QString(" тест (с %1)").arg(direct ? 0 : 1); }
    virtual WORD genData(size_t addr) const { return direct? addr%2 : 1-addr%2; }
    virtual const int testTypeNum() const { return TEST_RAM_CHESS; }
    virtual void runTest();
public:
    explicit RamTestChess(RamTestThread** th, WORD beg, WORD end, bool mod) : RamTest(th, beg, end, mod) {}
    ~RamTestChess() {}
    virtual const QString testTypeStr() const { return QString("Шахматный"); }
};
