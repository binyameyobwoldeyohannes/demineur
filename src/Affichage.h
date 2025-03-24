#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <map>
#include <string>
#include "Grille.h"
#include "Cellule.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

/**
 * @brief La classe Affichage gère l'affichage graphique du démineur via SDL2.
 *
 * Elle s'occupe de créer la fenêtre, le renderer et de charger les textures nécessaires
 * (cases, mines, drapeaux, chiffres, etc.). Elle permet ensuite de rendre la grille du jeu.
 */
class Affichage {
public:
    /**
     * @brief Constructeur.
     * Initialise la fenêtre, le renderer et les ressources graphiques.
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
     */
    void render(const Grille &grille);

    /**
     * @brief Affiche un texte sur l'écran.
     * @param text Le texte à afficher.
     * @param x Position en x.
     * @param y Position en y.
     * @param color Couleur du texte.
     */
    void renderText(const std::string &text, int x, int y, SDL_Color color);

    void startChrono();


private:
    SDL_Window* window;                        ///< Pointeur sur la fenêtre SDL
    SDL_Renderer* renderer;                    ///< Pointeur sur le renderer SDL
    std::map<std::string, SDL_Texture*> textures;  ///< Collection des textures chargées
    TTF_Font* font;                            ///< Police utilisée pour l'affichage du texte
    Uint32 startTime;                          ///< Temps de démarrage du jeu
    bool chrono;

    /**
     * @brief Libère les textures chargées.
     */
    void freeTextures();
};

#endif // AFFICHAGE_H

