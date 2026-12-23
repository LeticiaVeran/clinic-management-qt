#ifndef MAIN_WINDOW_H
#define MAIN_WINDOW_H

#include <QMainWindow>
#include <vector>
#include "staff.h"
#include "patients.h"
#include "medicines.h"
#include "appointments.h"
#include <QDate>

using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

private:
    Ui::MainWindow *ui;
    vector<Employee*> m_staff;
    vector<Patient*> m_patients;
    vector<Medicine*> m_medicines;
    vector<Appointment*> m_appointments;

    QString m_patientId, m_medicineId, m_doctorId, m_notes;

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    // Appointments
    vector<Appointment*> appointments() {
        return m_appointments;
    }

    void addAppointment(Appointment appointment) {
        m_appointments.push_back(new Appointment(appointment));
    }

    bool removeAppointment(QString id) {
        for (size_t i = 0; i < m_appointments.size(); ++i) {
            if (m_appointments[i]->id() == id) {
                delete m_appointments[i];
                m_appointments.erase(m_appointments.begin() + i);
                return true;
            }
        }
        return false;
    }

    QString appointmentInfo(QString id) {
        for (size_t i = 0; i < m_appointments.size(); ++i) {
            if (m_appointments[i]->id() == id) {
                return m_appointments[i]->info();
            }
        }
        return "Appointment not found";
    }

    bool hasConflict(QString doctorId, QString dateTime) {
        for (size_t i = 0; i < m_appointments.size(); ++i) {
            if (m_appointments[i]->doctorId() == doctorId &&
                m_appointments[i]->dateTime() == dateTime) {
                return true;
            }
        }
        return false;
    }

    // IDs chosen in the prescriptions dialog

    void setPatientId(QString id){
        m_patientId = id;
    }

    void setNotes(QString id){
        m_notes = id;
    }

    void setMedicineId(QString id){
        m_medicineId = id;
    }

    void setDoctorId(QString id){
        m_doctorId = id;
    }

    QString patientId(){
        return m_patientId;
    }

    QString medicineId(){
        return m_medicineId;
    }

    QString doctorId(){
        return m_doctorId;
    }

    QString notes(){
        return m_notes;
    }

    // Staff
    vector<Employee*> staff() {
        return m_staff;
    }

    void addEmployee(Employee employee) {
        m_staff.push_back(new Employee(employee));
    }

    void addDoctor(Doctor employee) {
        m_staff.push_back(new Doctor(employee));
    }

    bool removeEmployee(QString id);

    // Patients
    vector<Patient*> patients() {
        return m_patients;
    }

    void addPatient(Patient patient) {
        m_patients.push_back(new Patient(patient));
    }

    bool removePatient(QString id);

    // Medicines
    vector<Medicine*> medicines() {
        return m_medicines;
    }

    void addMedicine(Medicine medicine) {
        m_medicines.push_back(new Medicine(medicine));
    }

    bool removeMedicine(QString name);

    // Data file
    bool saveData(QString filename);
    bool loadData(QString filename);

    // Data of the chosen IDs
    QString selectedDoctorName();
    QString selectedPatientName();
    QString selectedMedicineInfo();
    QString selectedDoctorLicense();

private slots:
    void on_actionStaff_triggered();
    void on_actionPatients_triggered();
    void on_actionMedicines_triggered();
    void on_actionPrescriptions_triggered();
    void on_actionAppointments_triggered();
    void on_refreshButton_clicked();
    void on_actionAbout_triggered();
    void on_actionDeveloper_triggered();
};

#endif // MENU_H
