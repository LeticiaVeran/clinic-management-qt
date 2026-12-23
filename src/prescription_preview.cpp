#include "prescription_preview.h"
#include "ui_prescription_preview.h"
#include "main_window.h"

PrescriptionPreview::PrescriptionPreview(MainWindow* mainWindow, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::PrescriptionPreview)
    , m_mainWindow(mainWindow)
{
    ui->setupUi(this);

    loadPrescription();

}

PrescriptionPreview::~PrescriptionPreview()
{
    delete ui;
}

void PrescriptionPreview::on_refreshButton_clicked()
{
    loadPrescription();

}

void PrescriptionPreview::loadPrescription()
{
    if(m_mainWindow) {
        QString doctorName = m_mainWindow->selectedDoctorName();
        QString patientName = m_mainWindow->selectedPatientName();
        QString medicineInfo = m_mainWindow->selectedMedicineInfo();
        QString license = m_mainWindow->selectedDoctorLicense();
        QString notes = m_mainWindow->notes();

        ui->doctorName->setText(doctorName);
        ui->patientName->setText(patientName);
        ui->medicineInfo->setText(medicineInfo);
        ui->licenseField->setText(license);
        ui->notesField->setText(notes);

        this->update();
        qApp->processEvents();
    }
}
