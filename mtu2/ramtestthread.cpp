
#include <QThread>
#include "ramtestthread.h"
#include "RamTests.h"

RamTestThread::RamTestThread(DeviceMDCh* pDevice, QDialog* anc) :
BaseOfThread(anc),
pRamWrite(NULL),
pRamRead(NULL),
glErr(0),
pDev(pDevice),
//outOfTests(false),
curTest(NULL),
ready(false),
valid(false),
fatal(false)
{
    exception.set(ExCh::MODULE, "RamTestThread");
    if (pDev != NULL)
    {
        unsigned int maxMemSize = pDev->memorySize();
        if (maxMemSize != 0) {

            pRamWrite = new WORD[maxMemSize];
            pRamRead = new WORD[maxMemSize];
            valid = (anc != NULL) && (pRamWrite != NULL) && (pRamRead != NULL);
        }
    }
}

RamTestThread::~RamTestThread(void)
{
    ///LLL cout << "deleting pWorkThr\n";
    if (pRamWrite)
        delete[] pRamWrite;
    if (pRamRead)
        delete[] pRamRead;
}

void RamTestThread::start()
{
	timebegin = QTime::currentTime();
    try{
        LAS("* Начало тестирования : " + as.GetTime());

        startTesting();

        while (!stopped && !fatal && (curTest != NULL)) {
            runCurTest();
        }
    }
	catch(ExCh e)
	{
		QString str = QString("%1 %2").arg(e.noError ? "" : "Ошибка: ").arg(e.out().c_str());
        LAS(str, false);
	}
	catch(...) {
        QString str("Необрабатываемое исключение в ф-ции RamTestThread::start() !");
		Log::getLog()->rec(str.toStdString());		
        cout << "Unknown exception in RamTestThread::start() !\n";
        fatal = true;
        LAS(str, false);
    }

    OnStopTestingReport();
}

void RamTestThread::OnStopTestingReport()
{
	QString hs;
	QTime timeend = QTime::currentTime();
	LAS("* Время окончания тестирования : " + as.GetTime());
	QString strt = as.DecodeTime(as.DiffTimes(timebegin, timeend));
	//LAS(" ...");
	hs = QString("Результат тестирования : %1 (ошибок : %2).")
			.arg(fatal ? "АВАРИЙНОЕ ЗАВЕРШЕНИЕ" : (glErr ? "тесты выявили ошибку" : "тесты пройдены успешно")).arg(glErr);

    LAS(hs, false);
	LAS(" (общее время тестирования : " + strt +" )\n");		
}

void RamTestThread::startTesting()
{
	exception.setFunc("startTesting: startTesting");
    if (pDev == NULL || !pDev->isOpen())
		exception.eject("устройство не найдено");
	QString s = QString("Тестирование памяти устройства %1").arg(Utilitarian::GetShortDescriptionOfDevice(pDev));
	LAS(s);
}

void RamTestThread::runCurTest()
{
    ready = false;
    int err = curTest->runRamTest();
    glErr += err;

    bool ok = (err == 0);
    QString s;

    if (ok)
        s = QString("+ НОРМА   тест ") + curTest->blockModeStr() + QString(" ") +
            curTest->testTypeStr() + QString(", ошибок - %1").arg(err);
    else
        s = QString("- СБОЙ    тест ") + curTest->blockModeStr() + QString(" ") +
        curTest->testTypeStr() + QString(", всего ошибок - 0");

    LAS(s, ok);  // в окно выведется если были ошибки или если включено allPrint, запись в log - без условий
    logDetail();

    emit testFinished();
    while (!ready) QThread::msleep(50);
}

bool RamTestThread::testRamBlock(unsigned int begRam, unsigned int endRam, int totalErr, int &err)
{
    err = 0;
    try {
        if (pDev->sc_WriteRamBlock(begRam, endRam - begRam + 1, pRamWrite + begRam)) {
            fatal = true;
            return false;
        }
        /**/
        /// LLL Эта вставка для тестирования ошибок
        //pDev->sc_WriteRam(0, 0);
        //pDev->sc_WriteRam(16, 16);
        //pDev->sc_WriteRam(0xf00, 0xf00);
        //pDev->sc_WriteRam(1, 55); pDev->sc_WriteRam(2, 16);  pDev->sc_WriteRam(17, 4096); pDev->sc_WriteRam(18, 0xFFFF);
        //pDev->sc_WriteRam(20,20); pDev->sc_WriteRam(21,21); pDev->sc_WriteRam(22,22); pDev->sc_WriteRam(23,23); pDev->sc_WriteRam(0xFF,0xFF);
        /**/
        if (pDev->sc_ReadRamBlock(begRam, endRam - begRam + 1, pRamRead + begRam)) {
            fatal = true;
            return false;
        }
    }
    catch (...) {
        fatal = true;
        /// LLL emit write("read-write exception", false);
        cout << "Unknown read-write exception" << endl;
        return false;
    }

    for (size_t i = begRam; i <= endRam; i++) {
        if (pRamWrite[i] != pRamRead[i]) {
            err++;
            emit errorFound();
            FixError(i, pRamWrite[i], pRamRead[i], totalErr + err > maxErrOut);
        }
    }
    return true;
}

bool RamTestThread::testRamSingleCell(unsigned int addr, WORD data, int totalErr, int &err)
{
    WORD rd;

    if (stopped || fatal) {
        return false;
    }

    try {
        if (pDev->sc_WriteRam(addr, data)) {
            fatal = true;
            return false;
        }
        rd = pDev->sc_ReadRam(addr);
    }
    catch (...) {
        fatal = true;
        return false;
    }

    if (rd != data) {
        err++;
        emit errorFound();
        FixError(addr, data, rd, totalErr + err > maxErrOut);
    }
    return true;
}

void RamTestThread::FixError(size_t cell, WORD wrt, WORD read, bool skip)
{
    QString s = QString("---  ошибка в ячейке 0x%1 : запись 0x%2 чтение 0x%3").
        arg(cell, 5, 16, QLatin1Char('0')).
        arg(wrt, 4, 16, QLatin1Char('0')).
        arg(read, 4, 16, QLatin1Char('0'));

    // textOut->append(s);
    if (!skip)
        emit write(s, false);  // здесь не LAS, потому что ошибки пишутся в detailErrors
    detailErrors += s;
    detailErrors += "\n";
}

void RamTestThread::logDetail(void)
{
    if (!detailErrors.isEmpty()) {
        /// LLL здесь возможна запись в log
        detailErrors = "";
    }
}

bool RamTestThread::checkStopped(void)
{
    if (stopped) {
        ReactionToStopButton();
    }
    return stopped;
}

void RamTestThread::checkFatal(void)
{
    if (fatal) {
        ExCh exch;
        exch.noError = true;
        exch.eject("* Ошибка доступа к устройству...:");
        }
}

void RamTestThread::LAS(QString str, bool error)
{
    emit write(str, error);
    writeLog(str);
}

void RamTestThread::LAS_RAM(QString str, bool error, int mode)
{
    emit write1(str, error, mode);
    writeLog(str);
}

/*
bool RamTests::readRamBlock(unsigned int begin, unsigned int size) const
{
    return pDev->sc_ReadRamBlock(begin, size, pRamRead);
}

bool RamTests::writeRamBlock(unsigned int begin, unsigned int size)
{
    return pDev->sc_WriteRamBlock(begin, size, pRamWrite);
}

WORD RamTests::readRam(unsigned int cell) const
{
    return pDev->sc_ReadRam(cell);
}

bool RamTests::writeRam(unsigned int cell, WORD value)
{
    return pDev->sc_WriteRam(cell, value);
}

*/
