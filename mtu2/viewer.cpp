#include "viewer.h"
#include "qfile.h"
#include "qfiledialog.h"
#include "qprogressdialog.h"


Viewer::Viewer(QString filename, QWidget *parent)
	: QDialog(parent),
	excep("Viewer"),
	filename_(filename),
	changeNormal(false),
	countBS(0)
{
	ui.setupUi(this);
	
	//connect(ui.butBack, SIGNAL(clicked()), ui.text, SLOT(backward()));
	connect(ui.butFind, SIGNAL(clicked()), this, SLOT(onFind()));
	connect(ui.butOpen, SIGNAL(clicked()), this, SLOT(onOpen()));

	pTimer = new QTimer();
    connect(pTimer, SIGNAL(timeout()), this, SLOT(actTimer()));
	pTimer->start(200);

	//try{
	//openAndView();
	//}
	//catch(ExCh* e){
	//	// тут нужен вывод на экран!
	//}
	//catch(...) {
	//
	//}

}

Viewer::~Viewer()
{

}

void  Viewer::actTimer()
{
	openAndView();
}

void Viewer::createProgress()
{
	//pProgr = new DialProgress();
	//connect(this, SIGNAL(setProc(int)), pProgr, SLOT(onSetProc(int)));
	//pProgr->setModal(false);
	//pProgr->setAttribute(Qt::WA_DeleteOnClose);	
	//pProgr->show();
	//emit setProc(10);
}

void Viewer::processed(QString& line)
{
	QString temp;
	if(changeNormal) {
		//ui.text->setTextColor(Qt::black);
		//ui.text->setFontUnderline(false);
		changeNormal = false;
	}
	if(line.contains("***")) {
		//ui.text->setFontUnderline(true);
		changeNormal = true;
	}
	if(line.contains("*X*")) {
		//ui.text->setTextColor(Qt::red);
		changeNormal = true;
	}
	
	ui.text->appendPlainText(line);
	
}


void Viewer::onFind(void)
{
	QTextDocument::FindFlags flags = 0;
	update();
	if(ui.up->isChecked())
		flags |= QTextDocument::FindBackward;
	if(ui.checkRegs->isChecked())
		flags |= QTextDocument::FindCaseSensitively;
	if(ui.checkWhole->isChecked())
		flags |= QTextDocument::FindWholeWords;
	
	ui.text->find(ui.line->text(), flags);

}


void Viewer::onOpen(void)
{
	QString fileName = QFileDialog::getOpenFileName(this, "Выберите файл:",
                           "",
                           tr("Текстовый (*.txt);;Все (*.*)"));
	if(!fileName.isEmpty()) {
		filename_ = fileName;
		ui.text->clear();
		bufstr.clear();
		openAndView();
	}
}

void Viewer::openAndView(void)
{
	QFile* file = new QFile(filename_); 
    if (!file->open(QIODevice::ReadOnly | QIODevice::Text)) {        
		excep.eject((QString("Невозможно открыть файл ") + filename_).toStdString()) ;
    }
	setWindowTitle("Файл : " + filename_);
	ui.text->setReadOnly(true);
	highlighter = new MyLighter(ui.text->document());
	QString line = file->readLine();	

	int x = line.size();
	long long countRounds = 0;
	while(!line.isEmpty()) {

		if((countRounds % 10000) == 0) {
			ui.text->setPlainText(QString ("Обработка :  %1 байт").arg(x));
			ui.text->update();		
			qApp->processEvents();
		}
		bufstr += line;
		line= file->readLine();
		x += line.size();
		//processed(line);
		countRounds ++;
	}

	ui.text->setPlainText(QString ("Обработано : %1 байт.\nЗагрузка буфера. Ждите ... ").arg(x));
	ui.text->update();		
	qApp->processEvents();
	ui.text->setPlainText(bufstr);

	file->close();


}