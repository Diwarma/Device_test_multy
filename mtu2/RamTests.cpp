#include <QThread>
//#include <QTableWidget>
#include <QMenu>
#include <QDebug>
#include "RamTests.h"
#include "ramtestthread.h"
#include "dialtestram.h"

RamTests::RamTests(DeviceMDCh* pDevice, QTableWidget* tab, QTextBrowser* out, QVBoxLayout* layout, Inspector* pDlg) :
    QDialog(pDlg),
    textOut(out),
    testView(tab),
    layoutForMessage(layout),
    curTest(-1),
    curCount(-1),
    numTest(0),
    valid(false),
    inRunRamTests(false),
    pWorkThr(NULL),
    thread(NULL),
    pDev(pDevice),
    picAddAll(":/res/dop/viewdetailed_128_add.png"),
    picAddOne(":/res/dop/add_5668.png"),
    butAddOne(NULL),
    butAddAll(NULL),
    actTestDel(NULL),
    actTestEdit(NULL)
{
    inspector = dynamic_cast<Inspector*>(parent());
    if (inspector == NULL)
        throw ExCh("RamTests", "Ошибка доступа к окну инспектора");

    valid = pDev != NULL && pDlg != NULL;
    maxMemSize = pDev->memorySize() - 1;
    initTestTable();
}

RamTests::~RamTests(void)
{
    if (thread)
        delete thread;    /// LLL сначала надо остановить!

    testView->clear();
    textOut->clear();
    for (size_t i = 0; i < numTest; i++)
        delete tests[i];
    tests.clear();
}

void RamTests::addTest(RamTest* test)
{
    tests.push_back(test);
//    testView->setRowCount(numstr + 1);
    testView->insertRow(numTest);
    for (int i = 0; i<colNumAllCount; i++)
        testView->setItem(numTest, i, new QTableWidgetItem());

    testView->item(numTest, colNumTestDescr)->setText(test->fullDescription());
    testView->item(numTest, colNumTestDescr)->setTextAlignment(Qt::AlignLeft);
    testView->item(numTest, colNumTestCycle)->setText("-");
    testView->item(numTest, colNumTestCycle)->setTextAlignment(Qt::AlignCenter);
    testView->item(numTest, colNumTestErrLast)->setText("-");
    testView->item(numTest, colNumTestErrLast)->setTextAlignment(Qt::AlignCenter);
    testView->item(numTest, colNumTestErrAll)->setText("-");
    testView->item(numTest, colNumTestErrAll)->setTextAlignment(Qt::AlignCenter);
    curTest = numTest;
    testView->selectRow(numTest);
    numTest++;

    emit numTestChanged(true);
}

void RamTests::onWrite(QString str, bool skip)
{
    if (!skip || param.allPrint)
        this->textOut->append(str);
}

void RamTests::onWriteInfo(QString str, bool err, int mode)
{
    bool b = false;
    switch (mode) {
    case 1:
        b = err && (!param.allPrint || param.maxErrOut != 0);
        break;
    default:;
    }
    if (b)
        this->textOut->append(str);
}

void RamTests::processCurAndGetNext()
{
    //testView->item(curTest, colNumTestErr)->setText(res ? "Норма" : "Ошибка");
    //tests[curTest]->setErr(res);

    //testView->item(curTest, colNumTestErrLast)->setText(QString().setNum(res));
    //testView->item(curTest, colNumTestErrAll)->setText(QString().setNum(tests[curTest]->tmpAllErr()));
    testView->item(curTest, colNumTestCycle)->setText(QString("%1").arg(testView->item(curTest, colNumTestCycle)->text().toInt()+1));

    RamTest* test = getNextTest();
    if (test)
    {
        test->setErr(0);
        testView->item(curTest, colNumTestErrLast)->setText("0");
        //testView->item(curTest, colNumTestErrAll)->setText(QString().setNum(tests[curTest]->tmpAllErr()));
        if (testView->item(curTest, colNumTestCycle)->text() == "-") {
            testView->item(curTest, colNumTestCycle)->setText("0");
            testView->item(curTest, colNumTestErrAll)->setText("0");
        }
    }

    pWorkThr->setCurTest(test);
}

void RamTests::onStart()
{
    if (numTest == 0) {
        emit skipped();
        return;
    }

    thread = new QThread();
    pWorkThr = new RamTestThread(pDev, this);

    if (thread == NULL || pWorkThr == NULL || pWorkThr->invalid())
        throw ExCh("RamTests", "Ошибка создания потока");

    pWorkThr->moveToThread(thread);

    connect(thread, SIGNAL(started()), pWorkThr, SLOT(process()));
    connect(pWorkThr, SIGNAL(finished()), thread, SLOT(quit()));
    connect(pWorkThr, SIGNAL(finished()), pWorkThr, SLOT(deleteLater()));
    connect(pWorkThr, SIGNAL(finished()), this, SLOT(onStopThread()));
    connect(pWorkThr, SIGNAL(testFinished()), this, SLOT(processCurAndGetNext()));
    connect(pWorkThr, SIGNAL(write(QString, bool)), this, SLOT(onWrite(QString, bool)));
    connect(pWorkThr, SIGNAL(write1(QString, bool, int)), this, SLOT(onWriteInfo(QString, bool, int)));
    connect(pWorkThr, SIGNAL(errorFound()), this, SLOT(onTestError()));
    //qDebug() << connect(this, SIGNAL(doRun(RamTest* )), pWorkThr, SLOT(runTheTest(RamTest* )));
    //qDebug() << connect(pWorkThr, SIGNAL(error(QString)), this, SLOT(errorString(QString)));

    inspector->getRamTestStartParam(param);
    pWorkThr->maxErrOut = param.maxErrOut;
    pWorkThr->setCurTest(getFirstTest());   // если allRun, то здесь curTest становится 0

    if (param.allRun)
    {
        for (size_t i = 0; i < numTest; i++)
        {
            tests[i]->resetErr();
            testView->item(i, colNumTestCycle)->setText("-");
            resetCounterItem(testView->item(i, colNumTestErrLast), true);
            resetCounterItem(testView->item(i, colNumTestErrAll), true);
        }
    }
    else
    {
        tests[curTest]->resetErr();
        resetCounterItem(testView->item(curTest, colNumTestErrLast), true);
        resetCounterItem(testView->item(curTest, colNumTestErrAll), true);
    }
    testView->item(curTest, colNumTestCycle)->setText("0");
    testView->item(curTest, colNumTestErrLast)->setText("0");
    testView->item(curTest, colNumTestErrAll)->setText("0");

    thread->start();
}

void RamTests::onStop()
{
    if (pWorkThr)
        pWorkThr->stopped = true;
}

void RamTests::onStopThread()
{
    curCount = -1;
    while (!thread->isFinished()){
        ///LLL cout << "before quite\n";
        thread->quit();
        QThread::msleep(1000);
        ///LLL cout << "after sleep\n";
        if (!thread->isFinished()) {
            ///LLL cout << "before textOut\n";
            textOut->append("Ошибка : рабочий поток не отвечает ...");
            break;
        }
    }
    ///LLL cout << "before delete thread\n";
    delete thread;
    thread = NULL;

    emit threadFinished();
}

RamTest* RamTests::getFirstTest()
{
    curCount = -1;
    if (numTest == 0)
        return NULL;

    if (param.allRun) {
        curTest = 0;
        testView->selectRow(0);
    }

    curCount = 0;
    return tests[curTest];
}

RamTest* RamTests::getNextTest()
{
    if (curCount == -1)
        return NULL;

    if (param.allRun) {
        curTest++;
        if (curTest >= numTest)
        {
            curTest = 0;
            curCount++;
            if (curCount >= param.rounds && !param.infinite)
            {
                testView->selectRow(curTest);
                curCount = -1;
                return NULL;
            }
        }
        testView->selectRow(curTest);
        return tests[curTest];
    }
    else {
        curCount++;
        if (curCount >= param.rounds && !param.infinite)
        {
            curCount = -1;
            return NULL;
        }
        return tests[curTest];
    }
}

void RamTests::onTestError()
{
    resetCounterItem(testView->item(curTest, colNumTestErrLast), false);
    resetCounterItem(testView->item(curTest, colNumTestErrAll), false);
}

bool RamTests::isRunning()
{
    return inRunRamTests;
}

void RamTests::initTestTable()
{
    testView->setColumnCount(colNumAllCount);
    testView->setColumnWidth(colNumTestDescr, 350);
    testView->setColumnWidth(colNumTestCycle, 65);
    testView->setColumnWidth(colNumTestErrLast, 130);
    testView->setColumnWidth(colNumTestErrAll, 120);

    QSizePolicy sizePolicy(QSizePolicy::Fixed, QSizePolicy::Expanding);
    testView->horizontalHeader()->setSizePolicy(sizePolicy);

    QTableWidgetItem* pItem = new QTableWidgetItem();
    pItem->setText("  Тест");
    pItem->setTextAlignment(Qt::AlignLeft);
    QFont f = pItem->font();
    f.setBold(true);
    pItem->setFont(f);
    testView->setHorizontalHeaderItem(colNumTestDescr, pItem);

    pItem = new QTableWidgetItem();
    pItem->setText("Число\nпроходов");
    pItem->setTextAlignment(Qt::AlignCenter | (Qt::Alignment)Qt::TextWordWrap);
    pItem->setFont(f);
    testView->setHorizontalHeaderItem(colNumTestCycle, pItem);

    pItem = new QTableWidgetItem();
    pItem->setText("Число ошибок\nпоследнего запуска");
    pItem->setTextAlignment(Qt::AlignCenter | (Qt::Alignment)Qt::TextWordWrap);
    pItem->setFont(f);
    testView->setHorizontalHeaderItem(colNumTestErrLast, pItem);

    pItem = new QTableWidgetItem();
    pItem->setText("Число ошибок\nвсех запусков");
    pItem->setTextAlignment(Qt::AlignCenter | (Qt::Alignment)Qt::TextWordWrap);
    pItem->setFont(f);
    testView->setHorizontalHeaderItem(colNumTestErrAll, pItem);
    ///LLL cout << "Widths: " << testView->columnWidth(colNumTestDescr) << "  " << testView->columnWidth(colNumTestCycle) << "  " << testView->columnWidth(colNumTestErrLast) << "  " << testView->columnWidth(colNumTestErrAll) << endl;

    testView->setRowCount(2);

    butAddOne = new QPushButton(testView);
    int sz = testView->horizontalHeader()->height();
    butAddOne->setFixedSize(sz * 8 / 5, sz);
    butAddOne->setIcon(picAddOne);
    butAddOne->setIconSize(QSize(sz * 4 / 5, sz * 4 / 5));
    butAddOne->setToolTip("Добавить тест");
    testView->setCellWidget(0, 0, butAddOne);

    butAddAll = new QPushButton(testView);
    butAddAll->setFixedSize(sz * 8 / 5, sz);
    butAddAll->setIcon(picAddAll);
    butAddAll->setIconSize(QSize(sz * 4 / 5, sz * 4 / 5));
    butAddAll->setToolTip("Добавить полный набор тестов");
    testView->setCellWidget(1, 0, butAddAll);

    connect(butAddOne, SIGNAL(clicked()), this, SLOT(onAddOne()));
    connect(butAddAll, SIGNAL(clicked()), this, SLOT(onAddAll()));
    
    actTestDel = new QAction(tr("Удалить"), this);
    actTestEdit = new QAction(tr("Изменить"), this);

    connect(testView, SIGNAL(customContextMenuRequested(const QPoint &)), this, SLOT(onCustomMenu(const QPoint &)));
    connect(actTestDel, SIGNAL(triggered()), this, SLOT(actDelTest()));
    connect(actTestEdit, SIGNAL(triggered()), this, SLOT(actEditTest()));
}

void RamTests::onCustomMenu(const QPoint & point)
{
    QTableWidgetItem *pItem = testView->itemAt(point);
    if (!pItem)
        return;
    
    curTest = pItem->row();
    testView->selectRow(curTest);

    if (curTest >= 0 && curTest < numTest)
    {
        QMenu menu;
        menu.addAction(actTestEdit);
        menu.addAction(actTestDel);

        menu.exec(testView->mapToGlobal(point));
    }
}

void RamTests::editTest()
{
    DialTestRam dial(this, tests[curTest], maxMemSize);
    if (dial.exec() == QDialog::Accepted) {
        struct ramTestParam param;
        dial.get(param);
        RamTest* test = createTest(param.testType, param.begRam, param.endRam, param.blockMode);
        if (test)
        {
            delete tests[curTest];
            tests[curTest] = test;
            testView->item(curTest, colNumTestDescr)->setText(test->fullDescription());
            testView->item(curTest, colNumTestCycle)->setText("-");
            resetCounterItem(testView->item(curTest, colNumTestErrLast), true);
            resetCounterItem(testView->item(curTest, colNumTestErrAll), true);
        }
    }
}

void RamTests::actEditTest()
{
    editTest();
}

void RamTests::onEditTest(QTableWidgetItem* pItem)
{
    if (inRunRamTests)
        return;
    unsigned row = pItem->row();
    if (row < numTest)
    {
        curTest = row;
        editTest();
        testView->selectRow(row);
    }
}

void RamTests::selectTest(QTableWidgetItem* pItem)
{
    if (inRunRamTests)
        return;
    unsigned row = pItem->row();
    if (row < numTest)
        curTest = row;
    if (curTest >= 0)
        testView->selectRow(curTest);
}

void RamTests::actDelTest()
{
    delete tests[curTest];
    testView->removeRow(curTest);
    if (numTest == 1) {
        emit numTestChanged(false);
        curTest = -1;
    }
    else {
        for (unsigned i = curTest + 1; i < numTest; i++)
            tests[i - 1] = tests[i];
        if (curTest >= numTest-1)
        curTest --;
        testView->selectRow(curTest);
    }
    numTest--;
    tests.pop_back();
}

void RamTests::blockButtons(bool inRun)
{
    inRunRamTests = inRun;
    butAddAll->setEnabled(!inRun);
    butAddOne->setEnabled(!inRun);
    actTestDel->setEnabled(!inRun);
    actTestEdit->setEnabled(!inRun);
    if (inRun)
        disconnect(testView, SIGNAL(customContextMenuRequested(const QPoint &)), this, SLOT(onCustomMenu(const QPoint &)));
    else
        connect(testView, SIGNAL(customContextMenuRequested(const QPoint &)), this, SLOT(onCustomMenu(const QPoint &)));
}

void RamTests::onAddOne()
{
    DialTestRam dial(this, maxMemSize);
    if (dial.exec() == QDialog::Accepted) {
        struct ramTestParam param;
        dial.get(param);
        RamTest* test = createTest(param.testType, param.begRam, param.endRam, param.blockMode);
        if (test)
            addTest(test);
    }
}

void RamTests::onAddAll()
{
    for (int i = 0; i < TEST_RAM_UNKNOWN; i++)
    {
        RamTest* test = createTest(i, 0, maxMemSize, true);
        if (test)
            addTest(test);
        test = createTest(i, 0, maxMemSize, false);
        if (test)
            addTest(test);
    }
}

RamTest* RamTests::createTest(int testType, unsigned int beg, unsigned int end, bool mode)
{
    switch (testType)
    {
    case TEST_RAM_ADDR_ADDR:
        return new RamTestAddrAddr(&pWorkThr, beg, end, mode);
    case TEST_RAM_INV_ADDR:
        return new RamTestAddrInvAddr(&pWorkThr, beg, end, mode);
    case TEST_RAM_CONST:
        return new RamTestConst(&pWorkThr, beg, end, mode);
    case TEST_RAM_RUN_1:
        return new RamTestRunning01(&pWorkThr, beg, end, mode, false);
    case TEST_RAM_RUN_0:
        return new RamTestRunning01(&pWorkThr, beg, end, mode, true);
    case TEST_RAM_CHESS:
        return new RamTestChess(&pWorkThr, beg, end, mode);
    default:
        return NULL;
    }
}

void RamTests::resetCounterItem(QTableWidgetItem* item, bool init)
{
    if (init) {
        item->setText("-");
        item->setTextColor(Qt::black);
    }
    else
    {
        item->setText(QString("%1").arg(item->text().toInt() + 1));
        item->setTextColor(Qt::red);
    }
    QFont font = item->font();
    font.setBold(!init);
    item->setFont(font);
}

/////////////////////////////////////////////////////////////////////////////

/*
RamTest::RamTest(RamTestThread** th)
: thrd(th),
blk(true),
begRam(),
endRam(0xFF),
numErr(0), numErrAll(0)
{
}
*/

RamTest::RamTest(RamTestThread** th, WORD beg, WORD end, bool mod)
: thrd(th),
blk(mod),
begRam(beg),
endRam(end),
numErr(0), numErrAll(0)
{
}

void RamTest::singleRun()
{
    if ((*thrd)->checkStopped())
        return;

    int err = 0;

    if (blk) {
        for (size_t i = begRam; i <= endRam; i++)
            (*thrd)->writeToBuf(i, genData(i));
        (*thrd)->testRamBlock(begRam, endRam, numErr, err);
    }
    else {
        for (size_t i = begRam; i <= endRam; i++) {
            if (!(*thrd)->testRamSingleCell(i, genData(i), numErr, err))
                break;
        }
    }
    (*thrd)->checkFatal();
    (*thrd)->checkStopped();

    numErr += err;
    numErrAll += err;
    bool ok = err == 0;
    QString s = QString("%1  тест %2 ").arg(ok ? "  + Норма " : "  - Сбой  ").arg(blockModeStr()) +
        description() + QString(", ошибок - %1").arg(err);

    if (!ok)
        (*thrd)->LAS_RAM(s, !ok, 1);

    (*thrd)->logDetail();
}
 

QString RamTest::fullDescription() const
{
    return testTypeStr() +
        QString(", диапазон %1:%2, ").arg(begRam, 4, 16, QLatin1Char('0')).arg(endRam, 4, 16, QLatin1Char('0'))
        + blockModeStr();
}

//void RamTests::RegsTests()
//{
//
//}

///////////////////////////////// Тесты

int RamTest::runRamTest()
{
    runTest();
    return numErr;
}

void RamTestAddrAddr::runTest()
{
    singleRun();
}

void RamTestAddrInvAddr::runTest()
{
    singleRun();
}

void RamTestChess::runTest()
{
    direct = true;
    singleRun();

    direct = false;
    singleRun();
}

void RamTestConst::runTest()
{
    value = 0;
    singleRun();
    value = 0xFFFF;
    singleRun();
    value = 0xAAAA;
    singleRun();
    value = 0x5555;
    singleRun();
    value = 0x8888;
    singleRun();
}

void RamTestRunning01::runTest()
{
    position = 0;
    for (size_t val = 1; val <= 0x8000; val = val << 1) {
        value = zero ? ~val : val;
        singleRun();
        position++;
    }
}

//
//void RamTests::ReactionToStopButton()
//{
//	OnStopTestingReport();
//	BaseOfThread::ReactionToStopButton();
//}
/////////////////////////////////////////////////////////////////////////////
