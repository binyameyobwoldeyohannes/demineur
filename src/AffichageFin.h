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
 * @brief La classe Affichage gère l'affichage de fin de jeu graphique du démineur via SDL2.
 *
 * Elle s'occupe de charger les textures nécessaires
 * (cases, mines, drapeaux, chiffres, etc.). Elle permet ensuite de rendre la grille du jeu .
 */
class AffichageFin {
public:
    /**
     * @brief Constructeur.
     * Initialise la fenêtre, le renderer et les ressources graphiques.
     */
    AffichageFin(SDL_Renderer* renderer);


    /**
     * @brief Destructeur.
     * Libère les ressources allouées (textures, police).
     */
    ~AffichageFin();

    /**
     * @brief Charge les textures nécessaires pour l'affichage du jeu.
     */
    void loadTextures();

    /**
     * @brief Rendu de la grille.
     * @param grille La grille du démineur à afficher.
     * @param victoire Vérifie si le joueur a gagné.
     * @param temps Le temps d'une partie.
     * @param parametres Le parametres du jeu.
     */
    void render(const Grille &grille, bool victoire,int temps,const Parametres & parametres);

    /**
     * @brief Affiche un texte sur l'écran.
     * @param text Le texte à afficher.
     * @param x Position en x.
     * @param y Position en y.
     * @param color Couleur du texte.
     */
    void renderText(const std::string &text, int x, int y, SDL_Color color);
    void calculerDimensionsCellules(const Grille &grille);
    const SDL_Rect& getDest_rejouer() const ;
    const SDL_Rect& getDest_menu() const ;
    void mettreAJourPos(const Grille& grille);



private:

    std::map<std::string, SDL_Texture*> textures;  ///< Collection des textures chargées
    SDL_Renderer* renderer;
    TTF_Font* font;                            ///< Police utilisée pour l'affichage du texte
    /**
     * @brief Libère les textures chargées.
     */
    void freeTextures();
    int ancienneLargeurFenetre;
    int ancienneHauteurFenetre;
    int ancienneGrilleLargeur;
    int ancienneGrilleHauteur;
    int celluleLargeur;
    int celluleHauteur;
    int marge;
    SDL_Rect dest_rejouer, dest_menu;
    int iconSize;
    int iconSize_y;
    int haut_y;
    int horloge_x;
    int ancienneLargeurFenetrePos;
    int ancienneHauteurFenetrePos;
    int scoreTexte_x;
    int horlogeTexte_x;
    int resultatTexte_x;
    int rejouer_x;
    int menu_x;
    int rejouer_menu_y;
};

#endif // AFFICHAGEFIN_H

