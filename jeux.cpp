#include <iostream>
#include <vector>
#include <stack>
#include <random>
#include <algorithm>
#include "type.h"
#include "constantes.h"
#include "jeux.h"
#include "labyrinthe.h"
#include "affichage.h"

#ifdef _WIN32
// ---------- Windows ----------
#include <conio.h>

char lireTouche() {
    return static_cast<char>(_getch());
}

#else
// ---------- Linux et Mac : ton code ----------
#include <termios.h>
#include <unistd.h>

char lireTouche() {
    char buf = 0;
    struct termios old_tio, new_tio;

    tcgetattr(STDIN_FILENO, &old_tio); // Sauvegarde des paramètres actuels
    new_tio = old_tio;
    new_tio.c_lflag &= ~(ICANON | ECHO); // Désactivation du mode canonique et de l'écho
    tcsetattr(STDIN_FILENO, TCSANOW, &new_tio); // Application des nouveaux paramètres

    read(STDIN_FILENO, &buf, 1); // Lecture d'un seul caractère

    tcsetattr(STDIN_FILENO, TCSANOW, &old_tio); // Restauration des paramètres initiaux
    return buf;
}

#endif

using namespace std ;

void initMat (matrice2D & mat, unsigned nbligne, unsigned nbColumn,
             position & positionJoueur, position & posDrapeau){
    // 1. Initialiser toute la grille avec des murs
    mat.assign(nbligne, ligne(nbColumn, MUR));

    // Moteur aléatoire standard
    random_device generateurMateriel;
    mt19937 moteurAleatoire(generateurMateriel());

    // Déplacements cardinaux (haut, bas, gauche, droite) de 2 cases
    const int deltaOrdonnee[4] = {-2, 2, 0, 0};
    const int deltaAbscisse[4] = {0, 0, -2, 2};

    // 2. Positions de l'entrée, de la sortie et du point de départ du creusage
    positionJoueur = {nbColumn - 2, 0};          // entrée sur le bord du haut
    posDrapeau     = {1, nbligne - 1};           // sortie sur le bord du bas
    position depart = {nbColumn - 2, 1};         // case impaire intérieure, juste sous le joueur
    mat[depart.ordonnee][depart.abscisse] = CHEMIN;

    stack<position> pile;
    pile.push(depart);                           // on creuse depuis depart, pas depuis le joueur

    // 3. Boucle principale de retour sur trace (Backtracking)
    while (!pile.empty()) {
        position actuelle = pile.top();
        vector<int> directions = {0, 1, 2, 3};
        shuffle(directions.begin(), directions.end(), moteurAleatoire);

        bool aAvance = false;

        for (int dir : directions) {
            int nouvelleOrdonnee = static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir];
            int nouvelleAbscisse = static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir];

            // Si la case à distance 2 est valide et n'a pas encore été visitée (est un mur)
            if (estValide(nouvelleOrdonnee, nouvelleAbscisse, nbligne, nbColumn) &&
                mat[nouvelleOrdonnee][nouvelleAbscisse] == MUR) {

                unsigned murOrdonnee = static_cast<unsigned>(static_cast<int>(actuelle.ordonnee) + deltaOrdonnee[dir] / 2);
                unsigned murAbscisse = static_cast<unsigned>(static_cast<int>(actuelle.abscisse) + deltaAbscisse[dir] / 2);

                // Abattre le mur intermédiaire
                mat[murOrdonnee][murAbscisse] = CHEMIN;

                // Ouvrir la nouvelle case
                position suivante = {
                    static_cast<unsigned>(nouvelleAbscisse),
                    static_cast<unsigned>(nouvelleOrdonnee)
                };
                mat[suivante.ordonnee][suivante.abscisse] = CHEMIN;

                pile.push(suivante);
                aAvance = true;
                break;
            }
        }

        // Si aucune direction n'est possible, on dépile
        if (!aAvance) {
            pile.pop();
        }
    }

    // 4. Placer le joueur en haut et la sortie en bas
    mat[positionJoueur.ordonnee][positionJoueur.abscisse] = kSymboleJoueur1;
    mat[posDrapeau.ordonnee][posDrapeau.abscisse]         = kSymboleArrivee;
}


void afficheMatrice2D(const matrice2D& mat) {
    for (unsigned j = 0; j < mat[0].size() + 2; ++j) cout << "-";
    cout << endl;

    for (const ligne& uneLigne : mat) {
        cout << "|";
        for (char cellule : uneLigne) {
            if (cellule == kSymboleJoueur1) couleur(kVert);
            else if (cellule == kSymboleArrivee) couleur(kRouge);
            else couleur(kCyan-10);
            cout << cellule;
            couleur(kReset);
        }
        cout << "|" << endl;
    }

    for (unsigned j = 0; j < mat[0].size() + 2; ++j) cout << "-";
    cout << endl;
}



void bougeJeton (matrice2D & mat, char deplacement, position & pos, unsigned & nbCoup){
    position nouvelle = pos;
    switch (deplacement) {
    case 'q': nouvelle.abscisse -= 1; break;
    case 'd': nouvelle.abscisse += 1; break;
    case 'z': nouvelle.ordonnee -= 1; break;
    case 's': nouvelle.ordonnee += 1; break;
    default:
        cout << "ERREUR Les touches pour se déplacer sont 'z' 'q' 's' 'd'" << endl;
        return;
    }

    // Hors de la grille (en unsigned, 0 - 1 devient un très grand nombre) ou mur : on ne bouge pas
    if (nouvelle.ordonnee >= mat.size() || nouvelle.abscisse >= mat[0].size()
        || mat[nouvelle.ordonnee][nouvelle.abscisse] == MUR) {
        return;
    }

    mat[pos.ordonnee][pos.abscisse] = CHEMIN;          // efface l'ancien X
    pos = nouvelle;
    mat[pos.ordonnee][pos.abscisse] = kSymboleJoueur1; // pose le X
    ++nbCoup;
}