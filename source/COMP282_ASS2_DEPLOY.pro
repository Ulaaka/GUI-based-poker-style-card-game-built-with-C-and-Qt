
QT       += core gui

greaterThan(QT_MAJOR_VERSION, 4): QT += widgets

CONFIG += c++17

# You can make your code fail to compile if it uses deprecated APIs.
# In order to do so, uncomment the following line.
#DEFINES += QT_DISABLE_DEPRECATED_BEFORE=0x060000    # disables all the APIs deprecated before Qt 6.0.0

# Input
SOURCES += \
    FlipLabel.cpp \
    finishdialog.cpp \
    main.cpp \
    mainwindow.cpp \
    secdialog.cpp \
    Card.cpp \
    Deck.cpp \
    Hand.cpp \
    Player.cpp \
    Game.cpp

HEADERS += \
    FlipLabel.h \
    finishdialog.h \
    mainwindow.h \
    secdialog.h \
    Card.h \
    Deck.h \
    Hand.h \
    Player.h \
    Game.h

FORMS += \
    finishdialog.ui \
    mainwindow.ui \
    secdialog.ui

# Copy images folder to build directory
copydata.commands = $(COPY_DIR) $$PWD/images $$OUT_PWD
first.depends = $(first) copydata
export(first.depends)
export(copydata.commands)

