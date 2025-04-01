#include "AffichageMenu.h"
#include <iostream>

using namespace std;

AffichageMenu::AffichageMenu(SDL_Renderer* r)
    :renderer(r)
{


    loadTextures();
}

AffichageMenu::~AffichageMenu()
{
    freeTextures();

}

void AffichageMenu::loadTextures()
{


    SDL_Surface* surface = IMG_Load("data/mode_classique.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_classique.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mode_classique"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("mode_classique");
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/mode_personalisation.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_personalisation.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mode_personalisation"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("mode_personalisation");
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/mode_intelligent.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_intelligent.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mode_intelligent"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("mode_intelligent");

        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/mode_competition.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_competition.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mode_competition"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("mode_competition");
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/mode_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mode_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("mode_inverse");
        SDL_FreeSurface(surface);
    }

}

void AffichageMenu::render()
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



void AffichageMenu::freeTextures()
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


