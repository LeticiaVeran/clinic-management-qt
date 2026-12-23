#include "developer.h"
#include "ui_developer.h"

DeveloperDialog::DeveloperDialog(QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::DeveloperDialog)
{
    ui->setupUi(this);
}

DeveloperDialog::~DeveloperDialog()
{
    delete ui;
}
