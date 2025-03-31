#ifndef PARAMETRES_H
#define PARAMETRES_H

#include <utility>
#include <string>

/**
 * @brief La classe Parametres gère la configuration du jeu de démineur.
 *
 * Elle permet de configurer la difficulté, la taille de la grille, le nombre de mines,
 * le mode de jeu et le thème graphique. Elle offre également des méthodes pour sauvegarder
 * et charger la configuration utilisateur.
 */
class Parametres {
public:
    /**
     * @brief Constructeur par défaut.
     * Initialise les paramètres avec des valeurs par défaut.
     */
    Parametres();
    Parametres(int difficulte, int largeur,int hauteur,int nb,int mode, int t);

    /**
     * @brief Destructeur.
     */
    ~Parametres();

    /**
     * @brief Charge la configuration utilisateur depuis un fichier.
     */
    void load();

    /**
     * @brief Sauvegarde la configuration utilisateur dans un fichier.
     */
    void save() const;

    /**
     * @brief Obtient le niveau de difficulté.
     * @return Niveau de difficulté.
     */
    int getDifficulte() const;

    /**
     * @brief Définit le niveau de difficulté.
     * @param diff Nouveau niveau de difficulté.
     */
    void setDifficulte(int diff);

    /**
     * @brief Obtient la taille de la grille.
     * @return Une paire (largeur, hauteur).
     */
    std::pair<int, int> getTailleGrille() const;

    /**
     * @brief Définit la taille de la grille.
     * @param taille Une paire (largeur, hauteur).
     */
    void setTailleGrille(const std::pair<int, int>& taille);

    /**
     * @brief Obtient le nombre de mines.
     * @return Nombre de mines.
     */
    int getNbMines() const;

    /**
     * @brief Définit le nombre de mines.
     * @param nb Nouveau nombre de mines.
     */
    void setNbMines(int nb);

    /**
     * @brief Obtient le mode de jeu.
     * @return Mode de jeu.
     */
    int getModeJeu() const;

    /**
     * @brief Définit le mode de jeu.
     * @param mode Nouveau mode de jeu.
     */
    void setModeJeu(int mode);

    /**
     * @brief Obtient le thème graphique.
     * @return Thème graphique.
     */
    int getTheme() const;

    /**
     * @brief Définit le thème graphique.
     * @param theme Nouveau thème graphique.
     */
    void setTheme(int theme);

    static void testRegression();


private:
    int difficulte;                        ///< Niveau de difficulté du jeu.
    std::pair<int, int> tailleGrille;       ///< Dimensions de la grille (largeur, hauteur).
    int nbMines;                           ///< Nombre de mines dans la grille.
    int modeJeu;                           ///< Mode de jeu.
    int theme;                             ///< Thème graphique du jeu.
};

#endif // PARAMETRES_H
