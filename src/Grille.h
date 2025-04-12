#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "Cellule.h"
#include <iostream>
using namespace std;

/**
 * @brief La classe Grille représente la grille du jeu de démineur.
 */
class Grille
{
public:
    // Constructeur et destructeur

    /**
     * @brief Constructeur de la grille.
     * @param largeur Nombre de colonnes.
     * @param hauteur Nombre de lignes.
     * @param nbMines Nombre total de mines dans la grille.
     */
    Grille(int largeur, int hauteur, int nbMines);

    /**
     * @brief Destructeur de la grille.
     */
    ~Grille();

    // Méthodes de gestion du jeu

    /**
     * @brief Génère les mines aléatoirement dans la grille.
     * @param xExclu Coordonnée x de la première case cliquée (évitée).
     * @param yExclu Coordonnée y de la première case cliquée (évitée).
     */
    void genererMines(int xExclu, int yExclu);

    /**
     * @brief Révèle une cellule et applique les règles du jeu.
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return true si le joueur a touché une mine, false sinon.
     */
    bool revelerCase(int x, int y);

    /**
     * @brief Place ou enlève un drapeau sur une cellule.
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     */
    void basculerDrapeau(int x, int y);

    /**
     * @brief Vérifie si toutes les cellules non minées sont révélées.
     * @return true si toutes les cellules sûres sont dévoilées, false sinon.
     */
    bool estComplete() const;

    // Accesseurs

    /**
     * @brief Obtient la largeur de la grille.
     * @return Largeur de la grille.
     */
    int getLargeur() const;

    /**
     * @brief Obtient la hauteur de la grille.
     * @return Hauteur de la grille.
     */
    int getHauteur() const;

    /**
     * @brief Obtient le nombre de mines dans la grille.
     * @return Nombre de mines.
     */
    int getNombreMines() const;

    /**
     * @brief Vérifie si une cellule contient une mine.
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return true si la cellule contient une mine, false sinon.
     */
    bool contientMine(int x, int y) const;

    /**
     * @brief Obtient le nombre de mines adjacentes à une cellule.
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return Nombre de mines adjacentes.
     */
    int getAdjacentMines(int x, int y) const;

    bool estDevoilee(int x, int y) const;
    bool aDrapeau(int x, int y) const;
    int getNbCasesRevelee() const;
    int getNbMinesRevelee() const;
    int getNbDrapeauRestant() const;
    int getNbDrapeauRestantInverse() const;
    void revelerMine(int x, int y);
    int getXMineTouchee() const;
    int getYMineTouchee() const;
    void incrementationGrille(int increment_largeur,int increment_hauteur,int increment_mines);
    const std::vector<std::pair<int, int>>& getDrapeauxMalPlaces() const;
    void calculerDrapeauxMalPlaces();
    const std::vector<std::pair<int, int>>& getDrapeauxMalPlacesInverse() const;
    void calculerDrapeauxMalPlacesInverse();
    void deplacerMines();
    void genererGrilleInverse();
    void EnleverTousDrapeaux();
    bool estCompleteInverse() const;
    bool estDansCellulesGenereeDebut(int x, int y) const;







    // Test de régression
    static void testRegression();

private:
    int largeur;  // Nombre de colonnes
    int hauteur;  // Nombre de lignes
    int nbMines;  // Nombre total de mines dans la grille
    int nbCasesRevelee;
    int nbMinesRevelee;
    int nbDrapeauRestant;
    int nbDrapeauRestantInverse;
    bool minesGenerees;
    int xMineTouchee;
    int yMineTouchee;
    vector<std::pair<int, int>> drapeauxMalPlaces;
    vector<std::pair<int, int>> drapeauxMalPlacesInverse;
    vector<std::pair<int, int>> cellulesGenereeDebut;
    int nbCasesGenereeInverse;



    vector<vector<Cellule>> cellules;  // Grille contenant les cellules

    /**
     * @brief Calcule le nombre de mines adjacentes pour chaque cellule.
     */
    void calculerMinesAdjacentes();

    /**
     * @brief Révèle récursivement les cases vides adjacentes (effet de cascade).
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     */
    void revelerEnCascade(int x, int y);
    void calculerDrapeauxAdjacents(int x, int y);
};

#endif // GRILLE_H
