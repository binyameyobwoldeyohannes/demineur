#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include "AffichagePersonalisation.h"
#include "Personalisation.h"
#include "Parametres.h"
#include "Grille.h"
#include "Cellule.h"
#include "Audio.h"
#include <iostream>
#include <cassert>  // Pour les assertions


using namespace std;

// Constructeur 
Personalisation::Personalisation(SDL_Window* window, SDL_Renderer* renderer,Parametres & parametres)
    : window(window),
      renderer(renderer),
      parametres(parametres),
      choixLargeur(-1),
      choixHauteur(-1),
      choixMines(-1),
      choixRevenir(false)
{
}

// Destructeur
Personalisation::~Personalisation()
{
}

// Gérer la personnalisation du jeu
void Personalisation::choisirPersonalisation()
{
    SDL_Event event;
    bool quitter = false;
    bool pleinEcran = false;
    Grille grille(9,9,10);
    AffichagePersonalisation affichagePersonalisation (renderer);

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
                choixLargeur=-1;
                choixHauteur=-1;
                choixMines=-1;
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
                // Largeur
                if (SDL_PointInRect(&clic, &affichagePersonalisation.getMoins10_L()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(-10, 0, 0);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getMoins1_L()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(-1, 0, 0);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getPlus1_L()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(1, 0, 0);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getPlus10_L()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(10, 0, 0);
                }

                // Hauteur
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getMoins10_H()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, -10, 0);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getMoins1_H()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, -1, 0);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getPlus1_H()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 1, 0);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getPlus10_H()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 10, 0);
                }

                // Mines
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getMoins100_M()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 0, -100);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getMoins10_M()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 0, -10);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getMoins1_M()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 0, -1);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getPlus1_M()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 0, 1);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getPlus10_M()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 0, 10);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getPlus100_M()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    grille.incrementationGrille(0, 0, 100);
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getBoutonRevenirArriere()))
                {
                    choixRevenir=true;
                    if (parametres.getSon()) audio.jouerSon("clic");
                    quitter=true;
                }
                // Bouton Jouer
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getJouer()))
                {
                    choixLargeur = grille.getLargeur();
                    choixHauteur = grille.getHauteur();
                    choixMines = grille.getNombreMines();
                    if (parametres.getSon()) audio.jouerSon("clic");
                    quitter = true;
                }
                else if (SDL_PointInRect(&clic, &affichagePersonalisation.getCharger()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    parametres.load();
                    choixLargeur = parametres.getTailleGrille().first;
                    choixHauteur = parametres.getTailleGrille().second;
                    choixMines = parametres.getNbMines();
                    grille = Grille(choixLargeur, choixHauteur, choixMines);
                }

            }
        }

        affichagePersonalisation.render(grille,parametres);

    }


}

// Pour basculer entre le plein écran et le mode fenêtre
void Personalisation::basculerPleinecran()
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

// Getters pour récupérer les choix de la personnalisation
int Personalisation:: getChoixLargeur() const {return choixLargeur;}
int Personalisation:: getChoixHauteur() const {return choixHauteur;}
int Personalisation:: getChoixMines() const {return choixMines;}
bool Personalisation:: getChoixRevenir() const {return choixRevenir;}