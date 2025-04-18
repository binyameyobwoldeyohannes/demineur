#include "Cellule.h"
#include <iostream>
#include <cassert>

using namespace std;

// Constructeur par défaut : initialise la cellule sans mine, non dévoilée, sans drapeau,
// et sans mines adjacentes
Cellule::Cellule()
    : estMine(false), devoilee(false), drapeau(false), adjacentMines(0), adjacentDrapeaux(0)
{
}

// Constructeur paramétré : permet de créer une cellule pouvant contenir une mine
// et/ou être marquée d'un drapeau au départ
Cellule::Cellule(bool estMine, bool aDrapeau)
    : estMine(estMine), devoilee(false), drapeau(aDrapeau), adjacentMines(0), adjacentDrapeaux(0)
{
}

// Destructeur (aucune ressource dynamique à libérer ici)
Cellule::~Cellule()
{
}

// Accesseur : indique si la cellule a été dévoilée
bool Cellule::estDevoilee() const {
    return devoilee;
}

// Accesseur : indique si un drapeau est posé sur la cellule
bool Cellule::aDrapeau() const {
    return drapeau;
}

// Accesseur : indique si la cellule contient une mine
bool Cellule::contientMine() const {
    return estMine;
}

// Accesseur : retourne le nombre de mines adjacentes calculé
int Cellule::getAdjacentMines() const {
    return adjacentMines;
}

// Accesseur : retourne le nombre de drapeaux adjacents calculé
int Cellule::getAdjacentDrapeaux() const {
    return adjacentDrapeaux;
}

// Méthode pour dévoiler la cellule : ne fonctionne que si aucun drapeau n'est posé
void Cellule::reveler() {
    if (!drapeau) {
        devoilee = true;
    }
}

// Méthode pour basculer l'état du drapeau : ne fonctionne que si la cellule
// n'est pas encore dévoilée
void Cellule::basculerDrapeau() {
    if (!devoilee) {
        drapeau = !drapeau;
    }
}

// Configure le nombre de mines adjacentes (à appeler après calcul)
void Cellule::setAdjacentMines(int nombre_mine) {
    adjacentMines = nombre_mine;
}

// Configure le nombre de drapeaux adjacents (à appeler après calcul)
void Cellule::setAdjacentDrapeaux(int nombre_drapeaux) {
    adjacentDrapeaux = nombre_drapeaux;
}

// Tests de régression pour vérifier le bon fonctionnement de la classe Cellule
void Cellule::testRegression() {
    Cellule c1;

    // Vérification des états initiaux
    assert(c1.estDevoilee() == false);
    assert(c1.aDrapeau() == false);
    assert(c1.contientMine() == false);
    assert(c1.getAdjacentMines() == 0);

    // Test du basculement de drapeau
    c1.basculerDrapeau();
    assert(c1.aDrapeau() == true);
    c1.basculerDrapeau();
    assert(c1.aDrapeau() == false);

    // Test du dévoilement
    c1.reveler();
    assert(c1.estDevoilee() == true);

    // Constructeur avec mine activée
    Cellule c2(true, false);
    assert(c2.contientMine() == true);
    assert(c2.aDrapeau() == false);
    c2.basculerDrapeau();
    assert(c2.aDrapeau() == true);

    // Test de configuration des adjacents
    c2.setAdjacentMines(3);
    assert(c2.getAdjacentMines() == 3);

    c2.setAdjacentDrapeaux(5);
    assert(c2.getAdjacentDrapeaux() == 5);

    // Message si tous les tests passent
    cout << "Test de regression Cellule : OK" << endl;
}