QMAKE_PROJECT_DEPTH = 0
QT       += core gui
greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++20

win32-msvc {
    QMAKE_CXXFLAGS += /std:c++20
    LIBS += -lws2_32 -lsecur32
}

INCLUDEPATH += "D:/qt/vcpkg/installed/x64-windows/include"
LIBS += -L"D:/qt/vcpkg/installed/x64-windows/lib" -lpqxx -llibpq

SOURCES += \
    clientmanager.cpp \
    main.cpp

HEADERS += \
    clientmanager.h