#ifndef PRESCRIPTIONS_H
#define PRESCRIPTIONS_H

#include <QDialog>

class MainWindow;

namespace Ui {
class PrescriptionsDialog;
}

class PrescriptionsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit PrescriptionsDialog(MainWindow* mainWindow, QWidget *parent = nullptr);
    ~PrescriptionsDialog();

private slots:
    void on_patientSearchButton_clicked();

    void on_medicineSearchButton_clicked();

    void on_doctorSearchButton_clicked();

    void on_patientOption_clicked();

    void on_medicineOption_clicked();

    void on_doctorOption_clicked();

    void on_createButton_clicked();

private:
    Ui::PrescriptionsDialog *ui;
    MainWindow* m_mainWindow; // main window, owner of the data
};

#endif // RECEITA_H
