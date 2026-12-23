#include "staff.h"
#include "ui_staff.h"
#include "main_window.h"
#include <QRandomGenerator>
#include <QMessageBox>

StaffDialog::StaffDialog(MainWindow* mainWindow, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::StaffDialog)
    , m_mainWindow(mainWindow)
{
    ui->setupUi(this);

    ui->tabWidget->setTabText(0, "Add / Edit");
    ui->tabWidget->setTabText(1, "List / Search");
    ui->tabWidget->setTabText(2, "Remove");

    ui->idLabel->hide();
    ui->idField->hide();

    ui->roleLabel->hide();
    ui->roleField->hide();
}

StaffDialog::~StaffDialog()
{
    delete ui;
}

void StaffDialog::on_buttonBox_accepted()
{
    if (!m_mainWindow) {
        QMessageBox::critical(this, "Error", "Main window not found!");
        return;
    }

    if (ui->newOption->isChecked()) {
        QString name, salary, license, specialty, role;

        if (ui->doctorOption->isChecked()) {
            name = ui->nameField->text();
            salary = ui->salaryField->text();
            license = ui->licenseField->text();
            specialty = ui->specialtyField->text();
            role = "Doctor";

            if (name.isEmpty() || salary.isEmpty() || license.isEmpty() || specialty.isEmpty()) {
                QMessageBox::warning(this, "Error", "Fill in all the fields!");
                return;
            }

            m_mainWindow->addDoctor(Doctor(name, salary, role,
                                             QString::number(QRandomGenerator::global()->bounded(10000, 99999)), license, specialty));

            QMessageBox::information(this, "Success", "Doctor added!");
        }
        else {
            name = ui->nameField->text();
            salary = ui->salaryField->text();
            role = ui->roleField->text();

            if (name.isEmpty() || salary.isEmpty() || role.isEmpty()) {
                QMessageBox::warning(this, "Error", "Fill in all the fields!");
                return;
            }

            m_mainWindow->addEmployee(Employee(name, salary, role,
                                             QString::number(QRandomGenerator::global()->bounded(10000, 99999))));

            QMessageBox::information(this, "Success", "Employee added!");
        }
    }
    else if (ui->editOption->isChecked()) {

        QString id = ui->idField->text();
        int index = -1;
        QString name, salary, license, specialty, role;

        if (id.isEmpty()){
            QMessageBox::warning(this, "Error", "Enter an ID");
            return;

        }

        if (ui->doctorOption->isChecked()) {

            name = ui->nameField->text();
            salary = ui->salaryField->text();
            license = ui->licenseField->text();
            specialty = ui->specialtyField->text();
            role = "Doctor";

            for (size_t i = 0; i < m_mainWindow->staff().size(); i++){
                if (m_mainWindow->staff().at(i)->id() == id){
                    index = i;
                }
            }

            if (index < 0) {
                QMessageBox::warning(this, "Error", "Employee not found!");
                return;
            }

            if (!name.isEmpty()){
                m_mainWindow->staff().at(index)->setName(name);
            }

            if (!salary.isEmpty()){
                m_mainWindow->staff().at(index)->setSalary(salary);
            }

            if (!license.isEmpty()){
                m_mainWindow->staff().at(index)->setLicense(license);
            }

            if (!specialty.isEmpty()){
                m_mainWindow->staff().at(index)->setSpecialty(specialty);
            }

            QMessageBox::information(this, "Success", "Doctor updated!");

        }
        else{
            name = ui->nameField->text();
            salary = ui->salaryField->text();
            role = ui->roleField->text();

            for (size_t i = 0; i < m_mainWindow->staff().size(); i++){
                if (m_mainWindow->staff().at(i)->id() == id){
                    index = i;
                }
            }

            if (index < 0) {
                QMessageBox::warning(this, "Error", "Employee not found!");
                return;
            }

            if (!name.isEmpty()){
                m_mainWindow->staff().at(index)->setName(name);
            }

            if (!salary.isEmpty()){
                m_mainWindow->staff().at(index)->setSalary(salary);
            }

            if (!role.isEmpty()){
                m_mainWindow->staff().at(index)->setRole(role);
            }

            QMessageBox::information(this, "Success", "Employee updated!");
        }

    }
    else {
        QMessageBox::warning(this, "Warning", "Choose an option!");
    }

    ui->nameField->clear();
    ui->salaryField->clear();
    ui->licenseField->clear();
    ui->specialtyField->clear();
    ui->roleField->clear();
}

void StaffDialog::on_listButton_clicked()
{
    if (!m_mainWindow) {
        QMessageBox::critical(this, "Error", "Main window not found!");
        return;
    }

    ui->fullList->clear();

    for (size_t i = 0; i < m_mainWindow->staff().size(); i++) {
          if (m_mainWindow->staff().at(i) != nullptr) {
            ui->fullList->addItem(m_mainWindow->staff().at(i)->info());
          }
    }
}

void StaffDialog::on_newOption_pressed()
{
}

void StaffDialog::on_newOption_clicked()
{
    ui->idField->hide();
    ui->idLabel->hide();
}

void StaffDialog::on_otherOption_clicked()
{
    ui->roleLabel->show();
    ui->roleField->show();
    ui->specialtyField->hide();
    ui->specialtyLabel->hide();
    ui->licenseField->hide();
    ui->licenseLabel->hide();
}

void StaffDialog::on_doctorOption_clicked()
{
    ui->roleLabel->hide();
    ui->roleField->hide();
    ui->specialtyField->show();
    ui->specialtyLabel->show();
    ui->licenseField->show();
    ui->licenseLabel->show();
}

void StaffDialog::on_editOption_clicked()
{
    QMessageBox::information(this, "Notice", "Enter the ID and only the fields you want to change. Leave the others blank.");
    ui->idField->show();
    ui->idLabel->show();
}

void StaffDialog::on_buttonBox_rejected()
{
    this->close();
}

void StaffDialog::on_searchButton_clicked()
{
    ui->searchResults->clear();

    QString name = ui->searchField->text();
    int index = -1;

    for (size_t i = 0; i < m_mainWindow->staff().size(); i++){
        if (m_mainWindow->staff().at(i) != nullptr && m_mainWindow->staff().at(i)->name().contains(name,  Qt::CaseInsensitive)){
                ui->searchResults->addItem(m_mainWindow->staff().at(i)->info());
                index = i;
        }
    }

    if (index < 0) {
        QMessageBox::information(this, "Notice", "Employee not found");

    }

}

void StaffDialog::on_searchButton2_clicked()
{
    ui->searchResults2->clear();

    QString name = ui->searchField2->text();
    int index = -1;

    for (size_t i = 0; i < m_mainWindow->staff().size(); i++){
        if (m_mainWindow->staff().at(i) != nullptr &&
            m_mainWindow->staff().at(i)->name().contains(name,  Qt::CaseInsensitive)){
            ui->searchResults2->addItem(m_mainWindow->staff().at(i)->info());
            index = i;
        }
    }

    if (index < 0) {
        QMessageBox::information(this, "Notice", "Employee not found");
    }
}

void StaffDialog::on_removeButton_clicked()
{
    QString id = ui->removeIdField->text();

    if (id.isEmpty()) {
        QMessageBox::warning(this, "Error", "Enter an ID");
        return;
    }

    if (m_mainWindow->removeEmployee(id)) {
        QMessageBox::information(this, "Success", "Employee removed!");
    } else {
        QMessageBox::warning(this, "Error", "Employee not found!");
    }
}

void StaffDialog::on_tab_windowTitleChanged(const QString &)
{
}

