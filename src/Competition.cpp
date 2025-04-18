#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>
#include "AffichageCompetition.h"
#include "Competition.h"
#include "Parametres.h"
#include "Audio.h"
#include <iostream>
#include <cassert> // Pour les assertions

using namespace std;

// Constructeur : initialise la fenêtre, le renderer, les paramètres et le choix par défaut
Competition::Competition(SDL_Window *window, SDL_Renderer *renderer, const Parametres &parametres)
    : window(window),
      renderer(renderer),
      parametres(parametres),
      choix(0) // 0 indique aucun choix effectué
{
}

// Destructeur : aucune ressource propre à libérer ici
Competition::~Competition()
{
}

// Affiche l'écran de sélection de la durée et gère les interactions
void Competition::choisirTemps()
{
    // Affichage et gestion des événements pour la sélection du temps
    AffichageCompetition affichageCompetition(renderer);
    SDL_Event event;
    bool quitter = false;    // Flag pour quitter la boucle
    bool pleinEcran = false; // Indique si la fenêtre est en plein écran
    int windowWidth, windowHeight;
    int lastWindowWidth = -1, lastWindowHeight = -1; // Pour détecter les redimensionnements
    vector<SDL_Rect> boutons;

    // Récupère la taille initiale de la fenêtre
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    // Si la fenêtre est petite, on la redimensionne pour l'affichage des boutons
    if (windowWidth < 1125 && windowHeight < 1300)
    {
        SDL_SetWindowSize(window, 512, 640);
    }
    else
    {
        pleinEcran = true;
    }

    // Boucle principale d'affichage et d'attente des événements
    while (!quitter)
    {
        SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

        // Recalculer la position des boutons si la taille de la fenêtre a changé
        if (windowWidth != lastWindowWidth || windowHeight != lastWindowHeight)
        {
            boutons = affichageCompetition.calculerBoutons();
            lastWindowWidth = windowWidth;
            lastWindowHeight = windowHeight;
        }

        // Traitement des événements SDL
        while (SDL_PollEvent(&event))
        {
            switch (event.type)
            {
            case SDL_QUIT:
                // L'utilisateur ferme la fenêtre
                choix = 0;
                quitter = true;
                break;

            case SDL_KEYDOWN:
                // Touche pressée : gestion de F11 pour plein écran
                if (event.key.keysym.sym == SDLK_F11)
                {
                    basculerPleinecran();
                }
                break;

            case SDL_WINDOWEVENT:
                // Si la fenêtre a été redimensionnée en mode plein écran, on la restaure
                if (event.window.event == SDL_WINDOWEVENT_RESIZED && pleinEcran)
                {
                    SDL_SetWindowSize(window, 512, 640);
                    pleinEcran = false;
                }
                break;

            case SDL_MOUSEBUTTONDOWN:
                // Clic gauche
                if (event.button.button == SDL_BUTTON_LEFT)
                {
                    int x = event.button.x;
                    int y = event.button.y;
                    SDL_Point clic = {x, y};

                    // Vérifier si l'utilisateur clique sur la flèche de retour
                    if (SDL_PointInRect(&clic, &affichageCompetition.getBoutonRevenirArriere()))
                    {
                        choix = 6; // Code pour revenir en arrière
                        if (parametres.getSon())
                            audio.jouerSon("clic");
                        quitter = true;
                    }
                    else
                    {
                        // Vérifier si le clic correspond à l'un des boutons de temps
                        for (unsigned int i = 0; i < boutons.size(); ++i)
                        {
                            const SDL_Rect &bouton = boutons[i];
                            if (x >= bouton.x && x <= bouton.x + bouton.w &&
                                y >= bouton.y && y <= bouton.y + bouton.h)
                            {
                                // En fonction du bouton cliqué, on choisit un temps
                                switch (i + 1)
                                {
                                case 1:
                                    cout << "1 minute!" << endl;
                                    choix = 1;
                                    break;
                                case 2:
                                    cout << "3 minutes!" << endl;
                                    choix = 2;
                                    break;
                                case 3:
                                    cout << "5 minutes" << endl;
                                    choix = 3;
                                    break;
                                default:
                                    break;
                                }
                                // Joue un son de clic si activé
                                if (parametres.getSon())
                                    audio.jouerSon("clic");

                                quitter = true;
                                break;
                            }
                        }
                    }
                }
                break;

            default:
                break;
            }
        }

        // Mise à jour de l'affichage des boutons
        affichageCompetition.render(boutons, parametres);
    }
}

// Bascule entre plein écran et mode fenêtre
void Competition::basculerPleinecran()
{
    Uint32 flags = SDL_GetWindowFlags(window);
    if (flags & SDL_WINDOW_FULLSCREEN_DESKTOP)
    {
        SDL_SetWindowFullscreen(window, 0); // Quitter le plein écran
        cout << "Passage en mode fenêtré" << endl;
    }
    else
    {
        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP); // Activer le plein écran
        cout << "Passage en plein écran" << endl;
    }
}

// Accesseur : retourne le dernier choix effectué par l'utilisateur
int Competition::getChoix() const
{
    return choix;
}