TARGET = clinic-management
QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

SOURCES += \
    appointments.cpp \
    developer.cpp \
    staff.cpp \
    prescription_preview.cpp \
    main.cpp \
    main_window.cpp \
    patients.cpp \
    prescriptions.cpp \
    medicines.cpp \
    about.cpp

HEADERS += \
    appointments.h \
    developer.h \
    staff.h \
    prescription_preview.h \
    main_window.h \
    patients.h \
    prescriptions.h \
    medicines.h \
    about.h

FORMS += \
    appointments.ui \
    developer.ui \
    staff.ui \
    prescription_preview.ui \
    main_window.ui \
    patients.ui \
    prescriptions.ui \
    medicines.ui \
    about.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
