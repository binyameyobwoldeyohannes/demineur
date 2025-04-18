#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include "AffichageMenu.h"
#include "Audio.h"
#include "Menu.h"
#include "Parametres.h"
#include <iostream>
#include <cassert>  // Pour les assertions


using namespace std;

// Constructeur de la classe Menu
Menu::Menu(SDL_Window* window, SDL_Renderer* renderer,const Parametres & parametres)
     : window(window),           // Initialisation de la fenêtre SDL
      renderer(renderer),       // Initialisation du renderer SDL
      parametres(parametres),   // Initialisation des paramètres du jeu
      choix(0)                   // Initialisation du choix de l'utilisateur à 0 (aucune option sélectionnée)
{
}

// Destructeur 
Menu::~Menu()
{
}

// Méthode permettant de gérer l'affichage et les interactions du menu
void Menu::choisirMenu()
{
    SDL_Event event;            // Événement pour capturer les actions de l'utilisateur
    bool quitter = false;       // Variable pour savoir si on doit quitter le menu
    bool pleinEcran = false;    // Variable indiquant si le jeu est en plein écran

    AffichageMenu affichageMenu(renderer);
//std::unique_ptr<AffichageMenu> affichageMenu = std::make_unique<AffichageMenu>(renderer);

    int windowWidth, windowHeight;         // Variables pour la largeur et la hauteur de la fenêtre
    int lastWindowWidth = -1, lastWindowHeight = -1; // Variables pour mémoriser la taille de la fenêtre précédente
    vector<SDL_Rect> boutons;              // Liste des boutons à afficher dans le menu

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

        // Recalculer les boutons seulement si la taille de la fenêtre a changé
        if (windowWidth != lastWindowWidth || windowHeight != lastWindowHeight)
        {
            boutons = affichageMenu.calculerBoutons();
            lastWindowWidth = windowWidth;
            lastWindowHeight = windowHeight;
        }

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                choix=0;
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
                if (SDL_PointInRect(&clic, &affichageMenu.getBoutonParametres()))
                {
                    if (parametres.getSon()) audio.jouerSon("clic");
                    choix=6;
                    quitter=true;
                }
                else{

                for (unsigned int i = 0; i < boutons.size(); ++i)
                {
                    const SDL_Rect& bouton = boutons[i];

                    if (x >= bouton.x && x <= bouton.x + bouton.w &&
                        y >= bouton.y && y <= bouton.y + bouton.h)
                    {
                        switch (i + 1)
                        {
                        case 1:
                            cout << "Mode Classique sélectionné" << endl;
                            if (parametres.getSon()) audio.jouerSon("clic");
                            choix=1;
                            quitter = true;
                            break;
                        case 2:
                            cout << "Mode Personnalisation sélectionné" << endl;
                            if (parametres.getSon()) audio.jouerSon("clic");
                            choix=2;
                            quitter = true;
                            break;
                        case 3:
                            cout << "Mode Intelligent sélectionné" << endl;
                            if (parametres.getSon()) audio.jouerSon("clic");
                            choix=3;
                            quitter = true;
                            break;
                        case 4:
                            cout << "Mode Compétition sélectionné" << endl;
                            if (parametres.getSon()) audio.jouerSon("clic");
                            choix=4;
                            quitter = true;
                            break;
                        case 5:
                            cout << "Mode Inverse sélectionné" << endl;
                            if (parametres.getSon()) audio.jouerSon("clic");
                            choix=5;
                            quitter = true;
                            break;
                        default:
                            break;
                        }
                        break;
                    }
                }}
            }
        }

        affichageMenu.render(boutons,parametres);

    }


}

// Méthode permettant de basculer entre le mode plein écran et le mode fenêtre
void Menu::basculerPleinecran()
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

// Méthode d'accès pour obtenir le choix effectué par l'utilisateur
int Menu:: getChoix() const {return choix;}