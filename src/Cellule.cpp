#include "Cellule.h"
#include <iostream>
#include <cassert>

using namespace std;

// Constructeur par défaut : initialise une cellule sans mine
Cellule::Cellule() : estMine(false), devoilee(false), drapeau(false), adjacentMines(0) {}

// Constructeur avec paramètre : permet de définir si la cellule contient une mine
Cellule::Cellule(bool estMine) : estMine(estMine), devoilee(false), drapeau(false), adjacentMines(0) {}

// Destructeur (pas nécessaire ici mais inclus pour bonne pratique)
Cellule::~Cellule() {}

// Vérifie si la cellule est révélée
bool Cellule::estDevoilee() const {
    return devoilee;
}

// Vérifie si un drapeau est posé sur la cellule
bool Cellule::aDrapeau() const {
    return drapeau;
}

// Vérifie si la cellule contient une mine
bool Cellule::contientMine() const {
    return estMine;
}

// Obtient le nombre de mines adjacentes
int Cellule::getAdjacentMines() const {
    return adjacentMines;
}

// Révèle la cellule
void Cellule::reveler() {
    if (!drapeau) {  // On ne peut pas révéler une cellule marquée d'un drapeau
        devoilee = true;
    }
}

// Bascule l'état du drapeau sur la cellule
void Cellule::basculerDrapeau() {
    if (!devoilee) {  // On ne peut pas poser un drapeau sur une cellule déjà révélée
        drapeau = !drapeau;
    }
}

// Définit le nombre de mines adjacentes
void Cellule::setAdjacentMines(int nombre_mine) {
    adjacentMines = nombre_mine;
}

// Test de régression de la classe Cellule
void Cellule::testRegression() {
    // Création d'une cellule vide
    Cellule c1;

    // Vérifications initiales
    assert(c1.estDevoilee() == false);
    assert(c1.aDrapeau() == false);
    assert(c1.contientMine() == false);
    assert(c1.getAdjacentMines() == 0);

    // Tester la pose et le retrait du drapeau
    c1.basculerDrapeau();
    assert(c1.aDrapeau() == true);
    c1.basculerDrapeau();
    assert(c1.aDrapeau() == false);

    // Tester la révélation
    c1.reveler();
    assert(c1.estDevoilee() == true);

    // Tester une cellule avec mine
    Cellule c2(true);
    assert(c2.contientMine() == true);

    // Tester le nombre de mines adjacentes
    c2.setAdjacentMines(3);
    assert(c2.getAdjacentMines() == 3);

    cout << "Test de regression Cellule : OK" <<endl;
}
