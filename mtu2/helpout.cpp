#include "helpout.h"
#include "qtextcodec.h"


HelpOut::HelpOut(QWidget *parent)
	: QDialog(parent)
{
	ui.setupUi(this);

	/*QTextCodec* codec = QTextCodec::codecForName("UTF-8");
	QTextCodec::setCodecForLocale(codec);*/
	//ui.textBrowser->setText

}

HelpOut::~HelpOut()
{

}


void HelpOut::setFile(QString file)
{
	ui.textBrowser->setFontWeight(70);
	ui.textBrowser->setFontFamily("Courier");

	ui.textBrowser->insertPlainText(QString("Загрузка из файла ") + file);

	if(!file.isEmpty())	
		ui.textBrowser->setSource(QUrl::fromLocalFile(file));
	else {
		;
	}
}
