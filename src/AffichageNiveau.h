#ifndef AFFICHAGENIVEAU_H
#define AFFICHAGENIVEAU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <map>
#include <string>
#include <vector>

/**
 * @brief Classe responsable de l'affichage des niveaux du démineur avec des images.
 */
class AffichageNiveau {
public:
    AffichageNiveau(SDL_Renderer* renderer);
    ~AffichageNiveau();

    void loadTextures();
    void render();

private:
    SDL_Renderer* renderer;
    std::map<std::string, SDL_Texture*> textures;
    std::vector<std::string> ordreTextures;

    void freeTextures();
};

#endif // AFFICHAGENIVEAU_H
