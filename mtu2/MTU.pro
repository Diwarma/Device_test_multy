#-------------------------------------------------
#
# Project created by QtCreator 2019-10-31T17:14:04
#
#-------------------------------------------------

QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

# CONFIG += c++11

TARGET = MTU
TEMPLATE = app

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS

# You can also make your code fail to compile if you use deprecated APIs.
# In order to do so, uncomment the following line.
# You can also select to disable deprecated APIs only up to a certain version of Qt.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0


SOURCES += \
        main.cpp \
        dialog.cpp \
    initialization.cpp \
    includer.cpp

HEADERS += \
        dialog.h \
    initialization.h \
    includer.h

FORMS += \
        dialog.ui \
    initialization.ui

RESOURCES += \
    mtu_1.qrc





win32:CONFIG(release, debug|release): LIBS += -L$$PWD/Utils/lib_rtl2/build/Utilities/DRTL3/release/ -ldrtl3
else:win32:CONFIG(debug, debug|release): LIBS += -L$$PWD/Utils/lib_rtl2/build/Utilities/DRTL3/debug/ -ldrtl3

INCLUDEPATH += $$PWD/Utils/lib_rtl2/rtl2/include/
DEPENDPATH += $$PWD/Utils/lib_rtl2/rtl2/include/
