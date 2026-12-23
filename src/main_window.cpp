#include "main_window.h"
#include "ui_main_window.h"
#include "staff.h"
#include "patients.h"
#include "medicines.h"
#include "prescriptions.h"
#include "about.h"
#include "developer.h"

#include <QFile>
#include <QTextStream>
#include <QMessageBox>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    ui->dateField->setDisplayFormat("dd/MM/yyyy"); // same format as the stored dates
    ui->dateField->setDateTime(QDateTime::currentDateTime());
    loadData("clinic_data.txt");
}

void MainWindow::on_actionStaff_triggered()
{
    StaffDialog *dialog = new StaffDialog(this, this);
    dialog->exec();
    delete dialog;
}

MainWindow::~MainWindow()
{
    delete ui;
    saveData("clinic_data.txt");
}

bool MainWindow::removeEmployee(QString id)
{
    for (size_t i = 0; i < m_staff.size(); i++) {
        if (m_staff[i] != nullptr && m_staff[i]->id() == id) {
            delete m_staff[i];
            m_staff.erase(m_staff.begin() + i);
            return true;
        }
    }
    return false;
}

bool MainWindow::removePatient(QString id)
{
    for (size_t i = 0; i < m_patients.size(); i++) {
        if (m_patients[i] != nullptr && m_patients[i]->id() == id) {
            delete m_patients[i];
            m_patients.erase(m_patients.begin() + i);
            return true;
        }
    }
    return false;
}

void MainWindow::on_actionPatients_triggered()
{
    PatientsDialog *dialog = new PatientsDialog(this, this);
    dialog->exec();
    delete dialog;
}

bool MainWindow::saveData(QString filename) {
    QFile file(filename);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Could not open the file for writing!");
        return false;
    }

    QTextStream out(&file);

    // Staff
    out << "[STAFF]\n";
    for (size_t i = 0; i < m_staff.size(); i++) {
        Employee* index = m_staff[i];
        if (index) {
            out << "TYPE:" << index->role() << "\n";
            out << "ID:" << index->id() << "\n";
            out << "NAME:" << index->name() << "\n";
            out << "SALARY:" << index->salary() << "\n";
            out << "ROLE:" << index->role() << "\n";

            if (index->role() == "Doctor") {
                out << "LICENSE:" << index->license() << "\n";
                out << "SPECIALTY:" << index->specialty() << "\n";
            }
            out << "---\n";
        }
    }

    // Patients
    out << "[PATIENTS]\n";
    for (size_t i = 0; i < m_patients.size(); i++) {
        Patient* patient = m_patients[i];
        if (patient) {
            out << "ID:" << patient->id() << "\n";
            out << "NAME:" << patient->name() << "\n";
            out << "AGE:" << patient->age() << "\n";
            out << "HEALTH_PLAN:" << patient->healthPlan() << "\n";
            out << "WEIGHT:" << patient->weight() << "\n";
            out << "---\n";
        }
    }

    // Medicines
    out << "[MEDICINES]\n";
    for (size_t i = 0; i < m_medicines.size(); i++) {
        Medicine* medicine = m_medicines[i];
        if (medicine) {
            out << "ID:" << medicine->id() << "\n";
            out << "NAME:" << medicine->name() << "\n";
            out << "FORM:" << medicine->form() << "\n";
            out << "ACTIVE_INGREDIENT:" << medicine->ingredient() << "\n";
            out << "DOSAGE:" << medicine->dosage() << "\n";
            out << "---\n";
        }
    }

    // Appointments
    out << "[APPOINTMENTS]\n";
    for (size_t i = 0; i < m_appointments.size(); i++) {
        Appointment* appointment = m_appointments[i];
        if (appointment) {
            out << "ID:" << appointment->id() << "\n";
            out << "PATIENT_ID:" << appointment->patientId() << "\n";
            out << "DOCTOR_ID:" << appointment->doctorId() << "\n";
            out << "DATE_TIME:" << appointment->dateTime() << "\n";
            out << "NOTES:" << appointment->notes() << "\n";
            out << "---\n";
        }
    }

    file.close();
    return true;
}

bool MainWindow::loadData(QString filename) {
    QFile file(filename);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Notice", "File not found. A new one will be created on exit.");
        return false;
    }

    // Drop the current data
    for (size_t i = 0; i < m_staff.size(); i++) {
        delete m_staff[i];
    }
    for (size_t i = 0; i < m_patients.size(); i++) {
        delete m_patients[i];
    }
    for (size_t i = 0; i < m_medicines.size(); i++) {
        delete m_medicines[i];
    }
    for (size_t i = 0; i < m_appointments.size(); i++) {
        delete m_appointments[i];
    }
    m_staff.clear();
    m_patients.clear();
    m_medicines.clear();
    m_appointments.clear();

    QTextStream in(&file);
    QString currentSection;
    QString line;
    QString type, id, name, salary, role, license, specialty, age, healthPlan, weight;
    QString form, ingredient, dosage;
    QString patientId, doctorId, dateTime, notes;

    while (!in.atEnd()) {
        line = in.readLine().trimmed();

        if (line.isEmpty()) continue;

        if (line == "[STAFF]") {
            currentSection = "STAFF";
            continue;
        }
        else if (line == "[PATIENTS]") {
            currentSection = "PATIENTS";
            continue;
        }
        else if (line == "[MEDICINES]") {
            currentSection = "MEDICINES";
            continue;
        }
        else if (line == "[APPOINTMENTS]") {
            currentSection = "APPOINTMENTS";
            continue;
        }
        else if (line.startsWith("TYPE:")) {
            type = line.mid(5);
        }
        else if (line.startsWith("ID:")) {
            id = line.mid(3);
        }
        else if (line.startsWith("NAME:")) {
            name = line.mid(5);
        }
        else if (line.startsWith("SALARY:")) {
            salary = line.mid(7);
        }
        else if (line.startsWith("ROLE:")) {
            role = line.mid(5);
        }
        else if (line.startsWith("LICENSE:")) {
            license = line.mid(8);
        }
        else if (line.startsWith("SPECIALTY:")) {
            specialty = line.mid(10);
        }
        else if (line.startsWith("AGE:")) {
            age = line.mid(4);
        }
        else if (line.startsWith("HEALTH_PLAN:")) {
            healthPlan = line.mid(12);
        }
        else if (line.startsWith("WEIGHT:")) {
            weight = line.mid(7);
        }
        else if (line.startsWith("FORM:")) {
            form = line.mid(5);
        }
        else if (line.startsWith("ACTIVE_INGREDIENT:")) {
            ingredient = line.mid(18);
        }
        else if (line.startsWith("DOSAGE:")) {
            dosage = line.mid(7);
        }
        else if (line.startsWith("PATIENT_ID:")) {
            patientId = line.mid(11);
        }
        else if (line.startsWith("DOCTOR_ID:")) {
            doctorId = line.mid(10);
        }
        else if (line.startsWith("DATE_TIME:")) {
            dateTime = line.mid(10);
        }
        else if (line.startsWith("NOTES:")) {
            notes = line.mid(6);
        }
        else if (line == "---") {
            if (currentSection == "STAFF") {
                if (type == "Doctor") {
                    m_staff.push_back(new Doctor(name, salary, role, id, license, specialty));
                } else {
                    m_staff.push_back(new Employee(name, salary, role, id));
                }
                type = id = name = salary = role = license = specialty = "";
            }
            else if (currentSection == "PATIENTS") {
                m_patients.push_back(new Patient(name, age, healthPlan, id, weight));
                id = name = age = healthPlan = weight = "";
            }
            else if (currentSection == "MEDICINES") {
                m_medicines.push_back(new Medicine(name, form, ingredient, dosage, id));
                id = name = form = ingredient = dosage = "";
            }
            else if (currentSection == "APPOINTMENTS") {
                m_appointments.push_back(new Appointment(id, patientId, doctorId, dateTime, notes));
                id = patientId = doctorId = dateTime = notes = "";
            }
        }
    }

    file.close();
    return true;
}

void MainWindow::on_actionMedicines_triggered()
{
    MedicinesDialog *dialog = new MedicinesDialog(this, this);
    dialog->exec();
    delete dialog;
}

bool MainWindow::removeMedicine(QString id)
{
    for (size_t i = 0; i < m_medicines.size(); i++) {
        if (m_medicines[i] != nullptr && m_medicines[i]->id() == id) {
            delete m_medicines[i];
            m_medicines.erase(m_medicines.begin() + i);
            return true;
        }
    }
    return false;
}

void MainWindow::on_actionPrescriptions_triggered()
{
    PrescriptionsDialog *dialog = new PrescriptionsDialog(this, this);
    dialog->exec();
    delete dialog;
}

QString MainWindow::selectedPatientName() {
    for(size_t i = 0; i < m_patients.size(); ++i) {
        if(m_patients[i] != nullptr && m_patients[i]->id() == m_patientId) {
            return m_patients[i]->name();
        }
    }
    return "Not found";
}

QString MainWindow::selectedMedicineInfo() {
    for(size_t i = 0; i < m_medicines.size(); ++i) {
        if(m_medicines[i] != nullptr && m_medicines[i]->id() == m_medicineId) {
            return m_medicines[i]->infoWithoutId();
        }
    }
    return "Not found";
}

QString MainWindow::selectedDoctorName() {
    for(size_t i = 0; i < m_staff.size(); ++i) {
        Employee* index = m_staff[i];
        if(index->id() == m_doctorId) {
            return index->name();
        }
    }
    return "Not found";
}

QString MainWindow::selectedDoctorLicense() {
    for(size_t i = 0; i < m_staff.size(); ++i) {
        Employee* index = m_staff[i];
        if(index->id() == m_doctorId) {
            return index->license();
        }
    }
    return "Not found";
}

void MainWindow::on_actionAppointments_triggered()
{
    AppointmentsDialog *dialog = new AppointmentsDialog(this, this);
    dialog->exec();
    delete dialog;
}

void MainWindow::on_refreshButton_clicked()
{
    ui->appointmentList->clear();

    QString searchedDate = ui->dateField->text().trimmed();
    if (searchedDate.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a date (dd/MM/yyyy)");
        return;
    }

    bool found = false;

    for (size_t i = 0; i < m_appointments.size(); i++) {
        Appointment* appointment = m_appointments[i];
        if (appointment->dateTime().left(10) == searchedDate) {
            QString doctorName = "Not found";

            for (size_t j = 0; j < m_staff.size(); j++) {
                if (m_staff[j]->id() == appointment->doctorId()) {
                    doctorName = m_staff[j]->name();
                    break;
                }
            }

            QString patientName = "Not found";
            for (size_t k = 0; k < m_patients.size(); k++) {
                if (m_patients[k]->id() == appointment->patientId()) {
                    patientName = m_patients[k]->name();
                    break;
                }
            }

            QString info = "Appointment ID: " + appointment->id() + "\n" +
                           "Date/Time: " + appointment->dateTime() + "\n" +
                           "Doctor: " + doctorName;

            info += "\nPatient: " + patientName + "\n" +
                    "Notes: " + appointment->notes() + "\n" +
                    "--------------------------";

            ui->appointmentList->addItem(info);
            found = true;
        }
    }

    if (!found) {
        QMessageBox::information(this, "Information", "No appointments on " + searchedDate);
    }
}

void MainWindow::on_actionAbout_triggered()
{
    AboutDialog *dialog = new AboutDialog(this);
    dialog->exec();
    delete dialog;
}

void MainWindow::on_actionDeveloper_triggered()
{
    DeveloperDialog *dialog = new DeveloperDialog(this);
    dialog->exec();
    delete dialog;
}

