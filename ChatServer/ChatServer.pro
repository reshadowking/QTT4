QT       += core gui network

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# 禁用Qt6以下的废弃API
DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000

SOURCES += \
    chatserver.cpp \
    main.cpp \
    mainwindow.cpp \
    serverworker.cpp

HEADERS += \
    chatserver.h \
    mainwindow.h \
    serverworker.h

FORMS += \
    mainwindow.ui

# 部署规则
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target
