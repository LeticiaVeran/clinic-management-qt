#ifndef PATIENTS_H
#define PATIENTS_H

#include <QDialog>

class MainWindow;

namespace Ui {
class PatientsDialog;
}

class PatientsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PatientsDialog(MainWindow* mainWindow, QWidget *parent = nullptr);
    ~PatientsDialog();

private slots:
    void on_editOption_clicked();

    void on_newOption_clicked();

    void on_buttonBox_accepted();

    void on_listButton_clicked();

    void on_searchButton_clicked();

    void on_removeButton_clicked();

    void on_searchButton2_clicked();

    void on_buttonBox_rejected();

private:
    Ui::PatientsDialog *ui;
    MainWindow* m_mainWindow; // main window, owner of the data

};

class Patient
{
protected:
    QString m_healthPlan, m_name, m_age, m_id, m_weight;

public:
    Patient() {}
    Patient(QString name, QString age, QString healthPlan, QString id, QString weight)
        : m_healthPlan(healthPlan), m_name(name), m_age(age), m_id(id), m_weight(weight) {}

    void setWeight(QString name) {
        m_weight = name;
    }

    void setName(QString name) {
        m_name = name;
    }

    void setAge(QString age) {
        m_age = age;
    }

    void setHealthPlan(QString healthPlan) {
        m_healthPlan = healthPlan;
    }

    QString age() {
        return m_age;
    }

    QString healthPlan() {
        return m_healthPlan;
    }

    QString weight() {
        return m_weight;
    }

    QString id() {
        return m_id;
    }

    QString name() {
        return m_name;
    }

    QString info() {
        return "\nName: " + m_name + "\nAge: " + m_age + "\nWeight: " + m_weight + "\nHealth plan: " + m_healthPlan + "\nID: " + m_id;
    }

    ~Patient() {}
};

#endif // PACIENTE_H

