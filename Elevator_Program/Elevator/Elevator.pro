QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++11

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    Audio.cpp \
    Button.cpp \
    Display.cpp \
    ECS.cpp \
    Elevator.cpp \
    Passenger.cpp \
    Sensor.cpp \
    main.cpp \
    mainwindow.cpp

HEADERS += \
    Audio.h \
    Button.h \
    Display.h \
    ECS.h \
    Elevator.h \
    Passenger.h \
    Sensor.h \
    mainwindow.h

FORMS += \
    mainwindow.ui

TRANSLATIONS += \
    Elevator_en_US.ts
CONFIG += lrelease
CONFIG += embed_translations

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
