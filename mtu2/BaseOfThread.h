#pragma once

#include "ExCh.h"
#include "qstring.h"
#include "qobject.h"
#include "qlistwidget.h"
#include "qevent.h"
#include "includer.h"
#include "dialog.h"


class Dialog;

class BaseOfThread : public QObject
{
	Q_OBJECT

protected:

	virtual void ReactionToStopButton();
	virtual void start() = 0 ;

	
	Dialog* pDial;

public slots:
    void process();
	void onStop();
 
signals:
    void finished();
    void error(QString err);
	void write(QString str, bool err);

public:

	BaseOfThread(QDialog* pDlg = NULL);
	virtual ~BaseOfThread(void);

	bool stopped;
	bool debug_ok;
	bool dump;
	bool autodump;
	ExCh exception;

	virtual void LAS(QString str, bool error = false);
};

