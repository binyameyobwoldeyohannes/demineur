#include "Cellule.h"
#include <iostream>
#include <cassert>

using namespace std;

Cellule::Cellule() : estMine(false), devoilee(false), drapeau(false), adjacentMines(0) {}

Cellule::Cellule(bool estMine, bool aDrapeau) : estMine(estMine), devoilee(false), drapeau(aDrapeau), adjacentMines(0) {}

Cellule::~Cellule() {}

bool Cellule::estDevoilee() const {
    return devoilee;
}

bool Cellule::aDrapeau() const {
    return drapeau;
}

bool Cellule::contientMine() const {
    return estMine;
}

int Cellule::getAdjacentMines() const {
    return adjacentMines;
}

int Cellule::getAdjacentDrapeaux() const {
    return adjacentDrapeaux;
}

void Cellule::reveler() {
    if (!drapeau) {
        devoilee = true;
    }
}

void Cellule::basculerDrapeau() {
    if (!devoilee) {
        drapeau = !drapeau;
    }
}

void Cellule::setAdjacentMines(int nombre_mine) {
    adjacentMines = nombre_mine;
}

void Cellule::setAdjacentDrapeaux(int nombre_drapeaux) {
    adjacentDrapeaux = nombre_drapeaux;
}


void Cellule::testRegression() {
    Cellule c1;

    assert(c1.estDevoilee() == false);
    assert(c1.aDrapeau() == false);
    assert(c1.contientMine() == false);
    assert(c1.getAdjacentMines() == 0);

    c1.basculerDrapeau();
    assert(c1.aDrapeau() == true);
    c1.basculerDrapeau();
    assert(c1.aDrapeau() == false);

    c1.reveler();
    assert(c1.estDevoilee() == true);

    Cellule c2(true,false);
    assert(c2.contientMine() == true);
    assert(c2.aDrapeau() == false);
    c2.basculerDrapeau();
    assert(c2.aDrapeau() == true);

    c2.setAdjacentMines(3);
    assert(c2.getAdjacentMines() == 3);

    c2.setAdjacentDrapeaux(5);
    assert(c2.getAdjacentDrapeaux() == 5);

    cout << "Test de regression Cellule : OK" << endl;
}

