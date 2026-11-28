#pragma once

#include <QWidget>
#include "ui_ConfigUIRTWidget.h"

class ConfigUIRTWidget : public QWidget
{
	Q_OBJECT

public:
	ConfigUIRTWidget(QWidget *parent = 0);
	~ConfigUIRTWidget();

	Ui::ConfigUIRTWidget ui;
};
