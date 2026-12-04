#include <iostream>
#include "type.h"
#include "constantes.h"
#include "affichage.h"

using namespace std ;

void couleur (const unsigned & coul) {
    cout << "\033[" << coul <<"m";
}

void clearScreen() {
    cout << "\033[H\033[2J";
}