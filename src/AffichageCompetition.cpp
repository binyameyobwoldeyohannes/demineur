#include "AffichageCompetition.h"
#include "Parametres.h"
#include <iostream>

using namespace std;

AffichageCompetition::AffichageCompetition(SDL_Renderer* r)
    :renderer(r)
{


    loadTextures();
}



AffichageCompetition::~AffichageCompetition()
{
    freeTextures();


}

void AffichageCompetition::loadTextures()
{


    SDL_Surface* surface = IMG_Load("data/1_minute.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load 1_minute.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["1_minute"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("1_minute");
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/3_minutes.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load 3_minutes.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["3_minutes"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("3_minutes");
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/5_minutes.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load 5_minutes.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["5_minutes"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("5_minutes");

        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/fleche_arriere.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load fleche_arriere.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["fleche_arriere"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/fleche_arriere_nuit.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load fleche_arriere_nuit.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["fleche_arriere_nuit"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }


}

void AffichageCompetition::render(const vector<SDL_Rect>& boutons,const Parametres & parametres)
{
    if (parametres.getTheme()==0) SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (unsigned int i = 0; i < boutons.size() && i < ordreTextures.size(); ++i)
    {
        SDL_RenderCopy(renderer, textures[ordreTextures[i]], nullptr, &boutons[i]);
    }
    if (parametres.getTheme()==0) SDL_RenderCopy(renderer, textures["fleche_arriere"], nullptr, &boutonRevenirArriere);
    else SDL_RenderCopy(renderer, textures["fleche_arriere_nuit"], nullptr, &boutonRevenirArriere);

    SDL_RenderPresent(renderer);
}


vector<SDL_Rect> AffichageCompetition::calculerBoutons()
{
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    int boutonLargeur = windowWidth / 3;
    int boutonHauteur = windowHeight / 10;
    int y = windowHeight / 5;
    const int spacing = boutonHauteur + windowHeight / 18;
    int arriere_x=windowWidth * 0.1;
    int arriere_y = windowHeight * 0.07;
    int tailleBouton_x = windowWidth / 18;
    int tailleBouton_y = windowHeight / 18;

    vector<SDL_Rect> boutons;
    for (unsigned int i = 0; i < ordreTextures.size(); ++i)
    {

        SDL_Rect rect = {
            (windowWidth - boutonLargeur) / 2,
            y,
            boutonLargeur,
            boutonHauteur
        };
        boutons.push_back(rect);
        y += spacing;
    }
    boutonRevenirArriere={arriere_x,arriere_y,tailleBouton_x,tailleBouton_y};

    return boutons;
}



void AffichageCompetition::freeTextures()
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

const SDL_Rect& AffichageCompetition:: getBoutonRevenirArriere() const { return boutonRevenirArriere; }


