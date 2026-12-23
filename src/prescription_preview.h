#ifndef PRESCRIPTION_PREVIEW_H
#define PRESCRIPTION_PREVIEW_H

#include <QDialog>

class MainWindow;

namespace Ui {
class PrescriptionPreview;
}

class PrescriptionPreview : public QDialog
{
    Q_OBJECT

public:
    explicit PrescriptionPreview(MainWindow* mainWindow, QWidget *parent = nullptr);
    ~PrescriptionPreview();

    void loadPrescription();

private slots:
    void on_refreshButton_clicked();

private:
    Ui::PrescriptionPreview *ui;
    MainWindow* m_mainWindow; // main window, owner of the data

};

#endif // GERARREC_H
