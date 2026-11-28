#include "multy.h"

Multy::Multy(QWidget *parent)
	: QDialog(parent),
	nums(1)
{
	ui.setupUi(this);
	connect(ui.butOk, SIGNAL(clicked()), this, SLOT(onOK()));
}

Multy::~Multy()
{

}

void Multy::onOK(void)
{
	update();
	nums = ui.spinBox->value();
	accept();
}

size_t Multy::get(void)
{
	return nums;
}