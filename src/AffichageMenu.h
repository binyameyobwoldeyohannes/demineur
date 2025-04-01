#ifndef AFFICHAGEMENU_H
#define AFFICHAGEMENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <map>
#include <string>
#include <vector>

/**
 * @brief Classe responsable de l'affichage du menu principal du démineur avec des images.
 */
class AffichageMenu {
public:
    AffichageMenu(SDL_Renderer* renderer);
    ~AffichageMenu();

    void loadTextures();
    void render();

private:
    SDL_Renderer* renderer;
    std::map<std::string, SDL_Texture*> textures;
    std::vector<std::string> ordreTextures;

    void freeTextures();
};

#endif // AFFICHAGEMENU_H
