#include "patients.h"
#include "ui_patients.h"
#include "main_window.h"
#include <QRandomGenerator>
#include <QMessageBox>

PatientsDialog::PatientsDialog(MainWindow* mainWindow, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PatientsDialog)
    , m_mainWindow(mainWindow)
{
    ui->setupUi(this);

    ui->tabWidget->setTabText(0, "Add / Edit");
    ui->tabWidget->setTabText(1, "Search");
    ui->tabWidget->setTabText(2, "Remove");

    ui->idLabel->hide();
    ui->idField->hide();
}

PatientsDialog::~PatientsDialog()
{
    delete ui;
}

void PatientsDialog::on_buttonBox_accepted()
{
    if (!m_mainWindow) {
        QMessageBox::critical(this, "Error", "Main window not found!");
        return;
    }

    if (ui->newOption->isChecked()) {
        QString name = ui->nameField->text();
        QString age = ui->ageField->text();
        QString healthPlan = ui->healthPlanField->text();
        QString weight = ui->weightField->text();

        if (name.isEmpty() || age.isEmpty() || healthPlan.isEmpty() || weight.isEmpty()) {
            QMessageBox::warning(this, "Error", "Fill in all the fields!");
            return;
        }

        m_mainWindow->addPatient(Patient(name, age, healthPlan,
                                           QString::number(QRandomGenerator::global()->bounded(10000, 99999)), weight));

        QMessageBox::information(this, "Success", "Patient added!");

        ui->nameField->clear();
        ui->ageField->clear();
        ui->healthPlanField->clear();
        ui->weightField->clear();

    }
    else if (ui->editOption->isChecked()) {
        QString id = ui->idField->text();
        QString name = ui->nameField->text();
        QString age = ui->ageField->text();
        QString healthPlan = ui->healthPlanField->text();
        QString weight = ui->weightField->text();

        if (id.isEmpty()) {
            QMessageBox::warning(this, "Error", "Enter the patient ID");
            return;
        }

        bool found = false;
        for (size_t i = 0; i < m_mainWindow->patients().size(); i++) {
            if (m_mainWindow->patients().at(i)->id() == id) {
                if (!name.isEmpty()) m_mainWindow->patients().at(i)->setName(name);
                if (!age.isEmpty()) m_mainWindow->patients().at(i)->setAge(age);
                if (!healthPlan.isEmpty()) m_mainWindow->patients().at(i)->setHealthPlan(healthPlan);
                if (!weight.isEmpty()) m_mainWindow->patients().at(i)->setWeight(weight);

                found = true;
                break;
            }
        }

        if (found) {
            QMessageBox::information(this, "Success", "Patient updated!");

            ui->idField->clear();
            ui->nameField->clear();
            ui->ageField->clear();
            ui->healthPlanField->clear();
            ui->weightField->clear();

        } else {
            QMessageBox::warning(this, "Error", "Patient not found!");
        }
    }
}

void PatientsDialog::on_editOption_clicked()
{
    ui->idLabel->show();
    ui->idField->show();
    QMessageBox::information(this, "Notice",
                             "Enter the patient ID and only the fields you want to change");
}

void PatientsDialog::on_newOption_clicked()
{
    ui->idLabel->hide();
    ui->idField->hide();
}

void PatientsDialog::on_listButton_clicked()
{
    ui->fullList->clear();

    for (size_t i = 0; i < m_mainWindow->patients().size(); i++) {
            ui->fullList->addItem(m_mainWindow->patients().at(i)->info());
    }
}

void PatientsDialog::on_searchButton_clicked()
{
    QString name = ui->searchField->text();
    ui->searchResults->clear();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a name to search");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->patients().size(); i++) {
        if (m_mainWindow->patients().at(i)->name().contains(name, Qt::CaseInsensitive)) {
            ui->searchResults->addItem(m_mainWindow->patients().at(i)->info());
        }
    }
}

void PatientsDialog::on_removeButton_clicked()
{
    QString id = ui->removeIdField->text();

    if (id.isEmpty()) {
        QMessageBox::warning(this, "Error", "Enter the patient ID");
        return;
    }

    if (m_mainWindow->removePatient(id)) {
        QMessageBox::information(this, "Success", "Patient removed!");
        ui->removeIdField->clear();
    } else {
        QMessageBox::warning(this, "Error", "Patient not found!");
    }
}

void PatientsDialog::on_searchButton2_clicked()
{
    QString name = ui->searchField2->text();
    ui->searchResults2->clear();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a name to search");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->patients().size(); i++) {
        if (m_mainWindow->patients().at(i)->name().contains(name, Qt::CaseInsensitive)) {
            ui->searchResults2->addItem(m_mainWindow->patients().at(i)->info());
        }
    }
}

void PatientsDialog::on_buttonBox_rejected()
{
    this->close();
}

