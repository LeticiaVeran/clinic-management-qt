#include "medicines.h"
#include "ui_medicines.h"
#include "main_window.h"
#include <QRandomGenerator>
#include <QMessageBox>

MedicinesDialog::MedicinesDialog(MainWindow* mainWindow, QWidget *parent)
    : QDialog(parent)
    , ui(new Ui::MedicinesDialog)
    , m_mainWindow(mainWindow)
{
    ui->setupUi(this);

    ui->tabWidget->setTabText(0, "Add / Edit");
    ui->tabWidget->setTabText(1, "Search");
    ui->tabWidget->setTabText(2, "Remove");

    ui->idLabel->hide();
    ui->idField->hide();
}

MedicinesDialog::~MedicinesDialog()
{
    delete ui;
}

void MedicinesDialog::on_buttonBox_accepted()
{
    if (!m_mainWindow) {
        QMessageBox::critical(this, "Error", "Main window not found!");
        return;
    }

    if (ui->newOption->isChecked()) {
        QString name = ui->nameField->text();
        QString form = ui->formField->text();
        QString ingredient = ui->ingredientField->text();
        QString dosage = ui->dosageField->text();

        if (name.isEmpty() || form.isEmpty() || ingredient.isEmpty() || dosage.isEmpty()) {
            QMessageBox::warning(this, "Error", "Fill in all the fields!");
            return;
        }

        m_mainWindow->addMedicine(Medicine(name, form, ingredient, dosage, QString::number(QRandomGenerator::global()->bounded(10000, 99999))));

        QMessageBox::information(this, "Success", "Medicine added!");

        ui->nameField->clear();
        ui->formField->clear();
        ui->ingredientField->clear();
        ui->dosageField->clear();
    }
    else if (ui->editOption->isChecked()) {
        QString name = ui->nameField->text();
        QString form = ui->formField->text();
        QString ingredient = ui->ingredientField->text();
        QString dosage = ui->dosageField->text();
        QString id = ui->idField->text();

        if (id.isEmpty()) {
            QMessageBox::warning(this, "Error", "Enter the medicine ID");
            return;
        }

        bool found = false;
        for (size_t i = 0; i < m_mainWindow->medicines().size(); i++) {
            if (m_mainWindow->medicines().at(i)->id() == id) {
                if (!name.isEmpty()) m_mainWindow->medicines().at(i)->setName(name);
                if (!form.isEmpty()) m_mainWindow->medicines().at(i)->setForm(form);
                if (!ingredient.isEmpty()) m_mainWindow->medicines().at(i)->setIngredient(ingredient);
                if (!dosage.isEmpty()) m_mainWindow->medicines().at(i)->setDosage(dosage);

                found = true;
                break;
            }
        }

        if (found) {
            QMessageBox::information(this, "Success", "Medicine updated!");
            ui->nameField->clear();
            ui->formField->clear();
            ui->ingredientField->clear();
            ui->dosageField->clear();
        } else {
            QMessageBox::warning(this, "Error", "Medicine not found!");
        }
    }
}

void MedicinesDialog::on_editOption_clicked()
{
    ui->idLabel->show();
    ui->idField->show();

    QMessageBox::information(this, "Notice",
                             "Enter the medicine ID and only the fields you want to change");
}

void MedicinesDialog::on_newOption_clicked()
{
    ui->idLabel->hide();
    ui->idField->hide();
}

void MedicinesDialog::on_listButton_clicked()
{
    ui->fullList->clear();
    for (size_t i = 0; i < m_mainWindow->medicines().size(); i++) {
        ui->fullList->addItem(m_mainWindow->medicines().at(i)->info());
    }
}

void MedicinesDialog::on_searchButton_clicked()
{
    QString name = ui->searchField->text();
    ui->searchResults->clear();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a name to search");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->medicines().size(); i++) {
        if (m_mainWindow->medicines().at(i)->name().contains(name, Qt::CaseInsensitive) ||
            m_mainWindow->medicines().at(i)->ingredient().contains(name, Qt::CaseInsensitive)) {
            ui->searchResults->addItem(m_mainWindow->medicines().at(i)->info());
        }
    }
}

void MedicinesDialog::on_removeButton_clicked()
{
    QString id = ui->removeIdField->text();

    if (id.isEmpty()) {
        QMessageBox::warning(this, "Error", "Enter the medicine ID");
        return;
    }

    if (m_mainWindow->removeMedicine(id)) {
        QMessageBox::information(this, "Success", "Medicine removed!");
        ui->removeIdField->clear();
    } else {
        QMessageBox::warning(this, "Error", "Medicine not found!");
    }
}

void MedicinesDialog::on_searchButton2_clicked()
{
    QString name = ui->searchField2->text();
    ui->searchResults2->clear();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Notice", "Enter a name to search");
        return;
    }

    for (size_t i = 0; i < m_mainWindow->medicines().size(); i++) {
        if (m_mainWindow->medicines().at(i)->name().contains(name, Qt::CaseInsensitive) ||
            m_mainWindow->medicines().at(i)->ingredient().contains(name, Qt::CaseInsensitive))  {
            ui->searchResults2->addItem(m_mainWindow->medicines().at(i)->info());
        }
    }
}

void MedicinesDialog::on_buttonBox_rejected()
{
    this->close();
}
