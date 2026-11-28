#ifndef DIALMESSAGES_H
#define DIALMESSAGES_H

#include <QDialog>
#include "ui_dialmessages.h"
#include "includer.h"

class DialMessages : public QDialog
{
	Q_OBJECT

	//
	bool addMessages(size_t nums);
	bool isRamOverflow(ValidateMess* pMess, size_t nums = 1);
	bool isRamOverflowOnChange(ValidateMess* pMessNew, size_t position);
	void drawMessagesList();
	bool insertMessages(size_t nums, int position, bool fromBuffer = false);
	void setMessagesCount();
	void setOnCurrentPosition(int position);
	void setOnNextPosition(int position);
	//void setOnPrevPosition(int position);
	
	MessagesArray messArr;
	ValidateMess tmpMess;
	ValidateMess* curMess;
	ValidateMess chngMess;


public:
	DialMessages(ValidateMess mess, QWidget *parent = 0);
	~DialMessages();

	void setArray(MessagesArray* pArr);
	void setAddr(ADDR Addr);
	void setSubAddr(ADDR SubAddr);
	MessagesArray* getArray() { return &messArr;};

public slots:
	//void OnButAdd(void);
	void OnButAddN(void);
	void OnButChange(void);
	void OnButCopy(void);
	void OnButInsertFromBufferN(void);
	//void OnButInsert(void);
	void OnButInsertN(void);
	void OnButDelete(void);
	void OnButUp(void);
	void OnButDown(void);
	void OnButDeleteAll(void);
	void OnbutSetSlots(void);
	void OnbutSetDefault(void);

private:
	Ui::DialMessages ui;

};

#endif // DIALMESSAGES_H
