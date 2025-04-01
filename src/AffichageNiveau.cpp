#include "AffichageNiveau.h"
#include <iostream>

using namespace std;

AffichageNiveau::AffichageNiveau(SDL_Renderer* r)
    :renderer(r)
{


    loadTextures();
}

AffichageNiveau::~AffichageNiveau()
{
    freeTextures();

}

void AffichageNiveau::loadTextures()
{


    SDL_Surface* surface = IMG_Load("data/niveau_facile.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load niveau_facile.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["niveau_facile"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("niveau_facile");
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/niveau_moyen.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load niveau_moyen.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["niveau_moyen"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("niveau_moyen");
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/niveau_difficile.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load niveau_difficile.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["niveau_difficile"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("niveau_difficile");

        SDL_FreeSurface(surface);
    }


}

void AffichageNiveau::render()
{
    // Récupérer la taille de la fenêtre
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    int boutonLargeur = windowWidth / 3;
    int boutonHauteur = windowHeight / 10;
    int y = windowHeight / 5;
    const int spacing = boutonHauteur + windowHeight/18;

    for (const auto& key : ordreTextures)
    {
        SDL_Rect dest = { (windowWidth - boutonLargeur) / 2, y, boutonLargeur, boutonHauteur };
        SDL_RenderCopy(renderer, textures[key], nullptr, &dest);
        y += spacing;
    }

    SDL_RenderPresent(renderer);
}



void AffichageNiveau::freeTextures()
{
    for (auto& pair : textures)
    {
        if (pair.second)
        {
            SDL_DestroyTexture(pair.second);
        }
    }
    textures.clear();
}


