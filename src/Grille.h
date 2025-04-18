#ifndef GRILLE_H
#define GRILLE_H

#include <vector>
#include "Cellule.h"
#include <iostream>
using namespace std;

/**
 * @brief La classe Grille représente la grille du jeu de démineur.
 *
 * Cette classe gère la création, la manipulation et la mise à jour de la grille de jeu,
 * incluant la génération aléatoire des mines, la révélation des cases (avec effet de cascade),
 * et la gestion des drapeaux. De plus, elle offre des méthodes pour tester l'état du jeu.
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
     *
     * Libère les ressources allouées pour la grille.
     */
    ~Grille();

    // Méthodes de gestion du jeu

    /**
     * @brief Génère les mines aléatoirement dans la grille.
     *
     * Cette méthode place les mines de manière aléatoire dans la grille, en évitant
     * la première case cliquée dont les coordonnées sont spécifiées.
     *
     * @param xExclu Coordonnée x de la première case cliquée (à éviter).
     * @param yExclu Coordonnée y de la première case cliquée (à éviter).
     */
    void genererMines(int xExclu, int yExclu);

    /**
     * @brief Révèle une cellule et applique les règles du jeu.
     *
     * Révèle la cellule à la position (x, y). Si la cellule contient une mine, la méthode
     * retourne true, indiquant que le joueur a perdu. Sinon, elle peut déclencher la révélation
     * en cascade des cases adjacentes vides.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return true si une mine est touchée, false sinon.
     */
    bool revelerCase(int x, int y);

    /**
     * @brief Place ou enlève un drapeau sur une cellule.
     *
     * Change l'état de la cellule située à (x, y) en plaçant ou retirant un drapeau.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     */
    void basculerDrapeau(int x, int y);

    /**
     * @brief Vérifie si toutes les cellules non minées sont révélées.
     *
     * Vérifie l'état de la grille pour déterminer si le joueur a réussi à révéler
     * toutes les cases sûres.
     *
     * @return true si toutes les cellules sûres sont dévoilées, false sinon.
     */
    bool estComplete() const;

    // Accesseurs

    /**
     * @brief Obtient la largeur de la grille.
     * @return La largeur (nombre de colonnes) de la grille.
     */
    int getLargeur() const;

    /**
     * @brief Obtient la hauteur de la grille.
     * @return La hauteur (nombre de lignes) de la grille.
     */
    int getHauteur() const;

    /**
     * @brief Obtient le nombre total de mines dans la grille.
     * @return Le nombre de mines.
     */
    int getNombreMines() const;

    /**
     * @brief Vérifie si une cellule contient une mine.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return true si la cellule contient une mine, false sinon.
     */
    bool contientMine(int x, int y) const;

    /**
     * @brief Obtient le nombre de mines adjacentes à une cellule.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return Le nombre de mines dans les cellules voisines.
     */
    int getAdjacentMines(int x, int y) const;

    /**
     * @brief Vérifie si une cellule est déjà dévoilée.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return true si la cellule a été révélée, false sinon.
     */
    bool estDevoilee(int x, int y) const;

    /**
     * @brief Vérifie si une cellule possède un drapeau.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return true si la cellule possède un drapeau, false sinon.
     */
    bool aDrapeau(int x, int y) const;

    /**
     * @brief Obtient le nombre de cases déjà révélées.
     * @return Le nombre de cases révélées.
     */
    int getNbCasesRevelee() const;

    /**
     * @brief Obtient le nombre de mines révélées.
     * @return Le nombre de mines révélées.
     */
    int getNbMinesRevelee() const;

    /**
     * @brief Obtient le nombre de drapeaux restants.
     * @return Le nombre de drapeaux encore disponibles.
     */
    int getNbDrapeauRestant() const;

    /**
     * @brief Obtient le nombre de drapeaux restants en mode inverse.
     * @return Le nombre de drapeaux restants dans le mode inverse.
     */
    int getNbDrapeauRestantInverse() const;

    /**
     * @brief Révèle toutes les mines d'une grille .
     *
     * Permet de reveler toutes les mines après que la première mine a été trouvée  .
     *
     * @param x Coordonnée x de la mine du premier mine touchée.
     * @param y Coordonnée y de la mine du premier mine touchée.
     */
    void revelerMine(int x, int y);

    /**
     * @brief Obtient l'abscisse de la mine qui a été touchée.
     * @return La coordonnée x de la mine touchée.
     */
    int getXMineTouchee() const;

    /**
     * @brief Obtient l'ordonnée de la mine qui a été touchée.
     * @return La coordonnée y de la mine touchée.
     */
    int getYMineTouchee() const;

    /**
     * @brief Modifie les dimensions de la grille et le nombre de mines.
     *
     * Permet d'ajuster dynamiquement la grille en incrémentant ou décrémentant
     * la largeur, la hauteur et le nombre de mines.
     *
     * @param increment_largeur Valeur d'incrémentation pour la largeur.
     * @param increment_hauteur Valeur d'incrémentation pour la hauteur.
     * @param increment_mines Valeur d'incrémentation pour le nombre de mines.
     */
    void incrementationGrille(int increment_largeur, int increment_hauteur, int increment_mines);

    /**
     * @brief Obtient les positions des drapeaux mal placés.
     *
     * Cette méthode renvoie un vecteur de paires de coordonnées indiquant
     * les positions où les drapeaux ne correspondent pas aux positions de mines.
     *
     * @return Un vecteur de paires (x, y) pour les drapeaux mal placés.
     */
    const std::vector<std::pair<int, int>>& getDrapeauxMalPlaces() const;

    /**
     * @brief Calcule et met à jour la liste des drapeaux mal placés.
     */
    void calculerDrapeauxMalPlaces();

    /**
     * @brief Obtient les positions des drapeaux mal placés en mode inverse.
     *
     * @return Un vecteur de paires (x, y) pour les drapeaux mal placés en mode inverse.
     */
    const std::vector<std::pair<int, int>>& getDrapeauxMalPlacesInverse() const;

    /**
     * @brief Calcule et met à jour la liste des drapeaux mal placés en mode inverse.
     */
    void calculerDrapeauxMalPlacesInverse();

    /**
     * @brief Déplace les mines de la grille.
     *
     * Permet de redistribuer les mines, par exemple lors d'une reconfiguration de la grille.
     */
    void deplacerMines();

    /**
     * @brief Génère une grille inverse.
     *
     * Crée une version inversée de la grille pour des modes de jeu spécifiques ou des tests.
     */
    void genererGrilleInverse();

    /**
     * @brief Enlève tous les drapeaux posés sur la grille.
     */
    void EnleverTousDrapeaux();

    /**
     * @brief Vérifie si le mode inverse a complété la grille.
     *
     * @return true si toutes les cases ont été correctement dévoilées en mode inverse, false sinon.
     */
    bool estCompleteInverse() const;

    /**
     * @brief Vérifie si une position se trouve parmi les cellules générées au début du jeu.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     * @return true si la cellule est dans la liste des cellules générées initialement, false sinon.
     */
    bool estDansCellulesGenereeDebut(int x, int y) const;

    // Test de régression

    /**
     * @brief Exécute un test de régression sur les fonctionnalités de la grille.
     *
     * Cette méthode statique permet de vérifier que les principales fonctionnalités
     * de la grille fonctionnent correctement après des modifications du code.
     */
    static void testRegression();

private:
    int largeur;              ///< Nombre de colonnes de la grille.
    int hauteur;              ///< Nombre de lignes de la grille.
    int nbMines;              ///< Nombre total de mines dans la grille.
    int nbCasesRevelee;       ///< Nombre de cases actuellement révélées.
    int nbMinesRevelee;       ///< Nombre de mines révélées (ex. lors d'une défaite).
    int nbDrapeauRestant;     ///< Nombre de drapeaux disponibles.
    int nbDrapeauRestantInverse; ///< Nombre de drapeaux disponibles en mode inverse.
    bool minesGenerees;       ///< Indique si les mines ont déjà été générées.
    int xMineTouchee;         ///< Coordonnée x de la mine qui a été touchée.
    int yMineTouchee;         ///< Coordonnée y de la mine qui a été touchée.
    vector<std::pair<int, int>> drapeauxMalPlaces;         ///< Liste des positions des drapeaux mal placés.
    vector<std::pair<int, int>> drapeauxMalPlacesInverse;    ///< Liste des positions des drapeaux mal placés en mode inverse.
    vector<std::pair<int, int>> cellulesGenereeDebut;        ///< Liste des positions des cellules générées au début du jeu.
    int nbCasesGenereeInverse; ///< Nombre de cases générées en mode inverse.

    vector<vector<Cellule>> cellules;  ///< Matrice représentant la grille, composée d'objets Cellule.

    /**
     * @brief Calcule le nombre de mines adjacentes pour chaque cellule.
     *
     * Parcourt la grille pour déterminer et stocker, pour chaque cellule, le nombre
     * de mines présentes dans les cellules voisines.
     */
    void calculerMinesAdjacentes();

    /**
     * @brief Révèle récursivement les cases vides adjacentes (effet de cascade).
     *
     * Lorsque qu'une case vide est révélée, cette méthode est appelée pour dévoiler
     * récursivement toutes les cellules voisines qui n'ont pas de mines adjacentes.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     */
    void revelerEnCascade(int x, int y);

    /**
     * @brief Calcule le nombre de drapeaux adjacents à une cellule.
     *
     * Cette méthode peut être utilisée pour aider à la logique de révélation des cases ou
     * pour informer l'utilisateur du nombre de drapeaux déjà placés autour d'une cellule.
     *
     * @param x Coordonnée x de la cellule.
     * @param y Coordonnée y de la cellule.
     */
    void calculerDrapeauxAdjacents(int x, int y);
};

#endif // GRILLE_H
