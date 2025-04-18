#include "AffichagePersonalisation.h"
#include "Cellule.h"
#include "Grille.h"
#include "Parametres.h"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
using namespace std;

// Constructeur
AffichagePersonalisation::AffichagePersonalisation(SDL_Renderer *r)
    : renderer(r), font(nullptr), ancienneLargeurFenetre(-1), ancienneHauteurFenetre(-1), posX_texte(0), posY_largeur(0), posY_hauteur(0), posY_mines(0), moinsX(0), taille_bouton(0), espacement(0), posX_texte_titre(0), posY_texte_titre(0)
{
    loadTextures();
}

// Destructeur 
AffichagePersonalisation::~AffichagePersonalisation()
{
    freeTextures();
    if (font)
    {
        TTF_CloseFont(font);
        font = nullptr;
    }
}

void AffichagePersonalisation::loadTextures()
{

    SDL_Surface *surface = IMG_Load("data/plus_1.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load plus_1.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["plus_1"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/plus_10.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load plus_10.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["plus_10"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/plus_100.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load plus_100.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["plus_100"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
    surface = IMG_Load("data/moins_1.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load moins_1.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["moins_1"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/moins_10.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load moins_10.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["moins_10"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/moins_100.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load moins_100.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["moins_100"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/charger.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load charger.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["charger"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    surface = IMG_Load("data/jouer.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load jouer.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["jouer"] = SDL_CreateTextureFromSurface(renderer, surface);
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

void AffichagePersonalisation::renderText(const string &text, int x, int y, SDL_Color color)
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

void AffichagePersonalisation::calculerBoutons(int windowWidth, int windowHeight)
{
    // Recalculer uniquement si la taille a chang�
    if (windowWidth != ancienneLargeurFenetre || windowHeight != ancienneHauteurFenetre)
    {
        ancienneLargeurFenetre = windowWidth;
        ancienneHauteurFenetre = windowHeight;

        // Garder la logique originale pour la taille des boutons et le positionnement
        taille_bouton = windowWidth / 15 + 15;
        taille_charger_jouer = windowWidth / 8;
        espacement = windowWidth / 50;

        // Positions ajust�es
        posY_largeur = windowHeight * 0.3;
        posY_hauteur = windowHeight * 0.45;
        posY_mines = windowHeight * 0.60;
        posY_charger_jouer = windowHeight * 0.78;

        // Calcul des positions
        moinsX = windowWidth * 0.15;
        posX_texte_titre = windowWidth * 0.2;
        posY_texte_titre = windowHeight * 0.05;
        plusX = windowWidth * 0.65;
        posX_texte = moinsX + 2 * (taille_bouton + espacement);

        // Calcul des positions du bouton fleche arriere
        int arriere_x = windowWidth * 0.05;
        int arriere_y = windowHeight * 0.07;
        int tailleBouton_x = windowWidth / 18;
        int tailleBouton_y = windowHeight / 18;

        // Calcul des boutons
        // Largeur
        moins10_L = {moinsX, posY_largeur - windowHeight / 50, taille_bouton, taille_bouton};
        moins1_L = {moinsX + taille_bouton + espacement, posY_largeur - windowHeight / 50, taille_bouton, taille_bouton};
        plus1_L = {plusX, posY_largeur - windowHeight / 50, taille_bouton, taille_bouton};
        plus10_L = {plusX + taille_bouton + espacement, posY_largeur - windowHeight / 50, taille_bouton, taille_bouton};

        // Hauteur
        moins10_H = {moinsX, posY_hauteur - windowHeight / 50, taille_bouton, taille_bouton};
        moins1_H = {moinsX + taille_bouton + espacement, posY_hauteur - windowHeight / 50, taille_bouton, taille_bouton};
        plus1_H = {plusX, posY_hauteur - windowHeight / 50, taille_bouton, taille_bouton};
        plus10_H = {plusX + taille_bouton + espacement, posY_hauteur - windowHeight / 50, taille_bouton, taille_bouton};

        // Mines
        moins100_M = {moinsX - taille_bouton - espacement, posY_mines - windowHeight / 50, taille_bouton, taille_bouton};
        moins10_M = {moinsX, posY_mines - windowHeight / 50, taille_bouton, taille_bouton};
        moins1_M = {moinsX + taille_bouton + espacement, posY_mines - windowHeight / 50, taille_bouton, taille_bouton};
        plus1_M = {plusX, posY_mines - windowHeight / 50, taille_bouton, taille_bouton};
        plus10_M = {plusX + taille_bouton + espacement, posY_mines - windowHeight / 50, taille_bouton, taille_bouton};
        plus100_M = {plusX + 2 * (taille_bouton + espacement), posY_mines - windowHeight / 50, taille_bouton, taille_bouton};

        // Charger et Jouer
        charger = {moinsX, posY_charger_jouer, taille_charger_jouer, taille_charger_jouer};
        jouer = {plusX, posY_charger_jouer, taille_charger_jouer, taille_charger_jouer};
        boutonRevenirArriere = {arriere_x, arriere_y, tailleBouton_x, tailleBouton_y};
    }
}

void AffichagePersonalisation::render(const Grille &grille, const Parametres &parametres)
{
    if (parametres.getTheme() == 0)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // R�cup�rer la taille de la fen�tre
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    // Recalculer les boutons uniquement si la taille a chang�
    calculerBoutons(windowWidth, windowHeight);

    // Mise � jour de la police selon la taille de la fen�tre
    if (font)
    {
        TTF_CloseFont(font);
    }
    font = TTF_OpenFont("data/arial.ttf", windowWidth / 20);
    if (!font)
    {
        std::cout << "Erreur chargement police : " << TTF_GetError() << std::endl;
    }

    SDL_Color noir = {0, 0, 0, 255};
    SDL_Color blanc = {255, 255, 255, 255};

    // Utilisation des positions calcul�es pr�c�demment
    if (parametres.getTheme() == 0)
    {
        renderText("Personnalisez votre grille !", posX_texte_titre, posY_texte_titre, noir);
        renderText("Largeur: " + std::to_string(grille.getLargeur()), posX_texte, posY_largeur, noir);
        renderText("Hauteur: " + std::to_string(grille.getHauteur()), posX_texte, posY_hauteur, noir);
        renderText("Mines: " + std::to_string(grille.getNombreMines()), posX_texte, posY_mines, noir);
    }
    else if (parametres.getTheme() == 1)
    {
        renderText("Personnalisez votre grille !", posX_texte_titre, posY_texte_titre, blanc);
        renderText("Largeur: " + std::to_string(grille.getLargeur()), posX_texte, posY_largeur, blanc);
        renderText("Hauteur: " + std::to_string(grille.getHauteur()), posX_texte, posY_hauteur, blanc);
        renderText("Mines: " + std::to_string(grille.getNombreMines()), posX_texte, posY_mines, blanc);
    }

    // Largeur
    SDL_RenderCopy(renderer, textures["moins_10"], nullptr, &moins10_L);
    SDL_RenderCopy(renderer, textures["moins_1"], nullptr, &moins1_L);
    SDL_RenderCopy(renderer, textures["plus_1"], nullptr, &plus1_L);
    SDL_RenderCopy(renderer, textures["plus_10"], nullptr, &plus10_L);

    // Hauteur
    SDL_RenderCopy(renderer, textures["moins_10"], nullptr, &moins10_H);
    SDL_RenderCopy(renderer, textures["moins_1"], nullptr, &moins1_H);
    SDL_RenderCopy(renderer, textures["plus_1"], nullptr, &plus1_H);
    SDL_RenderCopy(renderer, textures["plus_10"], nullptr, &plus10_H);

    // Mines
    SDL_RenderCopy(renderer, textures["moins_100"], nullptr, &moins100_M);
    SDL_RenderCopy(renderer, textures["moins_10"], nullptr, &moins10_M);
    SDL_RenderCopy(renderer, textures["moins_1"], nullptr, &moins1_M);
    SDL_RenderCopy(renderer, textures["plus_1"], nullptr, &plus1_M);
    SDL_RenderCopy(renderer, textures["plus_10"], nullptr, &plus10_M);
    SDL_RenderCopy(renderer, textures["plus_100"], nullptr, &plus100_M);

    // Boutons Charger et Jouer
    SDL_RenderCopy(renderer, textures["charger"], nullptr, &charger);
    SDL_RenderCopy(renderer, textures["jouer"], nullptr, &jouer);
    if (parametres.getTheme() == 0)
        SDL_RenderCopy(renderer, textures["fleche_arriere"], nullptr, &boutonRevenirArriere);
    else
        SDL_RenderCopy(renderer, textures["fleche_arriere_nuit"], nullptr, &boutonRevenirArriere);

    SDL_RenderPresent(renderer);
}

void AffichagePersonalisation::freeTextures()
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

// Accesseurs pour les différentes zones de clic
const SDL_Rect &AffichagePersonalisation::getMoins10_L() const { return moins10_L; }
const SDL_Rect &AffichagePersonalisation::getMoins1_L() const { return moins1_L; }
const SDL_Rect &AffichagePersonalisation::getPlus1_L() const { return plus1_L; }
const SDL_Rect &AffichagePersonalisation::getPlus10_L() const { return plus10_L; }

const SDL_Rect &AffichagePersonalisation::getMoins10_H() const { return moins10_H; }
const SDL_Rect &AffichagePersonalisation::getMoins1_H() const { return moins1_H; }
const SDL_Rect &AffichagePersonalisation::getPlus1_H() const { return plus1_H; }
const SDL_Rect &AffichagePersonalisation::getPlus10_H() const { return plus10_H; }

const SDL_Rect &AffichagePersonalisation::getMoins100_M() const { return moins100_M; }
const SDL_Rect &AffichagePersonalisation::getMoins10_M() const { return moins10_M; }
const SDL_Rect &AffichagePersonalisation::getMoins1_M() const { return moins1_M; }
const SDL_Rect &AffichagePersonalisation::getPlus1_M() const { return plus1_M; }
const SDL_Rect &AffichagePersonalisation::getPlus10_M() const { return plus10_M; }
const SDL_Rect &AffichagePersonalisation::getPlus100_M() const { return plus100_M; }

const SDL_Rect &AffichagePersonalisation::getCharger() const { return charger; }
const SDL_Rect &AffichagePersonalisation::getJouer() const { return jouer; }
const SDL_Rect &AffichagePersonalisation::getBoutonRevenirArriere() const { return boutonRevenirArriere; }
