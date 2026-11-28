#pragma once

#include <QWidget>
#include "ui_ConfigUIBCWidget.h"

class ConfigUIBCWidget : public QWidget
{
	Q_OBJECT

public:
	ConfigUIBCWidget(QWidget *parent = 0);
	~ConfigUIBCWidget();

	Ui::ConfigUIBCWidget ui;
};
