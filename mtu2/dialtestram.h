#ifndef DIALTESTRAM_H
#define DIALTESTRAM_H

#include <QDialog>
#include "ui_dialtestram.h"
#include "ramtestincluder.h"

class RamTest;

class DialTestRam : public QDialog
{
    Q_OBJECT

    unsigned int   memSize;

public:
    explicit DialTestRam(QWidget *parent, RamTest* pTst, unsigned int maxMemSize);
    explicit DialTestRam(QWidget *parent, unsigned int maxMemSize);
    ~DialTestRam();

    void get(ramTestParam&);

private slots:
    void onButOk(void);
    void onRamAll(bool);

private:
	Ui::DialTestRam ui;

    ramTestParam param;

	void defaultTune(void);
	bool tuneToParams(void);
};

#endif // DIALTESTRAM_H
