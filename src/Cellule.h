#ifndef CELLULE_H
#define CELLULE_H

/**
 * @brief La classe Cellule représente une cellule dans la grille du démineur.
 * Elle contient des informations sur son état (révélée, drapeau, mine) et ses voisins.
 */
class Cellule {
public:
    // Constructeurs et destructeur

    /**
     * @brief Constructeur par défaut.
     * Crée une cellule sans mine et sans drapeau.
     */
    Cellule();

    /**
     * @brief Constructeur avec paramètres.
     * @param estMine Indique si la cellule contient une mine (true si mine, false sinon).
     * @param aDrapeau Indique si la cellule est marquée avec un drapeau (true si drapeau, false sinon).
     */
    explicit Cellule(bool estMine, bool aDrapeau);

    /**
     * @brief Destructeur de la classe Cellule.
     * Libère les ressources associées à la cellule, le cas échéant.
     */
    ~Cellule();

    // Accesseurs

    /**
     * @brief Vérifie si la cellule est révélée.
     * @return true si la cellule est révélée, false sinon.
     */
    bool estDevoilee() const;

    /**
     * @brief Vérifie si la cellule est marquée d'un drapeau.
     * @return true si la cellule est marquée, false sinon.
     */
    bool aDrapeau() const;

    /**
     * @brief Vérifie si la cellule contient une mine.
     * @return true si la cellule contient une mine, false sinon.
     */
    bool contientMine() const;

    /**
     * @brief Obtient le nombre de mines adjacentes.
     * @return Le nombre de mines dans les cellules voisines (0 ou plus).
     */
    int getAdjacentMines() const;

    /**
     * @brief Obtient le nombre de drapeaux adjacents.
     * @return Le nombre de drapeaux dans les cellules voisines (0 ou plus).
     */
    int getAdjacentDrapeaux() const;

    // Mutateurs

    /**
     * @brief Révèle la cellule.
     * Si la cellule contient une mine ou si elle est déjà révélée, la méthode met à jour l'état en conséquence.
     */
    void reveler();

    /**
     * @brief Bascule l'état du drapeau sur la cellule.
     * Si la cellule est déjà marquée, le drapeau est retiré. Sinon, il est posé.
     */
    void basculerDrapeau();

    /**
     * @brief Définit le nombre de mines adjacentes.
     * @param nombre_mine Le nombre de mines autour de la cellule.
     * @note Cette méthode modifie l'état interne de la cellule en enregistrant le nombre de mines adjacentes.
     */
    void setAdjacentMines(int nombre_mine);

    /**
     * @brief Définit le nombre de drapeaux adjacents.
     * @param nombre_drapeaux Le nombre de drapeaux autour de la cellule.
     * @note Cette méthode modifie l'état interne de la cellule en enregistrant le nombre de drapeaux adjacents.
     */
    void setAdjacentDrapeaux(int nombre_drapeaux);

    /**
     * @brief Effectue des tests unitaires sur la classe Cellule.
     * Cette méthode vérifie si les fonctions de la classe Cellule se comportent comme prévu.
     */
    static void testRegression();

private:
    bool estMine;          // true si la cellule contient une mine
    bool devoilee;         // true si la cellule a été révélée
    bool drapeau;          // true si un drapeau est posé sur la cellule
    int adjacentMines;     // Nombre de mines adjacentes à cette cellule
    int adjacentDrapeaux;  // Nombre de drapeaux adjacents à cette cellule
};

#endif // CELLULE_H
