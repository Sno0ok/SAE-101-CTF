#include <iostream>
#include <vector>
#include <stack>
#include <random>
#include <algorithm>
#include "type.h"
#include "constantes.h"
#include "affichage.h"
#include "labyrinthe.h"
#include "jeux.h"

using namespace std ;
using std::vector;


int main() {
    unsigned nbLignes = 0;
    unsigned nbColonnes = 0;

    cout << "Entrez le nombre de lignes (minimum 5) : ";
    cin >> nbLignes;

    cout << "Entrez le nombre de colonnes (minimum 5) : ";
    cin >> nbColonnes;

    if (nbLignes < 5) nbLignes = 5;
    if (nbColonnes < 5) nbColonnes = 5;

    if (nbLignes % 2 == 0) {
        ++nbLignes;
        cout << "(Ajustement a " << nbLignes << " lignes pour un cadre regulier)\n";
    }
    if (nbColonnes % 2 == 0) {
        ++nbColonnes;
        cout << "(Ajustement a " << nbColonnes << " colonnes pour un cadre regulier)\n";
    }

    matrice2D mat;
    position joueur, drapeau;
    initMat(mat, nbLignes, nbColonnes, joueur, drapeau);    // une seule fois
    afficheMatrice2D(mat);
    unsigned nombrecoup = 0;


    while (joueur.abscisse != drapeau.abscisse || joueur.ordonnee != drapeau.ordonnee) {
        char deplacement = lireTouche();
        clearScreen();
        bougeJeton(mat, deplacement, joueur, nombrecoup);
        afficheMatrice2D(mat);
    }
    cout << "Gagné en " << nombrecoup << " coups !" << endl;

    return 0;
}