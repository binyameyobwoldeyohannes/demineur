#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include "AffichageParametresMenu.h"
#include "ParametresMenu.h"
#include "Parametres.h"
#include "Audio.h"
#include <iostream>
#include <cassert> // Pour les assertions

using namespace std;

ParametresMenu::ParametresMenu(SDL_Window *window, SDL_Renderer *renderer, Parametres &parametres)
    : window(window),
      renderer(renderer),
      parametres(parametres),
      choixRevenir(false)
{
}

// Destructeur
ParametresMenu::~ParametresMenu()
{
}

// Pour permettre de choisir les paramètres dans le menu
void ParametresMenu::choisirParametres()
{
    SDL_Event event;
    bool quitter = false;
    bool pleinEcran = false;
    AffichageParametresMenu affichageParametresMenu(renderer);

    int windowWidth, windowHeight;

    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    if (windowWidth < 1125 && windowHeight < 1300)
    {
        SDL_SetWindowSize(window, 512, 640);
    }
    else
    {
        pleinEcran = true;
    }

    while (!quitter)
    {
        SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                quitter = true;
            }
            else if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_F11)
                {
                    basculerPleinecran();
                }
            }
            else if (event.type == SDL_WINDOWEVENT)
            {
                if (event.window.event == SDL_WINDOWEVENT_RESIZED)
                {
                    if (pleinEcran)
                    {
                        SDL_SetWindowSize(window, 512, 640);
                        pleinEcran = false;
                    }
                }
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
            {
                int x, y;
                SDL_GetMouseState(&x, &y);
                SDL_Point clic = {x, y};

                // Gestion compl�te de tous les boutons

                // Pour le theme graphique :

                if (parametres.getTheme() == 0)
                {
                    if (SDL_PointInRect(&clic, &affichageParametresMenu.getActiverModeNuit()))
                    {
                        if (parametres.getSon())
                            audio.jouerSon("clic");
                        parametres.setTheme(1);
                    }
                }
                else
                {
                    if (SDL_PointInRect(&clic, &affichageParametresMenu.getDesactiverModeNuit()))
                    {
                        if (parametres.getSon())
                            audio.jouerSon("clic");
                        parametres.setTheme(0);
                    }
                }
                // Pour le son :
                if (parametres.getSon())
                {
                    if (SDL_PointInRect(&clic, &affichageParametresMenu.getDesactiverSon()))
                    {
                        parametres.setSon(false);
                    }
                }
                else
                {
                    if (SDL_PointInRect(&clic, &affichageParametresMenu.getActiverSon()))
                    {
                        audio.jouerSon("clic");
                        parametres.setSon(true);
                    }
                }

                // Pour la seconde chance :
                if (parametres.getSecondeChance())
                {
                    if (SDL_PointInRect(&clic, &affichageParametresMenu.getDesactiverSecondeChance()))
                    {
                        if (parametres.getSon())
                            audio.jouerSon("clic");
                        parametres.setSecondeChance(false);
                    }
                }
                else
                {
                    if (SDL_PointInRect(&clic, &affichageParametresMenu.getActiverSecondeChance()))
                    {
                        if (parametres.getSon())
                            audio.jouerSon("clic");
                        parametres.setSecondeChance(true);
                    }
                }

                if (SDL_PointInRect(&clic, &affichageParametresMenu.getBoutonRevenirArriere()))
                {
                    choixRevenir = true;
                    if (parametres.getSon())
                        audio.jouerSon("clic");
                    quitter = true;
                }
            }
        }

        affichageParametresMenu.render(parametres);
    }
    parametres.save();
}

// Gère le changement de mode de la fenêtre entre plein écran et mode
void ParametresMenu::basculerPleinecran()
{
    Uint32 flags = SDL_GetWindowFlags(window);
    if (flags & SDL_WINDOW_FULLSCREEN_DESKTOP)
    {
        // Sortir du plein �cran
        SDL_SetWindowFullscreen(window, 0);
        cout << "Passage en mode fen�tr�" << endl;
    }
    else
    {
        // Repasser en plein �cran
        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
        cout << "Passage en plein �cran" << endl;
    }
}

// Getter pour le choix de revenir en arrière
bool ParametresMenu::getChoixRevenir() const
{
    return choixRevenir;
}