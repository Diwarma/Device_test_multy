#ifndef DATASET_H
#define DATASET_H

#include <QDialog>
#include "ui_dataset.h"
#include "includer.h"

class DataSet : public QDialog
{
	Q_OBJECT

	#define MAX_SIZE_WC 32
	WORD *pData; 
	WORD tempdata[MAX_SIZE_WC];
	size_t countMess;
	QLineEdit* line[MAX_SIZE_WC];
	
	//bool MyUpdate();
	void DisplayTempData(void);

public:
	DataSet(WORD* Data, size_t count, QWidget *parent = 0);
	~DataSet();

public slots:
	void onOK(void);
	void onButGreater(void);
	void onButLower(void);
	void onButRandom(void);
	void onButOwnValue(void);
	void onChangeCell(void);

private:
	Ui::DataSet ui;
};

#endif // DATASET_H
