#ifndef JEUX_H
#define JEUX_H

#include "type.h"

void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau);

char lireTouche();

void bougeJeton (matrice2D & mat, char deplacement, position & pos, unsigned & nbCoup);

void afficheMatrice2D(const matrice2D& mat);

#endif // JEUX_H
