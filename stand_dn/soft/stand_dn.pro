#-------------------------------------------------
#
# Project created by QtCreator 2017-03-22T14:21:53
#
#-------------------------------------------------

QT       += core gui
QT       += serialport
QT       += network

QT       += axcontainer
QT       += gui
#QT       += core5compat

 CONFIG   += qwt

 INCLUDEPATH += C:/Qwt-6.1.3/include
 DEPENDPATH += C:/Qwt-6.1.3/include
 win32:CONFIG(release, debug|release): LIBS += -LC:/Qwt-6.1.3/lib/ -lqwt
 else:win32:CONFIG(debug, debug|release): LIBS += -LC:/Qwt-6.1.3/lib/ -lqwtd
 else:unix: LIBS += -LC:/Qwt-6.1.3/lib/ -lqwt


greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = ikbo
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which as been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    src/connections/connection.cpp \
    src/connections/connectionComBU.cpp \
    src/connections/connectionComTechnology.cpp \
    src/connections/connectionComUSB.cpp \
    src/connections/connectionLanRS.cpp \
    src/data/dataDnPlot.cpp \
    src/data/dataDnReport.cpp \
    src/driver/driver.cpp \
    src/driver/kontur_1a813m.cpp \
    src/driver/kontur_1a813sv.cpp \
    src/driver/kontur_2a813m.cpp \
    src/driver/kontur_a813.cpp \
    src/driver/kontur_a813m.cpp \
    src/driver/kontur_a813sv.cpp \
    src/instrument/instrument.cpp \
    src/instrument/smb100a.cpp \
    src/instrument/zvl13.cpp \
    src/main.cpp \
    src/report/graph.cpp \
    src/report/reportDn.cpp \
    src/report/reportDnComplete.cpp \
    src/report/reportDnWithoutZeros.cpp \
    src/switch/waveguideSwitch.cpp \
    src/sys/settings.cpp \
    src/task/task.cpp \
    src/task/taskAdjustmentDN.cpp \
    src/task/taskControlDN.cpp \
    src/task/taskFindZeros.cpp \
    src/task/taskFindZerosAndSave.cpp \
    src/task/taskStandbyOnly.cpp \
    src/ui/dialog_driver.cpp \
    src/ui/dialog_host.cpp \
    src/ui/mainwindow.cpp

HEADERS  += \
    include/cfg/instruments.h \
    include/cfg/objects.h \
    include/cfg/reports.h \
    include/cfg/tasks.h \
    include/connections/connection.h \
    include/connections/connectionComBU.h \
    include/connections/connectionComTechnology.h \
    include/connections/connectionComUSB.h \
    include/connections/connectionLanRS.h \
    include/data/dataDnPlot.h \
    include/data/dataDnReport.h \
    include/driver/driver.h \
    include/driver/kontur_1a813m.h \
    include/driver/kontur_1a813sv.h \
    include/driver/kontur_2a813m.h \
    include/driver/kontur_a813.h \
    include/driver/kontur_a813m.h \
    include/driver/kontur_a813sv.h \
    include/instrument/instrument.h \
    include/instrument/smb100a.h \
    include/instrument/zvl13.h \
    include/report/graph.h \
    include/report/reportDn.h \
    include/report/reportDnComplete.h \
    include/report/reportDnWithoutZeros.h \
    include/switch/waveguideSwitch.h \
    include/sys/settings.h \
    include/task/task.h \
    include/task/taskAdjustmentDN.h \
    include/task/taskControlDN.h \
    include/task/taskFindZeros.h \
    include/task/taskFindZerosAndSave.h \
    include/task/taskStandbyOnly.h \
    include/ui/dialog_driver.h \
    include/ui/dialog_host.h \
    include/ui/mainwindow.h \

FORMS    += \
    src/ui/dialog_driver.ui \
    src/ui/dialog_host.ui \
    src/ui/mainwindow.ui
