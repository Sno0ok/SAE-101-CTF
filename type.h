#ifndef TYPE_H
#define TYPE_H
#include <vector>

using namespace std ;

typedef vector <char> ligne; // un type représentant une ligne de la grille
typedef vector <ligne> matrice2D; // un type représentant la grille
struct position {
    unsigned abscisse;
    unsigned ordonnee;
}; // un type représentant une coordonnée dans la grille

#endif // TYPE_H
