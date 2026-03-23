#-------------------------------------------------
#
# Project created by QtCreator 2025-10-09 T 23:42:49
#
# Author : zhang guang fei
#
#-------------------------------------------------

QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

TARGET = Weather
TEMPLATE = app
CODECFORC = UTF-8

# The following define makes your compiler emit warnings if you use
# any feature of Qt which has been marked as deprecated (the exact warnings
# depend on your compiler). Please consult the documentation of the
# deprecated API in order to know how to port your code away from it.
DEFINES += QT_DEPRECATED_WARNINGS


SOURCES += \
        main.cpp \
        weather.cpp \
    weathertool.cpp

HEADERS += \
        WeatherTool.h \
        ui_weather.h \
        weather.h

FORMS += \
        weather.ui

RESOURCES += \
    data.qrc \
    icons/icons.qrc \
    images/images.qrc \
    weatherIcons/weatypeico.qrc

DISTFILES +=
