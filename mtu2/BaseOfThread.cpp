#include "BaseOfThread.h"
#include "includer.h"



BaseOfThread::BaseOfThread(QDialog* pDlg) :
	pDial((Dialog*)pDlg),
	debug_ok(false),
	dump(false),
	stopped(false)
{
}

BaseOfThread::~BaseOfThread(void)
{
}

void 
BaseOfThread::ReactionToStopButton()
{
	ExCh exch;
	exch.noError = true;
	exch.eject("* Прервано пользователем...:");
}

void 
BaseOfThread::LAS(QString str, bool error)
{
	emit write(str, error);
	Log::getLog()->rec(str.toStdString());
}

void BaseOfThread::process() {
    // allocate resources using new here
	start();
    qDebug("End Thread!");
    emit finished();
}


void BaseOfThread::onStop()
{
	stopped = true;
}

//bool BaseOfThread::event(QEvent* evnt)
//{
//	if((evnt->type()) == (QEvent::Type)MyEventType)
//		stopped = true;
//	 return QObject::event(evnt);
//}