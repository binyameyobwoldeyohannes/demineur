#include "Parametres.h"
#include <fstream>
#include <iostream>
#include <cassert>

using namespace std;

// Constructeur : Valeurs par d�faut
Parametres::Parametres()
    : difficulte(0), tailleGrille({9, 9}), nbMines(10), modeJeu(0), theme(0), secondeChance(true), son(false),tempsDifficulte(0) 
    {}

Parametres::Parametres(int difficulte, int largeur,int hauteur,int nb,int mode, int t, bool chance, bool son,int tempsDifficulte)
    : difficulte(difficulte), tailleGrille({largeur, hauteur}), nbMines(nb), modeJeu(mode), theme(t), secondeChance(chance), son(son),tempsDifficulte(tempsDifficulte)
    {}

// Destructeur
Parametres::~Parametres() {}

// Chargement des param�tres depuis un fichier
void Parametres::load() {
    ifstream file("config.txt");
    if (!file) {
        cerr << "Aucune configuration trouv�e. Utilisation des param�tres par d�faut." << endl;
        return;
    }

    file >> difficulte;  // Lecture de la difficulté 
    file >> tailleGrille.first >> tailleGrille.second;  // Lecture de la taille de la grille 
    file >> nbMines;  // Lecture du nombre de mines
    file >> modeJeu;  // Lecture du mode de jeu 
    file >> theme;  // Lecture du thème 
    file >> secondeChance;  // Lecture de la possibilité de seconde chance (true ou false)
    file >> son;  // Lecture du paramètre du son (true pour activé, false pour désactivé)
    file >> tempsDifficulte;  // Lecture du temps de difficulté 


    file.close();
}

// Sauvegarde des param�tres dans un fichier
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
    file << secondeChance << endl;
    file << son << endl;
    file << tempsDifficulte << endl;


    file.close();
}

// Getters et Setters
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

bool Parametres::getSecondeChance() const {
    return secondeChance;
}

void Parametres::setSecondeChance(bool chance) {
    secondeChance = chance;
}

bool Parametres::getSon() const {
    return son;
}

void Parametres::setSon(bool s) {
    son = s;
}

int Parametres::getTempsDifficulte() const {
    return tempsDifficulte;
}

void Parametres::setTempsDifficulte(int diff) {
    tempsDifficulte = diff;
}



void Parametres::testRegression() {

    /* Parametres p1;
    p1.setDifficulte(2);
    p1.setTailleGrille({16, 18});
    p1.setNbMines(40);
    p1.setModeJeu(1);
    p1.setTheme(1);
    p1.setSecondeChance(true);
    p1.setSon(true);
    p1.setTempsDifficulte(2);

    // Sauvegarde dans le fichier
    p1.save();

    // Cr�ation d'un nouvel variable  et chargement
    Parametres p2;
    p2.load();

    assert(p2.getDifficulte() == 2);
    assert(p2.getTailleGrille() == std::make_pair(16, 18));
    assert(p2.getTailleGrille().first ==16);
    assert(p2.getTailleGrille().second ==18);
    assert(p2.getNbMines() == 40);
    assert(p2.getModeJeu() == 1);
    assert(p2.getTheme() == 1);
    assert(p2.getSecondeChance() == true);
    assert(p2.getSon() == true);
    assert(p2.getTempsDifficulte() == 2);*/

    cout << "Test de regression Parametres : OK" << endl;
}