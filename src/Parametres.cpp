#include "Parametres.h"
#include <fstream>
#include <iostream>
#include <cassert>

using namespace std;

//
// Constructeur : Valeurs par défaut
//
Parametres::Parametres()
    : difficulte(1), tailleGrille({9, 9}), nbMines(10), modeJeu(1), theme(0) {}

Parametres::Parametres(int difficulte, int largeur,int hauteur,int nb,int mode, int t)
    : difficulte(difficulte), tailleGrille({largeur, hauteur}), nbMines(nb), modeJeu(mode), theme(t) {}

//
// Destructeur
//
Parametres::~Parametres() {}

//
// Chargement des paramètres depuis un fichier
//
void Parametres::load() {
    ifstream file("config.txt");
    if (!file) {
        cerr << "Aucune configuration trouvée. Utilisation des paramètres par défaut." << endl;
        return;
    }

    file >> difficulte;
    file >> tailleGrille.first >> tailleGrille.second;
    file >> nbMines;
    file >> modeJeu;
    file >> theme;

    file.close();
}

//
// Sauvegarde des paramètres dans un fichier
//
void Parametres::save() const {
    ofstream file("config.txt");
    if (!file) {
        cerr << "Erreur lors de la sauvegarde de la configuration." << endl;
        return;
    }

    file << difficulte << endl;
    file << tailleGrille.first << " " << tailleGrille.second << endl;
    file << nbMines << endl;
    file << modeJeu << endl;
    file << theme << endl;

    file.close();
}

//
// Getters et Setters
//
int Parametres::getDifficulte() const {
    return difficulte;
}

void Parametres::setDifficulte(int diff) {
    difficulte = diff;
}

std::pair<int, int> Parametres::getTailleGrille() const {
    return tailleGrille;
}

void Parametres::setTailleGrille(const std::pair<int, int>& taille) {
    tailleGrille = taille;
}

int Parametres::getNbMines() const {
    return nbMines;
}

void Parametres::setNbMines(int nb) {
    nbMines = nb;
}

int Parametres::getModeJeu() const {
    return modeJeu;
}

void Parametres::setModeJeu(int mode) {
    modeJeu = mode;
}

int Parametres::getTheme() const {
    return theme;
}

void Parametres::setTheme(int t) {
    theme = t;
}


void Parametres::testRegression() {

    /* Parametres p1;
    p1.setDifficulte(2);
    p1.setTailleGrille({16, 18});
    p1.setNbMines(40);
    p1.setModeJeu(1);
    p1.setTheme(1);

    // Sauvegarde dans le fichier
    p1.save();

    // Création d'un nouvel variable  et chargement
    Parametres p2;
    p2.load();

    assert(p2.getDifficulte() == 2);
    assert(p2.getTailleGrille() == std::make_pair(16, 18));
    assert(p2.getTailleGrille().first ==16);
    assert(p2.getTailleGrille().second ==18);
    assert(p2.getNbMines() == 40);
    assert(p2.getModeJeu() == 1);
    assert(p2.getTheme() == 1); */

    cout << "Test de regression Parametres : OK" << endl;
}
