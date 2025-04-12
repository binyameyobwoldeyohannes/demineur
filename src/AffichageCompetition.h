#ifndef AFFICHAGECOMPETITION_H
#define AFFICHAGECOMPETITION_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Parametres.h"
#include <map>
#include <string>
#include <vector>

using namespace std;


/**
 * @brief Classe responsable de l'affichage des differents mode de competition du démineur avec des images.
 */
class AffichageCompetition {
public:
    AffichageCompetition(SDL_Renderer* renderer);
    ~AffichageCompetition();

    void loadTextures();
    void render(const vector<SDL_Rect>& boutons,const Parametres & parametres);
    vector<SDL_Rect> calculerBoutons();
    const SDL_Rect& getBoutonRevenirArriere() const ;

private:
    SDL_Renderer* renderer;
    std::map<std::string, SDL_Texture*> textures;
    std::vector<std::string> ordreTextures;
    SDL_Rect boutonRevenirArriere;

    void freeTextures();
};

#endif // AFFICHAGECOMPETITION_H
