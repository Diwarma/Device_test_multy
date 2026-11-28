#ifndef MYDOCKWIDGET_H
#define MYDOCKWIDGET_H

#include <QDockWidget>

class MyDockWidget : public QDockWidget
{
    Q_OBJECT

public:
    MyDockWidget(QWidget *parent) : QDockWidget(parent) {}
    ~MyDockWidget() {}

private:
	
};

#endif // MYDOCKWIDGET_H
