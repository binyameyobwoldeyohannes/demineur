#ifndef AFFICHAGEMENU_H
#define AFFICHAGEMENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <map>
#include <string>
#include <vector>
#include "Parametres.h"

using namespace std;

/**
 * @brief Classe responsable de l'affichage du menu principal du démineur avec des images.
 */
class AffichageMenu {
public:
    AffichageMenu(SDL_Renderer* renderer);
    ~AffichageMenu();

    void loadTextures();
    void render(const vector<SDL_Rect>& boutons,const Parametres & parametres);
    vector<SDL_Rect> calculerBoutons();
    void reset();
    const SDL_Rect& getBoutonParametres() const ;

private:
    SDL_Renderer* renderer;
    std::map<std::string, SDL_Texture*> textures;
    std::vector<std::string> ordreTextures;
    SDL_Rect boutonParametres;

    void freeTextures();
};

#endif // AFFICHAGEMENU_H
