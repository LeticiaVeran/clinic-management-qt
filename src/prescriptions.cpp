#include "prescriptions.h"
#include "ui_prescriptions.h"
#include "prescription_preview.h"
#include "main_window.h"

#include <QMessageBox>

PrescriptionsDialog::PrescriptionsDialog(MainWindow* mainWindow, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PrescriptionsDialog)
    , m_mainWindow(mainWindow)

{
    ui->setupUi(this);

    ui->label_6->hide();
    ui->patientResults->hide();
    ui->patientSearchField->hide();
    ui->patientSearchButton->hide();

    ui->medicineResults->hide();
    ui->medicineSearchField->hide();
    ui->label_10->hide();
    ui->medicineSearchButton->hide();

    ui->doctorResults->hide();
    ui->doctorSearchField->hide();
    ui->label_11->hide();
    ui->doctorSearchButton->hide();

    ui->label_7->hide();

    ui->tabWidget->setTabText(0, "New Prescription");
    ui->tabWidget->setTabText(1, "Find IDs");

}

PrescriptionsDialog::~PrescriptionsDialog()
{
    delete ui;
}

void PrescriptionsDialog::on_patientSearchButton_clicked()
{
    QString name = ui->patientSearchField->text();
    ui->patientResults->clear();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a name to search");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->patients().size(); i++) {
        if (m_mainWindow->patients().at(i)->name().contains(name, Qt::CaseInsensitive)) {
            ui->patientResults->addItem(m_mainWindow->patients().at(i)->info());
        }
    }
}

void PrescriptionsDialog::on_medicineSearchButton_clicked()
{
    QString name = ui->medicineSearchField->text();
    ui->medicineResults->clear();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a name to search");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->medicines().size(); i++) {
        if (m_mainWindow->medicines().at(i)->name().contains(name, Qt::CaseInsensitive) ||
            m_mainWindow->medicines().at(i)->ingredient().contains(name, Qt::CaseInsensitive)) {
            ui->medicineResults->addItem(m_mainWindow->medicines().at(i)->info());
        }
    }
}

void PrescriptionsDialog::on_doctorSearchButton_clicked()
{
    ui->doctorResults->clear();

    QString name = ui->doctorSearchField->text();
    int index = -1;

    for (size_t i = 0; i < m_mainWindow->staff().size(); i++){
        if (m_mainWindow->staff().at(i) != nullptr &&
            m_mainWindow->staff().at(i)->name().contains(name,  Qt::CaseInsensitive)){
            ui->doctorResults->addItem(m_mainWindow->staff().at(i)->info());
            index = i;
        }
    }

    if (index < 0) {
        QMessageBox::information(this, "Notice", "Employee not found");
    }
}

void PrescriptionsDialog::on_patientOption_clicked()
{
    ui->label_6->show();
    ui->patientResults->show();
    ui->patientSearchField->show();
    ui->patientSearchButton->show();
    ui->label_7->show();

    ui->medicineResults->hide();
    ui->medicineSearchField->hide();
    ui->label_10->hide();
    ui->medicineSearchButton->hide();

    ui->doctorResults->hide();
    ui->doctorSearchField->hide();
    ui->label_11->hide();
    ui->doctorSearchButton->hide();
}

void PrescriptionsDialog::on_medicineOption_clicked()
{
    ui->label_6->hide();
    ui->patientResults->hide();
    ui->patientSearchField->hide();
    ui->patientSearchButton->hide();

    ui->medicineResults->show();
    ui->medicineSearchField->show();
    ui->label_10->show();
    ui->medicineSearchButton->show();
    ui->label_7->show();

    ui->doctorResults->hide();
    ui->doctorSearchField->hide();
    ui->label_11->hide();
    ui->doctorSearchButton->hide();
}

void PrescriptionsDialog::on_doctorOption_clicked()
{
    ui->label_6->hide();
    ui->patientResults->hide();
    ui->patientSearchField->hide();
    ui->patientSearchButton->hide();

    ui->medicineResults->hide();
    ui->medicineSearchField->hide();
    ui->label_10->hide();
    ui->medicineSearchButton->hide();

    ui->doctorResults->show();
    ui->doctorSearchField->show();
    ui->label_11->show();
    ui->doctorSearchButton->show();
    ui->label_7->show();
}

void PrescriptionsDialog::on_createButton_clicked()
{
    PrescriptionPreview *dialog = new PrescriptionPreview(m_mainWindow, m_mainWindow);

    m_mainWindow->setDoctorId(ui->doctorIdField->text());
    m_mainWindow->setPatientId(ui->patientIdField->text());
    m_mainWindow->setMedicineId(ui->medicineIdField->text());
    m_mainWindow->setNotes(ui->notesField->text());

    dialog->exec();

    delete dialog;

}

