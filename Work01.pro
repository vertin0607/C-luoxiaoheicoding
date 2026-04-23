QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

SOURCES += \
    catchgame.cpp \
    choose.cpp \
    code.cpp \
    gameselect.cpp \
    list.cpp \
    main.cpp \
    mainwindow.cpp \
    memorygame.cpp \
    mypushbutton.cpp \
    shop.cpp \
    starmanager.cpp \
    taskitem.cpp \
    textpushbutton.cpp

HEADERS += \
    catchgame.h \
    choose.h \
    code.h \
    gameselect.h \
    list.h \
    mainwindow.h \
    memorygame.h \
    mypushbutton.h \
    shop.h \
    starmanager.h \
    taskitem.h \
    textpushbutton.h

FORMS += \
    mainwindow.ui

# Default rules for deployment.
qnx: target.path = /tmp/$${TARGET}/bin
else: unix:!android: target.path = /opt/$${TARGET}/bin
!isEmpty(target.path): INSTALLS += target

RESOURCES += \
    res.qrc
