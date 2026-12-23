#include "appointments.h"
#include "ui_appointments.h"
#include "main_window.h"
#include <QRandomGenerator>
#include <QMessageBox>
#include <QDateTime>

AppointmentsDialog::AppointmentsDialog(MainWindow* mainWindow, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::AppointmentsDialog)
    , m_mainWindow(mainWindow)
{
    ui->setupUi(this);

    ui->tabWidget->setTabText(0, "Add / Edit");
    ui->tabWidget->setTabText(1, "Search");
    ui->tabWidget->setTabText(2, "Find IDs");
    ui->tabWidget->setTabText(3, "Remove");

    ui->idLabel->hide();
    ui->idField->hide();
    ui->dateTimeEdit->setDisplayFormat("dd/MM/yyyy HH:mm");
    ui->dateTimeEdit->setDateTime(QDateTime::currentDateTime());
}

AppointmentsDialog::~AppointmentsDialog()
{
    delete ui;
}

void AppointmentsDialog::on_newOption_clicked()
{
    ui->idLabel->hide();
    ui->idField->hide();
}

void AppointmentsDialog::on_editOption_clicked()
{
    ui->idLabel->show();
    ui->idField->show();
    QMessageBox::information(this, "Notice", "Enter the appointment ID and the fields to change");
}

void AppointmentsDialog::on_buttonBox_accepted()
{
    if (!m_mainWindow) {
        QMessageBox::critical(this, "Error", "Main window not found!");
        return;
    }

    if (ui->newOption->isChecked()) {
        QString patientId = ui->patientIdField->text();
        QString doctorId = ui->doctorIdField->text();
        QString notes = ui->notesField->text();
        QString dateTime = ui->dateTimeEdit->dateTime().toString("dd/MM/yyyy HH:mm");

        if (patientId.isEmpty() || doctorId.isEmpty()) {
            QMessageBox::warning(this, "Error", "Enter the patient ID and the doctor ID!");
            return;
        }

        for (size_t i = 0; i < m_mainWindow->appointments().size(); ++i) {
            if (m_mainWindow->appointments()[i]->doctorId() == doctorId &&
                m_mainWindow->appointments()[i]->dateTime() == dateTime) {
                QMessageBox::warning(this, "Error", "This doctor already has an appointment at this time!");
                return;
            }
        }

        m_mainWindow->addAppointment(Appointment(
            QString::number(QRandomGenerator::global()->bounded(10000, 99999)),
            patientId,
            doctorId,
            dateTime,
            notes
            ));

        QMessageBox::information(this, "Success", "Appointment saved!");
        ui->patientIdField->clear();
        ui->doctorIdField->clear();
        ui->notesField->clear();
    }
    else if (ui->editOption->isChecked()) {
        QString id = ui->idField->text();
        QString patientId = ui->patientIdField->text();
        QString doctorId = ui->doctorIdField->text();
        QString notes = ui->notesField->text();
        QString dateTime = ui->dateTimeEdit->dateTime().toString("dd/MM/yyyy HH:mm");

        if (id.isEmpty()) {
            QMessageBox::warning(this, "Error", "Enter the appointment ID");
            return;
        }

        bool found = false;
        for (size_t i = 0; i < m_mainWindow->appointments().size(); i++) {
            if (m_mainWindow->appointments().at(i)->id() == id) {
                if (!patientId.isEmpty()) m_mainWindow->appointments().at(i)->setPatientId(patientId);
                if (!doctorId.isEmpty()) m_mainWindow->appointments().at(i)->setDoctorId(doctorId);
                if (!dateTime.isEmpty()) m_mainWindow->appointments().at(i)->setDateTime(dateTime);
                if (!notes.isEmpty()) m_mainWindow->appointments().at(i)->setNotes(notes);
                found = true;
                break;
            }
        }

        if (found) {
            QMessageBox::information(this, "Success", "Appointment updated!");
            ui->patientIdField->clear();
            ui->doctorIdField->clear();
            ui->notesField->clear();
            ui->idField->clear();
        } else {
            QMessageBox::warning(this, "Error", "Appointment not found!");
        }
    }
}

void AppointmentsDialog::on_listButton_clicked() // List all
{
    ui->fullList->clear();
    for (size_t i = 0; i < m_mainWindow->appointments().size(); i++) {
        ui->fullList->addItem(m_mainWindow->appointments().at(i)->info());
    }
}

void AppointmentsDialog::on_searchButton_clicked() // Search by term
{
    QString term = ui->searchField->text();
    ui->searchResults->clear();

    if (term.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a search term");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->appointments().size(); i++) {
        if (m_mainWindow->appointments().at(i)->patientId().contains(term) ||
            m_mainWindow->appointments().at(i)->doctorId().contains(term) ||
            m_mainWindow->appointments().at(i)->dateTime().contains(term)) {
            ui->searchResults->addItem(m_mainWindow->appointments().at(i)->info());
        }
    }
}

void AppointmentsDialog::on_removeButton_clicked() // Remove
{
    QString id = ui->removeIdField->text();

    if (id.isEmpty()) {
        QMessageBox::warning(this, "Error", "Enter the appointment ID");
        return;
    }

    if (m_mainWindow->removeAppointment(id)) {
        QMessageBox::information(this, "Success", "Appointment removed!");
        ui->removeIdField->clear();
    } else {
        QMessageBox::warning(this, "Error", "Appointment not found!");
    }
}

void AppointmentsDialog::on_searchButton2_clicked()
{
    QString date = ui->searchField2->text();
    ui->searchResults2->clear();

    if (date.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a date (dd/MM/yyyy)");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->appointments().size(); i++) {
        if (m_mainWindow->appointments().at(i)->patientId().contains(date) ||
            m_mainWindow->appointments().at(i)->doctorId().contains(date) ||
            m_mainWindow->appointments().at(i)->dateTime().contains(date)) {
            ui->searchResults2->addItem(m_mainWindow->appointments().at(i)->info());
        }
    }
}

void AppointmentsDialog::on_buttonBox_rejected()
{
    this->close();
}

void AppointmentsDialog::on_personSearchButton_clicked()
{
    ui->personResults->clear();

    QString searchedName = ui->personSearchField->text().trimmed();
    if (searchedName.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a name to search");
        return;
    }

    bool searchDoctors = ui->doctorOption->isChecked();
    bool searchPatients = ui->patientOption->isChecked();

    if (!searchDoctors && !searchPatients) {
        QMessageBox::warning(this, "Notice", "Select Doctor or Patient");
        return;
    }

    if (searchDoctors) {
        for (size_t i = 0; i < m_mainWindow->staff().size(); i++) {
            Employee* doctor = m_mainWindow->staff().at(i);
            if (doctor->name().contains(searchedName, Qt::CaseInsensitive)) {
                ui->personResults->addItem(doctor->info());
            }
        }
    }
    else {
        for (size_t i = 0; i < m_mainWindow->patients().size(); i++) {
            Patient* patient = m_mainWindow->patients().at(i);
            if (patient->name().contains(searchedName, Qt::CaseInsensitive)) {
                ui->personResults->addItem(patient->info());
            }
        }
    }
}

