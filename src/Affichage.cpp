#include "Affichage.h"
#include "Cellule.h"
#include "Grille.h"
#include "Parametres.h"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

using namespace std;

// Constructeur
Affichage::Affichage(SDL_Renderer *r)
    : renderer(r),
      font(nullptr),
      chrono(false),
      elapsedTime(-1),
      ancienneLargeurFenetre(-1),
      ancienneHauteurFenetre(-1),
      ancienneGrilleLargeur(-1),
      ancienneGrilleHauteur(-1),
      celluleLargeur(0),
      celluleHauteur(0),
      marge(0),
      iconSize(0),
      iconSize_y(0),
      haut_y(0),
      horloge_x(0),
      drapeau_x(0),
      son_x(0),
      ancienneLargeurFenetrePos(0),
      ancienneHauteurFenetrePos(0),
      scoreTexte_x(0),
      horlogeTexte_x(0),
      drapeauTexte_x(0),
      activerSon({0, 0, 0, 0}),
      desactiverSon({0, 0, 0, 0}),
      dest_drapeau({0, 0, 0, 0})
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

// Destructeur
Affichage::~Affichage()
{
    freeTextures();
    if (font)
    {
        TTF_CloseFont(font);
        font = nullptr;
    }
}

// Charge les textures n�cessaires
void Affichage::loadTextures()
{

    SDL_Surface *surface = IMG_Load("data/case_couverte.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_couverte.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_couverte"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_couverte_nuit.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_couverte_nuit.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_couverte_nuit"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    // Texture pour la case r�v�l�e (fond)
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
    surface = IMG_Load("data/case_revelee_0_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_0_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_0_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_1_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_1_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_1_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_2_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_2_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_2_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_3_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_3_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_3_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_4_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_4_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_4_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_5_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_5_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_5_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_6_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_6_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_6_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_7_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_7_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_7_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/case_revelee_8_voisins_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load case_revelee_8_voisins_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["case_revelee_8_voisins_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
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

    surface = IMG_Load("data/drapeau_nuit.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load drapeau_nuit.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["drapeau_nuit"] = SDL_CreateTextureFromSurface(renderer, surface);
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

    surface = IMG_Load("data/horloge.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load horloge.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["horloge"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/horloge_nuit.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load horloge_nuit.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["horloge_nuit"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/drapeau_restants.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load drapeau_restants.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["drapeau_restants"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/drapeau_restants_nuit.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load drapeau_restants_nuit.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["drapeau_restants_nuit"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/activer_son.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load activer_son.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["activer_son"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/desactiver_son.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load desactiver_son.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["desactiver_son"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/mine_inverse.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load mine_inverse.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["mine_inverse"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
}

void Affichage::renderText(const string &text, int x, int y, SDL_Color color)
{
    if (!font)
    {
        cerr << "Erreur lors du chargement de la police: " << endl;
        return;
    }

    SDL_Surface *surface = TTF_RenderText_Solid(font, text.c_str(), color);
    if (!surface)
    {
        cerr << "Erreur creation surface texte: " << TTF_GetError() << endl;
        return;
    }

    int textWidth = surface->w;
    int textHeight = surface->h;

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture)
    {
        cerr << "Erreur creation texture texte: " << SDL_GetError() << endl;
        return;
    }

    SDL_Rect dest = {x, y, textWidth, textHeight};
    SDL_RenderCopy(renderer, texture, nullptr, &dest);
    SDL_DestroyTexture(texture); // Clean up texture
}

// Rendu de la grille
void Affichage::render(const Grille &grille, const Parametres &parametres)
{
    // Effacer l'�cran avec une couleur de fond
    if (parametres.getTheme() == 0)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Dimensions d'une cellule
    calculerDimensionsCellules(grille);
    if (parametres.getModeJeu() == 4 && parametres.getTempsDifficulte() == 1)
        elapsedTime = 60;
    else if (parametres.getModeJeu() == 4 && parametres.getTempsDifficulte() == 2)
        elapsedTime = 180;
    else if (parametres.getModeJeu() == 4 && parametres.getTempsDifficulte() == 3)
        elapsedTime = 300;
    else
        elapsedTime = 0;
    if (chrono)
    {

        if (parametres.getModeJeu() == 4)
            elapsedTime -= (SDL_GetTicks() - startTime) / 1000;
        else
            elapsedTime = (SDL_GetTicks() - startTime) / 1000;
    }

    mettreAJourPos(grille);
    int score_max = grille.getHauteur() * grille.getLargeur() - grille.getNombreMines();

    SDL_Color noir = {0, 0, 0, 255};
    SDL_Color blanc = {255, 255, 255, 255};
    // ===== Horloge =====
    SDL_Rect dest_horloge = {horloge_x, haut_y, iconSize, iconSize_y};
    // ===== Drapeaux Restants =====
    dest_drapeau = {drapeau_x, haut_y, iconSize, iconSize_y};
    if (parametres.getTheme() == 0)
    {
        SDL_RenderCopy(renderer, textures["horloge"], nullptr, &dest_horloge);
        renderText(to_string(elapsedTime) + "s", horlogeTexte_x, haut_y + iconSize_y / 4, noir);

        // ===== Score =====
        if (parametres.getModeJeu() == 5)
        {
            renderText("Score: " + to_string(grille.getNbMinesRevelee()) + "/" + to_string(grille.getNombreMines()),
                       scoreTexte_x, haut_y + iconSize_y / 4, noir);
        }
        else
        {
            renderText("Score: " + to_string(grille.getNbCasesRevelee()) + "/" + to_string(score_max),
                       scoreTexte_x, haut_y + iconSize_y / 4, noir);
        }

        SDL_RenderCopy(renderer, textures["drapeau_restants"], nullptr, &dest_drapeau);
        if (parametres.getModeJeu() == 5)
        {
            renderText(to_string(grille.getNbDrapeauRestantInverse()), drapeauTexte_x, haut_y + iconSize_y / 4, noir);
        }
        else
        {
            if (grille.getXMineTouchee() != -1)
                renderText(to_string(grille.getNbDrapeauRestant() - 1), drapeauTexte_x, haut_y + iconSize_y / 4, noir);
            else
                renderText(to_string(grille.getNbDrapeauRestant()), drapeauTexte_x, haut_y + iconSize_y / 4, noir);
        }
    }

    else if (parametres.getTheme() == 1)
    {
        SDL_RenderCopy(renderer, textures["horloge_nuit"], nullptr, &dest_horloge);
        renderText(to_string(elapsedTime) + "s", horlogeTexte_x, haut_y + iconSize_y / 4, blanc);

        // ===== Score =====
        if (parametres.getModeJeu() == 5)
        {
            renderText("Score: " + to_string(grille.getNbMinesRevelee()) + "/" + to_string(grille.getNombreMines()),
                       scoreTexte_x, haut_y + iconSize_y / 4, blanc);
        }
        else
        {
            renderText("Score: " + to_string(grille.getNbCasesRevelee()) + "/" + to_string(score_max),
                       scoreTexte_x, haut_y + iconSize_y / 4, blanc);
        }

        SDL_RenderCopy(renderer, textures["drapeau_restants_nuit"], nullptr, &dest_drapeau);
        if (parametres.getModeJeu() == 5)
        {
            renderText(to_string(grille.getNbDrapeauRestantInverse()), drapeauTexte_x, haut_y + iconSize_y / 4, blanc);
        }
        else
        {
            if (grille.getXMineTouchee() != -1)
                renderText(to_string(grille.getNbDrapeauRestant() - 1), drapeauTexte_x, haut_y + iconSize_y / 4, blanc);
            else
                renderText(to_string(grille.getNbDrapeauRestant()), drapeauTexte_x, haut_y + iconSize_y / 4, blanc);
        }
    }

    // ===== Param�tres
    activerSon = {son_x, haut_y, iconSize, iconSize_y};
    desactiverSon = {son_x, haut_y, iconSize, iconSize_y};

    if (parametres.getSon())
        SDL_RenderCopy(renderer, textures["desactiver_son"], nullptr, &desactiverSon);
    else
        SDL_RenderCopy(renderer, textures["activer_son"], nullptr, &activerSon);

    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            SDL_Rect dest = {x * celluleLargeur, y * celluleHauteur + marge, celluleLargeur, celluleHauteur};

            if (!grille.estDevoilee(x, y))
            {
                // Si la case n'est pas r�v�l�e, afficher la case couverte
                if (grille.aDrapeau(x, y))
                {
                    if (parametres.getTheme() == 0)
                        SDL_RenderCopy(renderer, textures["drapeau"], nullptr, &dest);
                    else if (parametres.getTheme() == 1)
                        SDL_RenderCopy(renderer, textures["drapeau_nuit"], nullptr, &dest);
                }
                else
                {
                    if (parametres.getTheme() == 0)
                        SDL_RenderCopy(renderer, textures["case_couverte"], nullptr, &dest);
                    else if (parametres.getTheme() == 1)
                        SDL_RenderCopy(renderer, textures["case_couverte_nuit"], nullptr, &dest);
                }
            }
            else
            {

                // La case est r�v�l�e
                if (grille.contientMine(x, y))
                // Afficher une mine
                {
                    if (parametres.getModeJeu() == 5)
                    {
                        SDL_RenderCopy(renderer, textures["mine_inverse"], nullptr, &dest);
                    }
                    else
                    {
                        if (grille.getXMineTouchee() == x && grille.getYMineTouchee() == y)
                        {
                            SDL_RenderCopy(renderer, textures["mine"], nullptr, &dest);
                        }
                        else
                        {
                            SDL_RenderCopy(renderer, textures["mine_apres_touche"], nullptr, &dest);
                        }
                    }
                }
                else
                {
                    // Afficher la case r�v�l�e (vous pouvez superposer le nombre de mines adjacentes ici)                  SDL_RenderCopy(renderer, textures["case_revelee"], nullptr, &dest);
                    // Pour simplifier, on affiche uniquement le fond r�v�l�
                    if (parametres.getModeJeu() == 5 && !grille.estDansCellulesGenereeDebut(x, y))
                    {
                        if (grille.getAdjacentMines(x, y) == 0)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_0_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 1)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_1_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 2)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_2_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 3)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_3_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 4)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_4_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 5)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_5_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 6)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_6_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 7)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_7_voisins_inverse"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 8)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_8_voisins_inverse"], nullptr, &dest);
                        }
                    }
                    else
                    {
                        if (grille.getAdjacentMines(x, y) == 0)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_0_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 1)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_1_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 2)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_2_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 3)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_3_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 4)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_4_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 5)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_5_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 6)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_6_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 7)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_7_voisins"], nullptr, &dest);
                        }
                        if (grille.getAdjacentMines(x, y) == 8)
                        {
                            SDL_RenderCopy(renderer, textures["case_revelee_8_voisins"], nullptr, &dest);
                        }
                    }
                }
            }
        }
    }

    // Pr�senter le rendu � l'�cran
    SDL_RenderPresent(renderer);
}

// Lib�re les textures charg�es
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

void Affichage::finChrono()
{
    if (chrono)
    {
        chrono = false;
    }
}

int Affichage::getElapsedTime() const
{
    return elapsedTime;
}

int Affichage::getCelluleLargeur() const
{
    return celluleLargeur;
}
int Affichage::getCelluleHauteur() const
{
    return celluleHauteur;
}
int Affichage::getMarge() const
{
    return marge;
}

void Affichage::calculerDimensionsCellules(const Grille &grille)
{
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    if (windowWidth != ancienneLargeurFenetre || windowHeight != ancienneHauteurFenetre || ancienneGrilleLargeur != grille.getLargeur() || ancienneGrilleHauteur != grille.getHauteur())
    {
        ancienneLargeurFenetre = windowWidth;
        ancienneHauteurFenetre = windowHeight;
        ancienneGrilleLargeur = grille.getLargeur();
        ancienneGrilleHauteur = grille.getHauteur();

        marge = 0.2 * windowHeight;

        if (windowWidth < 1125 && windowHeight < 1300 && grille.getLargeur() > 2 && grille.getHauteur() > 2)
        {
            celluleLargeur = windowWidth / grille.getLargeur();
            celluleHauteur = (windowHeight - marge) / grille.getHauteur();
        }
        else
        {
            if (grille.getLargeur() > grille.getHauteur())
            {
                celluleLargeur = windowWidth / grille.getLargeur();
                celluleHauteur = (windowHeight - marge) / grille.getLargeur();
            }
            else
            {
                celluleLargeur = windowWidth / grille.getHauteur();
                celluleHauteur = (windowHeight - marge) / grille.getHauteur();
            }
        }
    }
}

void Affichage::mettreAJourPos(const Grille &grille)
{
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    if (windowWidth != ancienneLargeurFenetrePos || windowHeight != ancienneHauteurFenetrePos)
    {
        ancienneLargeurFenetrePos = windowWidth;
        ancienneHauteurFenetrePos = windowHeight;
        // Mise � jour de la police selon la taille de la fen�tre
        if (font)
        {
            TTF_CloseFont(font); // Fermer l'ancienne police
        }
        if (windowWidth <= windowHeight)
            font = TTF_OpenFont("data/arial.ttf", windowWidth / 25);
        if (windowWidth > windowHeight)
            font = TTF_OpenFont("data/arial.ttf", windowHeight / 25);
        if (!font)
        {
            cout << "Erreur chargement police : " << TTF_GetError() << endl;
        }

        iconSize = windowWidth / 18;
        iconSize_y = windowHeight / 18;
        haut_y = windowHeight * 0.07;
        horloge_x = windowWidth * 0.05;
        drapeau_x = windowWidth * 0.7;
        son_x = windowWidth * 0.9;
        horlogeTexte_x = windowWidth * 0.05 + iconSize + 10;
        scoreTexte_x = windowWidth * 0.4;
        drapeauTexte_x = windowWidth * 0.7 + iconSize + 10;
    }
}

const SDL_Rect &Affichage::getActiverSon() const { return activerSon; }
const SDL_Rect &Affichage::getDesactiverSon() const { return desactiverSon; }
const SDL_Rect &Affichage::getDest_drapeau() const { return dest_drapeau; }