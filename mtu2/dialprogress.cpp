#include "dialprogress.h"

DialProgress::DialProgress(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);
	ui.progressBar->setMinimum(0);
	ui.progressBar->setMaximum(0);
}

DialProgress::~DialProgress()
{

}


void 
DialProgress::onSetProc(int prc)
{
	prc = (prc >= 100) ? 100 : prc;
	ui.progressBar->setValue(prc);
	ui.progressBar->update();
}