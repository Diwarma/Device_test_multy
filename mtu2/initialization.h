#ifndef INITIALIZATION_H
#define INITIALIZATION_H

#include <QDialog>
#include "includer.h"

namespace Ui {
	class Dialog;
}

class Initialization : public QDialog
{
    Q_OBJECT

    std::vector<INI_TUNE> devices;
    bool tuneChanged;

    void onDisplay(void);
    void updateDisplay(void);
    int DevicesInitialization(void);
    // Соотнесение ролей
    // параметр role = true
    void Roles(bool role = false);
    void EquiParams(INI_TUNE& dst, const INI_TUNE& src);
	void setRole(void);

public:
	explicit Initialization(Ui::Dialog *dui, QWidget *parent = 0);
    ~Initialization();

signals:
	void checkBut();
public slots:
    void on_butRoles_clicked();
    void onButOk();
	void doubleClickTable();
    void resetDevices();
	void updateDevices();
    virtual void reject();

private:
	Ui::Dialog *ui;
};

#endif // INITIALIZATION_H
