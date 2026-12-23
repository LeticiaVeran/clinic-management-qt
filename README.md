# Clinic Management System

A desktop application in C++ and Qt to manage the patients, staff, medicines and appointments of a medical clinic.

Project of the Programming 2 course, Computer Engineering, UFSC Araranguá.

![Main window](docs/main.png)

## Features

- **Patients:** add, edit, remove and search by name.
- **Staff and doctors:** add, edit, remove and list, with license number and specialty for doctors.
- **Medicines:** add, search and remove, with form, active ingredient and dosage.
- **Appointments:** schedule with doctor, patient, date and time, with automatic check of time conflicts, and search by date.
- **Prescriptions:** fill in a prescription from a template.
- **Storage:** everything is saved to a text file when the program closes and loaded when it opens.

| Staff | Finding IDs for an appointment |
|---|---|
| ![Staff](docs/staff.png) | ![Appointments](docs/app.png) |

## Build and run

You need Qt 6 (Widgets) and a C++17 compiler.

With Qt Creator: open `src/clinic-management.pro` and press Run.

On the command line:

```sh
cd src
qmake6 clinic-management.pro   # or qmake
make
./clinic-management
```

To start with sample data, copy `sample-data/clinic_data.txt` to the folder where you run the program. All the people in it are fictional.

## Structure

```
src/           source code, Qt Designer forms and project file
sample-data/   fictional data to try the program
docs/          screenshots
```

Each screen has a class with its `.h`, `.cpp` and `.ui` files. `main_window.cpp` is the main window: it owns the lists and reads and writes the data file.

## About this version

This is the English version of the project. It also fixes bugs found along the way, such as a crash when editing an employee that does not exist and dates that depended on the system language.
