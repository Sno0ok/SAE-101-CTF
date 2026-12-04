TEMPLATE = app
CONFIG += console c++17
CONFIG -= app_bundle
CONFIG -= qt

SOURCES += \
        affichage.cpp \
        jeux.cpp \
        labyrinthe.cpp \
        main.cpp

HEADERS += \
    affichage.h \
    constantes.h \
    jeux.h \
    labyrinthe.h \
    type.h
