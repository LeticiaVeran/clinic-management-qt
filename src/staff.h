#ifndef STAFF_H
#define STAFF_H

#include <QString>
#include <QDialog>

using namespace std;

class MainWindow;

class Employee
{
protected:
    QString m_role, m_name, m_salary, m_id;

public:
    Employee() {}
    Employee(QString name, QString salary, QString role, QString id)
        : m_role(role), m_name(name), m_salary(salary), m_id(id) {}

    void setName(QString name){
        m_name = name;
    }

    void setRole(QString name){
        m_role = name;
    }

    void setSalary(QString name){
        m_salary = name;
    }

    virtual void setLicense(QString) {}

    virtual void setSpecialty(QString) {}

    QString id(){
        return m_id;
    }

    QString name() {
        return m_name;
    }

    QString salary(){
        return m_salary;
    }

    QString role(){
        return m_role;
    }

    virtual QString license() { return QString(); }

    virtual QString specialty() { return QString(); }

    virtual QString info() {
        return "\nName: " + m_name + "\nSalary: " + m_salary + "\nRole: " + m_role + "\nID: " + m_id;
    }

    virtual ~Employee() {}
};

class Doctor : public Employee
{
private:
    QString m_license, m_specialty;

public:
    Doctor() {}
    Doctor(QString name, QString salary, QString role, QString id, QString license, QString specialty)
        : Employee(name, salary, role, id), m_license(license), m_specialty(specialty) {}

    void setLicense(QString name){
        m_license = name;
    }

    void setSpecialty(QString name){
        m_specialty = name;
    }

    QString license(){
        return m_license;
    }

    QString specialty(){
        return m_specialty;
    }

    QString info() {
        return "\nName: " + m_name + "\nSalary: " + m_salary + "\nRole: " + m_role +
               "\nID: " + m_id + "\nLicense (CRM): " + m_license + "\nSpecialty: " + m_specialty;
    }
};

namespace Ui {
class StaffDialog;
}

class StaffDialog : public QDialog
{
    Q_OBJECT

private:
    Ui::StaffDialog *ui;
    MainWindow* m_mainWindow;

public:
    explicit StaffDialog(MainWindow* mainWindow, QWidget *parent = nullptr);
    ~StaffDialog();

private slots:
    void on_buttonBox_accepted();
    void on_listButton_clicked();
    void on_newOption_pressed();
    void on_newOption_clicked();
    void on_otherOption_clicked();
    void on_doctorOption_clicked();
    void on_editOption_clicked();
    void on_buttonBox_rejected();
    void on_searchButton_clicked();
    void on_searchButton2_clicked();
    void on_removeButton_clicked();
    void on_tab_windowTitleChanged(const QString &title);
};

#endif // FUNCIONARIOS_H
