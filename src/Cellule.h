#ifndef CELLULE_H
#define CELLULE_H

/**
 * @brief La classe Cellule représente une cellule dans la grille du démineur.
 */
class Cellule {
public:
    // Constructeurs et destructeur

    /**
     * @brief Constructeur par défaut.
     * Crée une cellule sans mine.
     */
    Cellule();

    /**
     * @brief Constructeur avec paramètre.
     * @param estMine Indique si la cellule contient une mine.
     */
    explicit Cellule(bool estMine,bool aDrapeau);

    /**
     * @brief Destructeur de la classe Cellule.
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
     * @return Nombre de mines dans les cellules voisines.
     */
    int getAdjacentMines() const;

    /**
     * @brief Obtient le nombre de drapeaux adjacentes.
     * @return Nombre de drapeaux dans les cellules voisines.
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
     * @param nombre_mine Nombre de mines autour de la cellule.
     */
    void setAdjacentMines(int nombre_mine);

    /**
     * @brief Définit le nombre de drapeaux adjacentes.
     * @param nombre_drapeaux Nombre de drapeaux autour de la cellule.
     */
    void setAdjacentDrapeaux(int nombre_drapeaux);

    /**
     * @brief Effectue des tests unitaires sur la classe Cellule.
     */
    static void testRegression();

private:
    bool estMine;          // true si la cellule contient une mine
    bool devoilee;         // true si la cellule a été révélée
    bool drapeau;          // true si un drapeau est posé sur la cellule
    int adjacentMines;     // Nombre de mines adjacentes à cette cellule
    int adjacentDrapeaux;     // Nombre de drapeaux adjacentes à cette cellule
};

#endif // CELLULE_H

