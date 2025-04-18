#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include "AffichageNiveau.h"
#include "Niveau.h"
#include "Parametres.h"
#include "Audio.h"
#include <iostream>
#include <cassert> // Pour les assertions

using namespace std;

// Constructeur
Niveau::Niveau(SDL_Window *window, SDL_Renderer *renderer, const Parametres &parametres)
    : window(window),
      renderer(renderer),
      parametres(parametres),
      choix(0)
{
}

// Destructeur
Niveau::~Niveau()
{
}

// Méthode pour gérer le menu de sélection du niveau
void Niveau::choisirNiveau()
{
    AffichageNiveau affichageNiveau(renderer);
    SDL_Event event;
    bool quitter = false;
    bool pleinEcran = false;
    int windowWidth, windowHeight;
    int lastWindowWidth = -1, lastWindowHeight = -1;
    vector<SDL_Rect> boutons;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    if (windowWidth < 1125 && windowHeight < 1300)
    {
        SDL_SetWindowSize(window, 512, 640); // Taille d'écran plus petite
    }
    else
    {
        pleinEcran = true;
    }

    while (!quitter)
    {
        SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

        // Recalculer les boutons seulement si la taille de la fenêtre a changé
        if (windowWidth != lastWindowWidth || windowHeight != lastWindowHeight)
        {
            boutons = affichageNiveau.calculerBoutons();
            lastWindowWidth = windowWidth;
            lastWindowHeight = windowHeight;
        }

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                choix = 0;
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
                if (SDL_PointInRect(&clic, &affichageNiveau.getBoutonRevenirArriere()))
                {
                    choix = 6;
                    if (parametres.getSon())
                        audio.jouerSon("clic");
                    quitter = true;
                }
                else
                {

                    for (unsigned int i = 0; i < boutons.size(); ++i)
                    {
                        const SDL_Rect &bouton = boutons[i];

                        if (x >= bouton.x && x <= bouton.x + bouton.w &&
                            y >= bouton.y && y <= bouton.y + bouton.h)
                        {
                            switch (i + 1)
                            {
                            case 1:
                                cout << "Niveau Facile selectionn�" << endl;
                                if (parametres.getSon())
                                    audio.jouerSon("clic");
                                choix = 1;
                                quitter = true;
                                break;

                            case 2:
                                cout << "Niveau Moyen selectionne" << endl;
                                if (parametres.getSon())
                                    audio.jouerSon("clic");
                                choix = 2;
                                quitter = true;
                                break;

                            case 3:
                                cout << "Niveau Difficile selectionne" << endl;
                                if (parametres.getSon())
                                    audio.jouerSon("clic");
                                choix = 3;
                                quitter = true;
                                break;

                            default:
                                break;
                            }
                            break;
                        }
                    }
                }
            }
        }

        affichageNiveau.render(boutons, parametres);
    }
}

// Fonction pour basculer entre le mode plein écran et le mode fenêtre
void Niveau::basculerPleinecran()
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

// Retourner le choix de l'utilisateur (niveau sélectionné)
int Niveau::getChoix() const { return choix; }