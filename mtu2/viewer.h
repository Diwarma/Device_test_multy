#ifndef VIEWER_H
#define VIEWER_H

#include <QDialog>
#include "ui_viewer.h"
#include "ExCh.h"
#include "mylighter.h"
#include <qtimer.h>

class Viewer : public QDialog
{
	Q_OBJECT
	
	QString filename_;
	ExCh excep;
	bool changeNormal;
	QString bufstr;
	size_t countBS;
	MyLighter *highlighter;
	QTimer* pTimer;

public:
	Viewer(QString filename, QWidget *parent = 0);
	~Viewer();
	void createProgress();
	void openAndView(void);

public slots:
	
	//void backward(void);
	void onFind(void);
	void onOpen(void);
	void actTimer();

signals:
	void setProc(int prc);

private:
	Ui::Viewer ui;

	void processed(QString& line);
	
};

#endif // VIEWER_H
