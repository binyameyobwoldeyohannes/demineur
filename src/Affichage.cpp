#include "Affichage.h"
#include "Cellule.h"
#include "Grille.h"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

using namespace std;

//
// Constructeur
//
Affichage::Affichage(SDL_Renderer* r)
    : renderer(r),font(nullptr), startTime(0),chrono(false)
{
    // Charger la police
    font = TTF_OpenFont("data/arial.ttf", 24);
    if (!font)
    {
        cerr << "Erreur lors du chargement de la police: " << TTF_GetError() << endl;
    }



    // Charger les textures
    loadTextures();
}

//
// Destructeur
//
Affichage::~Affichage()
{
    freeTextures();
    if (font) TTF_CloseFont(font);
    TTF_Quit();

}

//
// Charge les textures nécessaires
//
void Affichage::loadTextures()
{
    // Exemple de chargement de texture pour la case couverte
    SDL_Surface* surface = IMG_Load("data/case_couverte.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_couverte.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_couverte"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    // Texture pour la case révélée (fond)
    surface = IMG_Load("data/case_revelee_0_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_0_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_0_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_1_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_1_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_1_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_2_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_2_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_2_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_3_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_3_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_3_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_4_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_4_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_4_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_5_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_5_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_5_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_6_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_6_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_6_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_7_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_7_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_7_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_8_voisins.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_8_voisins.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_8_voisins"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    // Texture pour la mine
    surface = IMG_Load("data/mine.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mine.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mine"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

    }

    surface = IMG_Load("data/mine_apres_touche.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mine_apres_touche.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mine_apres_touche"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);

    }


    // Texture pour le drapeau
    surface = IMG_Load("data/drapeau.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load drapeau.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["drapeau"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/drapeau_mal_placee.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load drapeau_mal_placee.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["drapeau_mal_placee"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    // Vous pouvez ajouter d'autres textures pour les chiffres, etc.
}

//

void Affichage::renderText(const string &text, int x, int y, SDL_Color color)
{
    SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), color);
    if (!surface)
    {
        cerr << "Erreur lors de la création du texte: " << TTF_GetError() << endl;
        return;
    }
    textures["affichage_texte"] = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_Rect dest = {x, y, surface->w, surface->h};
    SDL_FreeSurface(surface);
    SDL_RenderCopy(renderer, textures["affichage_texte"], nullptr, &dest);
}
// Rendu de la grille
//
void Affichage::render(const Grille &grille)
{
    SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    SDL_RenderClear(renderer);

    const int celluleLargeur = 32;
    const int celluleHauteur = 32;


    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            SDL_Rect dest = {x * celluleLargeur,y * celluleHauteur, celluleLargeur, celluleHauteur };

            if (!grille.estDevoilee(x, y))
            {
                // Si la case n'est pas révélée, afficher la case couverte
                if (grille.aDrapeau(x, y))
                {
                    SDL_RenderCopy(renderer, textures["drapeau"], nullptr, &dest);
                }
                else
                {
                    SDL_RenderCopy(renderer, textures["case_couverte"], nullptr, &dest);
                }
            }
            else
            {
                // La case est révélée
                if (grille.contientMine(x, y))
                {
                    // Afficher une mine
                    if (grille.getXMineTouchee() == x && grille.getYMineTouchee() == y)
                    {
                        SDL_RenderCopy(renderer, textures["mine"], nullptr, &dest);
                    }
                    else
                    {
                        SDL_RenderCopy(renderer, textures["mine_apres_touche"], nullptr, &dest);
                    }

                    for (int k = 0; k < grille.getHauteur(); ++k)
                    {
                        for (int l = 0; l < grille.getLargeur(); ++l)
                        {
                            SDL_Rect destMalPlace = {l * celluleLargeur,k * celluleHauteur, celluleLargeur, celluleHauteur };

                            if(!grille.contientMine(l,k) && grille.aDrapeau(l,k))
                                SDL_RenderCopy(renderer, textures["drapeau_mal_placee"], nullptr, &destMalPlace);


                        }
                    }


                }
                else
                {

                    if (grille.getAdjacentMines(x,y)==0)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_0_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==1)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_1_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==2)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_2_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==3)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_3_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==4)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_4_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==5)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_5_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==6)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_6_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==7)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_7_voisins"], nullptr, &dest);
                    }
                    if (grille.getAdjacentMines(x,y)==8)
                    {
                        SDL_RenderCopy(renderer, textures["case_revelee_8_voisins"], nullptr, &dest);
                    }
                }
            }
        }
    }
    SDL_Color noir = {0, 0, 0, 255};
    int elapsedTime = 0;
    if (chrono)
    {
        elapsedTime = (SDL_GetTicks() - startTime) / 1000;
    }
    renderText("Temps: " + to_string(elapsedTime) + "s", 10, grille.getHauteur() * celluleHauteur + 10, noir);
    int score_max=grille.getHauteur()*grille.getLargeur()-grille.getNombreMines();
    renderText("Score: " + to_string(grille.getNbCasesRevelee())+ "/" +to_string(score_max), 200, grille.getHauteur() * celluleHauteur + 10, noir);
    renderText("Drapeaux restants: " + to_string(grille.getNbDrapeauRestant()), 400, grille.getHauteur() * celluleHauteur + 10, noir);
    // Présenter le rendu à l'écran
    SDL_RenderPresent(renderer);

}



//
// Libère les textures chargées
//
void Affichage::freeTextures()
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


void Affichage::startChrono()
{
    if (!chrono)
    {
        startTime = SDL_GetTicks();
        chrono = true;
    }
}
