#include "AffichageMenu.h"
#include <iostream>
#include <vector>
#include "Parametres.h"

using namespace std;

// Constructeur 
AffichageMenu::AffichageMenu(SDL_Renderer *r)
    : renderer(r)
{
    loadTextures();
}

// Destructeur 
AffichageMenu::~AffichageMenu()
{
    freeTextures();
}

// Chargement des textures
void AffichageMenu::loadTextures()
{
    SDL_Surface *surface = IMG_Load("data/mode_classique.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_classique.png: " << IMG_GetError() << endl;
    }
    else
    {
        if (textures["mode_classique"])
        {
            SDL_DestroyTexture(textures["mode_classique"]);
        }
        textures["mode_classique"] = SDL_CreateTextureFromSurface(renderer, surface);
        if (!textures["mode_classique"])
        {
            cerr << "Erreur SDL_CreateTextureFromSurface mode_classique: " << SDL_GetError() << endl;
        }
        else
        {
            ordreTextures.push_back("mode_classique");
        }
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/mode_personalisation.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_personalisation.png: " << IMG_GetError() << endl;
    }
    else
    {
        if (textures["mode_personalisation"])
        {
            SDL_DestroyTexture(textures["mode_personalisation"]);
        }
        textures["mode_personalisation"] = SDL_CreateTextureFromSurface(renderer, surface);
        if (!textures["mode_personalisation"])
        {
            cerr << "Erreur SDL_CreateTextureFromSurface mode_personalisation: " << SDL_GetError() << endl;
        }
        else
        {
            ordreTextures.push_back("mode_personalisation");
        }
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/mode_intelligent.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_intelligent.png: " << IMG_GetError() << endl;
    }
    else
    {
        if (textures["mode_intelligent"])
        {
            SDL_DestroyTexture(textures["mode_intelligent"]);
        }
        textures["mode_intelligent"] = SDL_CreateTextureFromSurface(renderer, surface);
        if (!textures["mode_intelligent"])
        {
            cerr << "Erreur SDL_CreateTextureFromSurface mode_intelligent: " << SDL_GetError() << endl;
        }
        else
        {
            ordreTextures.push_back("mode_intelligent");
        }
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/mode_competition.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_competition.png: " << IMG_GetError() << endl;
    }
    else
    {
        if (textures["mode_competition"])
        {
            SDL_DestroyTexture(textures["mode_competition"]);
        }
        textures["mode_competition"] = SDL_CreateTextureFromSurface(renderer, surface);
        if (!textures["mode_competition"])
        {
            cerr << "Erreur SDL_CreateTextureFromSurface mode_competition: " << SDL_GetError() << endl;
        }
        else
        {
            ordreTextures.push_back("mode_competition");
        }
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/mode_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mode_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        if (textures["mode_inverse"])
        {
            SDL_DestroyTexture(textures["mode_inverse"]);
        }
        textures["mode_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        if (!textures["mode_inverse"])
        {
            cerr << "Erreur SDL_CreateTextureFromSurface mode_inverse: " << SDL_GetError() << endl;
        }
        else
        {
            ordreTextures.push_back("mode_inverse");
        }
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/parametres.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load parametres.png: " << IMG_GetError() << endl;
    }
    else
    {
        if (textures["parametres"])
        {
            SDL_DestroyTexture(textures["parametres"]);
        }
        textures["parametres"] = SDL_CreateTextureFromSurface(renderer, surface);
        if (!textures["parametres"])
        {
            cerr << "Erreur SDL_CreateTextureFromSurface parametres: " << SDL_GetError() << endl;
        }
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/parametres_nuit.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load parametres_nuit.png: " << IMG_GetError() << endl;
    }
    else
    {
        if (textures["parametres_nuit"])
        {
            SDL_DestroyTexture(textures["parametres"]);
        }
        textures["parametres_nuit"] = SDL_CreateTextureFromSurface(renderer, surface);
        if (!textures["parametres_nuit"])
        {
            cerr << "Erreur SDL_CreateTextureFromSurface parametres_nuit: " << SDL_GetError() << endl;
        }
        SDL_FreeSurface(surface);
    }
}

void AffichageMenu::render(const vector<SDL_Rect> &boutons, const Parametres &parametres)
{
    if (parametres.getTheme() == 0)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    for (unsigned int i = 0; i < boutons.size() && i < ordreTextures.size(); ++i)
    {
        SDL_RenderCopy(renderer, textures[ordreTextures[i]], nullptr, &boutons[i]);
    }
    if (parametres.getTheme() == 0)
        SDL_RenderCopy(renderer, textures["parametres"], nullptr, &boutonParametres);
    if (parametres.getTheme() == 1)
        SDL_RenderCopy(renderer, textures["parametres_nuit"], nullptr, &boutonParametres);

    SDL_RenderPresent(renderer);
}

vector<SDL_Rect> AffichageMenu::calculerBoutons()
{
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    int boutonLargeur = windowWidth / 3;
    int boutonHauteur = windowHeight / 10;
    int y = windowHeight / 5;
    const int spacing = boutonHauteur + windowHeight / 18;
    int parametres_x = windowWidth * 0.9;
    int parametres_y = windowHeight * 0.07;
    int tailleBouton_x = windowWidth / 18;
    int tailleBouton_y = windowHeight / 18;

    vector<SDL_Rect> boutons;
    for (unsigned int i = 0; i < ordreTextures.size(); ++i)
    {

        SDL_Rect rect = {
            (windowWidth - boutonLargeur) / 2,
            y,
            boutonLargeur,
            boutonHauteur};
        boutons.push_back(rect);
        y += spacing;
    }
    boutonParametres = {parametres_x, parametres_y, tailleBouton_x, tailleBouton_y};

    return boutons;
}

void AffichageMenu::freeTextures()
{
    for (auto &pair : textures)
    {
        if (pair.second)
        {
            SDL_DestroyTexture(pair.second);
        }
    }
    textures.clear();
}

void AffichageMenu::reset()
{
    // Version am�lior�e avec v�rification des refs
    if (!textures.empty())
    {
        for (auto &[key, texture] : textures)
        {
            if (texture && renderer)
            { // V�rification cruciale
                SDL_DestroyTexture(texture);
            }
        }
        textures.clear();
    }
    ordreTextures.clear();

    // loadTextures();
}

const SDL_Rect &AffichageMenu::getBoutonParametres() const { return boutonParametres; }