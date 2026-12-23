#ifndef APPOINTMENTS_H
#define APPOINTMENTS_H

#include <QDialog>

class MainWindow;

namespace Ui {
class AppointmentsDialog;
}

class AppointmentsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit AppointmentsDialog(MainWindow* mainWindow, QWidget *parent = nullptr);
    ~AppointmentsDialog();

private slots:
    void on_newOption_clicked();

    void on_editOption_clicked();

    void on_buttonBox_accepted();

    void on_buttonBox_rejected();

    void on_listButton_clicked();

    void on_searchButton_clicked();

    void on_removeButton_clicked();

    void on_searchButton2_clicked();

    void on_personSearchButton_clicked();

private:
    Ui::AppointmentsDialog *ui;
    MainWindow* m_mainWindow;

};

class Appointment
{
protected:
    QString m_id, m_patientId, m_doctorId, m_dateTime, m_notes;

public:
    Appointment() {}
    Appointment(QString id, QString patientId, QString doctorId, QString dateTime, QString notes)
        : m_id(id), m_patientId(patientId), m_doctorId(doctorId),
        m_dateTime(dateTime), m_notes(notes) {}

    void setPatientId(QString patientId) {
        m_patientId = patientId;
    }

    void setDoctorId(QString doctorId) {
        m_doctorId = doctorId;
    }

    void setDateTime(QString dateTime) {
        m_dateTime = dateTime;
    }

    void setNotes(QString notes) {
        m_notes = notes;
    }

    QString id() {
        return m_id;
    }

    QString patientId() {
        return m_patientId;
    }

    QString doctorId() {
        return m_doctorId;
    }

    QString dateTime() {
        return m_dateTime;
    }

    QString notes() {
        return m_notes;
    }

    QString info() {
        return "\nID: " + m_id + "\nPatient ID: " + m_patientId + "\nDoctor ID: " + m_doctorId +
               "\nDate/Time: " + m_dateTime + "\nNotes: " + m_notes;
    }

    ~Appointment() {}
};

#endif // CONSULTA_H
