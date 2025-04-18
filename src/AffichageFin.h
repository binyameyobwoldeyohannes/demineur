#ifndef AFFICHAGEFIN_H
#define AFFICHAGEFIN_H

#include <map>
#include <string>
#include "Grille.h"
#include "Cellule.h"
#include "Parametres.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

/**
 * @brief La classe AffichageFin gère l'affichage de fin de jeu graphique du démineur via SDL2.
 *
 * Cette classe s'occupe de charger les textures nécessaires (cases, mines, drapeaux, chiffres, etc.) et de rendre la grille du jeu en fin de partie.
 */
class AffichageFin {
public:
    /**
     * @brief Constructeur.
     * Initialise la fenêtre, le renderer et les ressources graphiques.
     * @param renderer Pointeur sur le SDL_Renderer utilisé pour le rendu.
     */
    AffichageFin(SDL_Renderer* renderer);

    /**
     * @brief Destructeur.
     * Libère les ressources allouées (textures, police).
     */
    ~AffichageFin();

    /**
     * @brief Charge les textures nécessaires pour l'affichage de fin de partie.
     */
    void loadTextures();

    /**
     * @brief Rend l'affichage de fin de jeu.
     * @param grille La grille du démineur à afficher.
     * @param victoire Indique si le joueur a gagné (true) ou perdu (false).
     * @param temps Le temps écoulé lors de la partie en millisecondes.
     * @param parametres Les paramètres du jeu (dimensions, compteurs, etc.).
     */
    void render(const Grille &grille, bool victoire, int temps, const Parametres &parametres);

    /**
     * @brief Affiche un texte sur l'écran.
     * @param text Le texte à afficher.
     * @param x Position en x pour l'affichage.
     * @param y Position en y pour l'affichage.
     * @param color Couleur du texte.
     */
    void renderText(const std::string &text, int x, int y, SDL_Color color);

    /**
     * @brief Calcule et met à jour les dimensions des cellules en fonction de la grille.
     * @param grille La grille du jeu.
     */
    void calculerDimensionsCellules(const Grille &grille);

    /**
     * @brief Obtient la zone rectangulaire du bouton "Rejouer".
     * @return Référence constante vers le SDL_Rect représentant le bouton "Rejouer".
     */
    const SDL_Rect& getDest_rejouer() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Menu".
     * @return Référence constante vers le SDL_Rect représentant le bouton "Menu".
     */
    const SDL_Rect& getDest_menu() const;

    /**
     * @brief Met à jour la position des éléments graphiques en fonction de la grille.
     * @param grille La grille du jeu.
     */
    void mettreAJourPos(const Grille &grille);

private:
    std::map<std::string, SDL_Texture*> textures;  ///< Collection des textures chargées
    SDL_Renderer* renderer;                         ///< Pointeur sur le renderer SDL utilisé pour l'affichage
    TTF_Font* font;                                 ///< Police utilisée pour l'affichage du texte

    /**
     * @brief Libère les textures chargées.
     */
    void freeTextures();

    int ancienneLargeurFenetre;    ///< Ancienne largeur de la fenêtre pour le redimensionnement
    int ancienneHauteurFenetre;    ///< Ancienne hauteur de la fenêtre pour le redimensionnement
    int ancienneGrilleLargeur;     ///< Ancienne largeur de la grille
    int ancienneGrilleHauteur;     ///< Ancienne hauteur de la grille
    int celluleLargeur;            ///< Largeur d'une cellule
    int celluleHauteur;            ///< Hauteur d'une cellule
    int marge;                     ///< Marge entre les cellules
    SDL_Rect dest_rejouer;         ///< Zone rectangulaire du bouton "Rejouer"
    SDL_Rect dest_menu;            ///< Zone rectangulaire du bouton "Menu"
    int iconSize;                  ///< Taille des icônes (largeur)
    int iconSize_y;                ///< Taille des icônes (hauteur)
    int haut_y;                    ///< Position en y pour l'affichage des éléments en haut
    int horloge_x;                 ///< Position en x de l'horloge
    int ancienneLargeurFenetrePos; ///< Ancienne largeur de la fenêtre pour la mise à jour des positions
    int ancienneHauteurFenetrePos; ///< Ancienne hauteur de la fenêtre pour la mise à jour des positions
    int scoreTexte_x;              ///< Position en x pour l'affichage du texte du score
    int horlogeTexte_x;            ///< Position en x pour l'affichage du texte de l'horloge
    int resultatTexte_x;           ///< Position en x pour l'affichage du texte du résultat
    int rejouer_x;                 ///< Position en x du bouton "Rejouer"
    int menu_x;                    ///< Position en x du bouton "Menu"
    int rejouer_menu_y;            ///< Position en y pour les boutons "Rejouer" et "Menu"
};

#endif // AFFICHAGEFIN_H
