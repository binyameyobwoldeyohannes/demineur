#ifndef PARAMETRES_H
#define PARAMETRES_H

#include <utility>
#include <string>

/**
 * @brief La classe Parametres g�re la configuration du jeu de d�mineur.
 *
 * Elle permet de configurer la difficult�, la taille de la grille, le nombre de mines,
 * le mode de jeu, le th�me graphique et le son. Elle offre �galement des m�thodes pour sauvegarder
 * et charger la configuration utilisateur.
 */
class Parametres {
public:
    /**
     * @brief Constructeur par d�faut.
     * Initialise les param�tres avec des valeurs par d�faut.
     */
    Parametres();
    Parametres(int difficulte, int largeur,int hauteur,int nb,int mode, int t,bool secondeChance, bool audio,int tempsDifficulte);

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
     * @brief Obtient le niveau de difficult�.
     * @return Niveau de difficult�.
     */
    int getDifficulte() const;

    /**
     * @brief D�finit le niveau de difficult�.
     * @param diff Nouveau niveau de difficult�.
     */
    void setDifficulte(int diff);

    /**
     * @brief Obtient la taille de la grille.
     * @return Une paire (largeur, hauteur).
     */
    std::pair<int, int> getTailleGrille() const;

    /**
     * @brief D�finit la taille de la grille.
     * @param taille Une paire (largeur, hauteur).
     */
    void setTailleGrille(const std::pair<int, int>& taille);

    /**
     * @brief Obtient le nombre de mines.
     * @return Nombre de mines.
     */
    int getNbMines() const;

    /**
     * @brief D�finit le nombre de mines.
     * @param nb Nouveau nombre de mines.
     */
    void setNbMines(int nb);

    /**
     * @brief Obtient le mode de jeu.
     * @return Mode de jeu.
     */
    int getModeJeu() const;

    /**
     * @brief D�finit le mode de jeu.
     * @param mode Nouveau mode de jeu.
     */
    void setModeJeu(int mode);

    /**
     * @brief Obtient le th�me graphique.
     * @return Th�me graphique.
     */
    int getTheme() const;

    /**
     * @brief D�finit le th�me graphique.
     * @param theme Nouveau th�me graphique.
     */
    void setTheme(int theme);

    /**
     * @brief Obtient si il y a une seconde chance ou pas.
     * @return bool de seconde chance.
     */
    bool getSecondeChance() const;

    /**
     * @brief D�finit la seconde chance.
     * @param secondeChance bool.
     */
    void setSecondeChance(bool secondeChance);

    /**
     * @brief Obtient si il y a une sonou pas.
     * @return bool de son.
     */
    bool getSon() const;

    /**
     * @brief D�finit le son.
     * @param son bool.
     */
    void setSon(bool son);

      /**
     * @brief Obtient le niveau de difficult� du temps.
     * @return Niveau de difficult� du temps.
     */
    int getTempsDifficulte() const;

    /**
     * @brief D�finit le niveau de difficult� du temps.
     * @param diff Nouveau niveau de difficult� du temps.
     */
    void setTempsDifficulte(int diff);

    /**
     * @brief Lance un test de régression sur les fonctionnalités de la classe.
     *
     * Permet de vérifier que les principales fonctionnalités de la classe fonctionnent correctement.
     */
    static void testRegression();


private:
    int difficulte;                        ///< Niveau de difficult� du jeu.
    std::pair<int, int> tailleGrille;      ///< Dimensions de la grille (largeur, hauteur).
    int nbMines;                           ///< Nombre de mines dans la grille.
    int modeJeu;                           ///< Mode de jeu.
    int theme;                             ///< Th�me graphique du jeu.
    bool secondeChance;                    ///< Indique si la fonctionnalité "seconde chance" est activée.
    bool son;                              ///< Indique si le son est activé.
    int tempsDifficulte;                   ///< Niveau de difficulté du temps.
};

#endif // PARAMETRES_H
