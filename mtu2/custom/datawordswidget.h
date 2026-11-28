#ifndef DATAWORDSWIDGET_H
#define DATAWORDSWIDGET_H

#include <QWidget>
#include "ui_datawordswidget.h"
#include <QPaintEvent>
#include "../includer.h"

class DataWordsWidget : public QWidget
{
	Q_OBJECT

	ValidateMess* pMess;
	WORD def[32];

	void fillDatas(WORD val);
	void setDefault(void);

public:
	DataWordsWidget(QWidget *parent = 0);
	~DataWordsWidget();

	void set(ValidateMess* pvm);

protected:
	virtual void paintEvent(QPaintEvent* paint);
public:
	void dataUpdate();

public slots:
	void updateDatasSlot(void);
	void onButChange(void);
	void onBox(int val);

signals:
	void updateDatasSignal(void);

private:
	Ui::DataWordsWidget ui;
};

#endif // DATAWORDSWIDGET_H
