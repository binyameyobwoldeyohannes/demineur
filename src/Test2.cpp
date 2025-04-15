#define SDL_MAIN_HANDLED
#include "Affichage.h"
#include "AffichageParametresMenu.h"
#include "AffichageFin.h"



#include "Grille.h"
#include "Cellule.h"
#include "Parametres.h"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <SDL2/SDL_ttf.h>



using namespace std;

int main(void) {

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        cerr << "Erreur SDL_Init: " << SDL_GetError() << endl;
    }
    // Initialiser SDL_image pour supporter PNG

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        cerr << "Erreur IMG_Init: " << IMG_GetError() << endl;
    }
    // Initialisation de SDL_ttf
    if (TTF_Init() == -1)
    {
        cerr << "Erreur lors de l'initialisation de SDL_ttf: " << TTF_GetError() << endl;
    }
    // Création de la fenêtre
    SDL_Window* window = SDL_CreateWindow("Demineur",
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              512, 640, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window)
    {
        cerr << "Erreur lors de la creation de la fenetre: " << SDL_GetError() << endl;
    }

    // Création du renderer
    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
    {
        cerr << "Erreur lors de la creation du renderer: " << SDL_GetError() << endl;
    }
    // Cr\u00e9er une instance d'Affichage
    /* Affichage affichage (renderer);
    AffichagePersonalisation affichagePersonalisation (renderer);
    AffichageFin affichageFin (renderer);*/
    AffichageParametresMenu affichageParametresMenu(renderer);

    // Cr\u00e9er une grille de test (exemple : 10x10 avec 10 mines)
   /* Grille grille(16, 16, 30);
    // G\u00e9n\u00e9rer les mines en excluant la case (0,0)
    grille.genererMines(8, 8);
    grille.revelerCase(8,8);
    grille.basculerDrapeau(2,2);
    grille.revelerCase(8,7);

    int a=80;
    bool gagner=false;
    affichagePersonalisation.render(grille);
    SDL_Delay(1000);
    grille.incrementationGrille(27,1,3000);
    affichagePersonalisation.render(grille); */
    Parametres parametres;
    affichageParametresMenu.render(parametres);
    SDL_Delay(1000);
    parametres.setTheme(1);
    parametres.setSon(true);
    parametres.setSecondeChance(false);



    // Utiliser la fonction render() d'Affichage pour dessiner la grille
   /* affichage.render(grille);
    SDL_Delay(1000);

    grille.revelerCase(0,0);
     affichage.render(grille); */

    // Attendre qu'un utilisateur ferme la fen\u00eatre (boucle d'\u00e9v\u00e9nements simple)
    SDL_Event e;
    bool quit = false;
    while (!quit) {
        while (SDL_PollEvent(&e) != 0) {
            if (e.type == SDL_QUIT) {
                        if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
                quit = true;
            }
                /*affichagePersonalisation.render(grille);
                affichage.render(grille);
                affichageFin.render(grille,gagner,a);*/
                affichageParametresMenu.render(parametres);


        }
        // On peut ajouter un court délai pour limiter l'utilisation CPU
        /* SDL_Delay(16); */
    }



    return 0;
}
