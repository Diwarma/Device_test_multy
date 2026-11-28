#include "mylighter.h"

MyLighter::MyLighter(QTextDocument *parent)
	: QSyntaxHighlighter(parent),
	out("*")
{

}

MyLighter::~MyLighter()
{

}

void MyLighter::highlightBlock(const QString &text)
{
    QTextCharFormat myClassFormat;
    myClassFormat.setFontWeight(QFont::Bold);
    myClassFormat.setForeground(Qt::darkCyan);
    QString pattern = "\\*\\*\\* Сообщение №\\d+.+" ;//"\\Q***\\E.*\\S";
	if(!pattern.isEmpty()) {
		QRegExp expression(pattern);
		int index = text.indexOf(expression);
		while (index >= 0) {
			int length = expression.matchedLength();
			setFormat(index, length, myClassFormat);
			index = text.indexOf(expression, index + length);
		}
	}

	QTextCharFormat clFormatWrd;
    clFormatWrd.setFontWeight(QFont::Bold);
    clFormatWrd.setForeground(Qt::darkBlue);
    pattern = "(BSW-ЦУ|BSW-слово2|КС2|КС|BSW-ЭУ|ОСпрм|ОСпрд|ОС|СПВ \\(LB\\)|Число СД)";//"\\Q***\\E.*\\S";
	if(!pattern.isEmpty()) {	
		QRegExp expression(pattern);
		int index = text.indexOf(expression);
		while (index >= 0) {
			int length = expression.matchedLength();
			setFormat(index, length, clFormatWrd);
			index = text.indexOf(expression, index + length);
		}
	}

	QTextCharFormat clFormatErr;
	clFormatErr.setFontWeight(QFont::Bold);
	clFormatErr.setForeground(Qt::red);
	pattern = "(\\*X\\* Сообщение №\\d+.+)|(\\*\\!.+)";//"\\Q***\\E.*\\S";
	if(!pattern.isEmpty()) {
		QRegExp expErr(pattern);
		int index = text.indexOf(expErr);
		while (index >= 0) {
			int length = expErr.matchedLength();
			setFormat(index, length, clFormatErr);
			index = text.indexOf(expErr, index + length);
		}
	}	

	QTextCharFormat clFormatTraceBC;
    clFormatTraceBC.setFontWeight(QFont::Bold);
	clFormatTraceBC.setForeground(Qt::darkGreen);
    pattern = ".+  - OK";//"\\Q***\\E.*\\S";
	if(!pattern.isEmpty()) {	
		QRegExp expression(pattern);
		int index = text.indexOf(expression);
		while (index >= 0) {
			int length = expression.matchedLength();
			setFormat(index, length, clFormatTraceBC);
			index = text.indexOf(expression, index + length);
		}
	}

	QTextCharFormat clFormatTraceBCEr;
    clFormatTraceBCEr.setFontWeight(QFont::Bold);
	clFormatTraceBCEr.setForeground(Qt::red);
    pattern = ".+  - ERROR! ";//"\\Q***\\E.*\\S";
	if(!pattern.isEmpty()) {	
		QRegExp expression(pattern);
		int index = text.indexOf(expression);
		while (index >= 0) {
			int length = expression.matchedLength();
			setFormat(index, length, clFormatTraceBCEr);
			index = text.indexOf(expression, index + length);
		}
	}

	QTextCharFormat clFormatTraceWM;
    clFormatTraceWM.setFontWeight(QFont::Bold);
    pattern = "COM|COM1|COM2|STAT|STAT1|STAT2|DATA|BC->RT|RT->BC|RT->RT|MODECODE|TX|RX|BROADCAST";
	if(!pattern.isEmpty()) {	
		QRegExp expression(pattern);
		int index = text.indexOf(expression);
		while (index >= 0) {
			int length = expression.matchedLength();
			setFormat(index, length, clFormatTraceWM);
			index = text.indexOf(expression, index + length);
		}
	}
}