#ifndef MEDICINES_H
#define MEDICINES_H

#include <QDialog>
#include <QRandomGenerator>

class MainWindow;

namespace Ui {
class MedicinesDialog;
}

class MedicinesDialog : public QDialog
{
    Q_OBJECT

public:
    explicit MedicinesDialog(MainWindow* mainWindow, QWidget *parent = nullptr);
    ~MedicinesDialog();

private slots:
    void on_buttonBox_accepted();
    void on_buttonBox_rejected();
    void on_editOption_clicked();
    void on_newOption_clicked();
    void on_listButton_clicked();
    void on_searchButton_clicked();
    void on_removeButton_clicked();
    void on_searchButton2_clicked();

private:
    Ui::MedicinesDialog *ui;
    MainWindow* m_mainWindow; // main window, owner of the data

};

class Medicine
{
protected:
    QString m_name;
    QString m_form;
    QString m_ingredient;
    QString m_dosage;
    QString m_id;

public:
    Medicine() {}
    Medicine(QString name, QString form, QString ingredient, QString dosage, QString id)
        : m_name(name), m_form(form),
        m_ingredient(ingredient), m_dosage(dosage), m_id(id){}

    void setName(QString name) {
        m_name = name;
    }

    void setForm(QString form) {
        m_form = form;
    }

    void setIngredient(QString ingredient) {
        m_ingredient = ingredient;
    }

    void setDosage(QString dosage) {
        m_dosage = dosage;
    }

    QString name() {
        return m_name;
    }

    QString form() {
        return m_form;
    }

    QString ingredient() {
        return m_ingredient;
    }

    QString dosage() {
        return m_dosage;
    }

    QString id(){
        return m_id;
    }

    QString info() {
        return "\nName: " + m_name +
               "\nForm: " + m_form +
               "\nActive ingredient: " + m_ingredient +
               "\nDosage: " + m_dosage +
               "\nID: " + m_id;
    }

    QString infoWithoutId() {
        return "\nName: " + m_name +
               "\nForm: " + m_form +
               "\nActive ingredient: " + m_ingredient +
               "\nDosage: " + m_dosage;
    }

    ~Medicine() {}
};

#endif // REMEDIO_H
