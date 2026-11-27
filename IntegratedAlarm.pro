QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets serialport axcontainer printsupport

CONFIG += c++11

# The following define makes your compiler emit warnings if you use
# any Qt feature that has been marked deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    ADDataAcquisition.cpp \
    TestSelectionDialog.cpp \
    UserAdminDialog.cpp \
    circlelineedit.cpp \
    digitaliocontroller.cpp \
    laserwarning.cpp \
    main.cpp \
    mainwindow.cpp \
    pdfreportgenerator.cpp \
    radarboard.cpp \
    stm32modbusclient.cpp \
    text.cpp

HEADERS += \
    ADDataAcquisition.h \
    TestSelectionDialog.h \
    UserAdminDialog.h \
    bdaqctrl.h \
    circlelineedit.h \
    digitaliocontroller.h \
    laserwarning.h \
    mainwindow.h \
    pdfreportgenerator.h \
    radarboard.h \
    stm32modbusclient.h \
    text.h

FORMS += \
    UserAdminDialog.ui \
    mainwindow.ui \
    text.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    style.qrc
