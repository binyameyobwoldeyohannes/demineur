#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <map>
#include <string>
#include "Grille.h"
#include "Cellule.h"
#include "Parametres.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

/**
 * @brief La classe Affichage gère l'affichage graphique du démineur via SDL2.
 *
 * Elle s'occupe de charger les textures nécessaires
 * (cases, mines, drapeaux, chiffres, etc.). Elle permet ensuite de rendre la grille du jeu.
 */
class Affichage {
public:
    /**
     * @brief Constructeur.
     * Initialise le renderer et les ressources graphiques.
     */
    Affichage(SDL_Renderer* renderer);


    /**
     * @brief Destructeur.
     * Libère les ressources allouées (textures, police).
     */
    ~Affichage();

    /**
     * @brief Charge les textures nécessaires pour l'affichage du jeu.
     */
    void loadTextures();

    /**
     * @brief Rendu de la grille.
     * @param grille La grille du démineur à afficher.
     * @param parametres Le parametres du jeu.
     */
    void render(const Grille &grille,const Parametres & parametres);

    /**
     * @brief Affiche un texte sur l'écran.
     * @param text Le texte à afficher.
     * @param x Position en x.
     * @param y Position en y.
     * @param color Couleur du texte.
     */
    void renderText(const std::string &text, int x, int y, SDL_Color color);


    void startChrono();
    void finChrono();
    int getElapsedTime() const;
    void setElapsedTime(int temps);
    void calculerDimensionsCellules(const Grille &grille);
    int getCelluleLargeur() const;
    int getCelluleHauteur() const;
    int getMarge() const;
    void mettreAJourPos(const Grille& grille);
    const SDL_Rect& getActiverSon() const ;
    const SDL_Rect& getDesactiverSon() const ;
    const SDL_Rect& getDest_drapeau() const ;


private:

    std::map<std::string, SDL_Texture*> textures;  ///< Collection des textures chargées
    SDL_Renderer* renderer;
    TTF_Font* font;                            ///< Police utilisée pour l'affichage du texte
    Uint32 startTime;                          ///< Temps de démarrage du jeu
    bool chrono;
    int elapsedTime;
    int ancienneLargeurFenetre;
    int ancienneHauteurFenetre;
    int ancienneGrilleLargeur;
    int ancienneGrilleHauteur;
    int celluleLargeur;
    int celluleHauteur;
    int marge;
    int iconSize;
    int iconSize_y;
    int haut_y;
    int horloge_x;
    int drapeau_x;
    int son_x;
    int ancienneLargeurFenetrePos;
    int ancienneHauteurFenetrePos;
    int scoreTexte_x;
    int horlogeTexte_x;
    int drapeauTexte_x;
    SDL_Rect activerSon,desactiverSon;
    SDL_Rect dest_drapeau;
    /**
     * @brief Libère les textures chargées.
     */
    void freeTextures();
};

#endif // AFFICHAGE_H

