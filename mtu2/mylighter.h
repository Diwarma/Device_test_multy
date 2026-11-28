#ifndef MYLIGHTER_H
#define MYLIGHTER_H

#include <QSyntaxHighlighter>

class MyLighter : public QSyntaxHighlighter
{
	Q_OBJECT

public:
	MyLighter(QTextDocument *parent);
	~MyLighter();

	virtual void highlightBlock(const QString &text);
	QString out;

private:
	
};

#endif // MYLIGHTER_H
