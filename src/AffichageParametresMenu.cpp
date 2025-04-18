#include "AffichageParametresMenu.h"
#include "Parametres.h"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
using namespace std;

// Constructeur : initialise le renderer et les valeurs de taille, puis charge les textures
AffichageParametresMenu::AffichageParametresMenu(SDL_Renderer *r)
    : renderer(r), font(nullptr), ancienneLargeurFenetre(-1), ancienneHauteurFenetre(-1)
{
    loadTextures();  // Charge les icônes (activer, désactiver, flèches)
}

// Destructeur : libère les textures et la police si elle a été chargée
AffichageParametresMenu::~AffichageParametresMenu()
{
    freeTextures();  // Détruit toutes les textures stockées dans la map
    if (font)
    {
        TTF_CloseFont(font);
        font = nullptr;  // Réinitialise le pointeur de police
    }
}

// Charge les images pour les états activer/désactiver et les flèches de navigation
void AffichageParametresMenu::loadTextures()
{
    SDL_Surface *surface = IMG_Load("data/activer.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load activer.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["activer"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);  // Libère la surface après création de la texture
    }

    surface = IMG_Load("data/desactiver.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load desactiver.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["desactiver"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    // Flèche de retour (mode jour)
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

    // Flèche de retour (mode nuit)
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

// Rend un texte à l'écran en utilisant la police actuelle
void AffichageParametresMenu::renderText(const string &text, int x, int y, SDL_Color color)
{
    if (!font)
    {
        cerr << "Erreur lors du chargement de la police: " << endl;
        return;  // Quitte si la police n'est pas disponible
    }

    SDL_Surface *surface = TTF_RenderText_Solid(font, text.c_str(), color);
    if (!surface)
    {
        cerr << "Erreur creation surface texte: " << TTF_GetError() << endl;
        return;
    }

    // Dimensions du texte généré
    int textWidth = surface->w;
    int textHeight = surface->h;

    SDL_Texture *texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface);

    if (!texture)
    {
        cerr << "Erreur creation texture texte: " << SDL_GetError() << endl;
        return;
    }

    // Destination du rendu texte
    SDL_Rect dest = {x, y, textWidth, textHeight};
    SDL_RenderCopy(renderer, texture, nullptr, &dest);
    SDL_DestroyTexture(texture);  // Nettoie la texture temporaire
}

// Calcule les positions et tailles des boutons en fonction de la taille de fenêtre donnée
void AffichageParametresMenu::calculerBoutons(int windowWidth, int windowHeight)
{
    // Ne recalculer que si la taille de la fenêtre a changé
    if (windowWidth != ancienneLargeurFenetre || windowHeight != ancienneHauteurFenetre)
    {
        ancienneLargeurFenetre = windowWidth;
        ancienneHauteurFenetre = windowHeight;

        // Taille standard pour les icônes de bouton
        taille_bouton = windowWidth / 12 + 25;

        // Positions verticales pour chaque option
        posY_nuit = windowHeight * 0.3;
        posY_son = windowHeight * 0.55 - 30;
        posY_secondeChance = windowHeight * 0.80 - 30;

        // Positions horizontales pour le texte et les icônes
        posX_texte_titre = windowWidth * 0.4;
        posY_texte_titre = windowHeight * 0.05;
        posX = windowWidth * 0.50;
        posX_secondeChance = windowWidth * 0.60;
        posX_texte = windowWidth * 0.15;

        // Calcul du bouton de retour
        int arriere_x = windowWidth * 0.05;
        int arriere_y = windowHeight * 0.07;
        int tailleBouton_x = windowWidth / 18;
        int tailleBouton_y = windowHeight / 18;

        // Création des SDL_Rect pour chaque icône active/désactivée
        activerModeNuit = {posX, posY_nuit - windowHeight / 50, taille_bouton, taille_bouton};
        desactiverModeNuit = activerModeNuit;
        activerSon = {posX, posY_son - windowHeight / 50, taille_bouton, taille_bouton};
        desactiverSon = activerSon;
        activerSecondeChance = {posX_secondeChance, posY_secondeChance - windowHeight / 50, taille_bouton, taille_bouton};
        desactiverSecondeChance = activerSecondeChance;
        boutonRevenirArriere = {arriere_x, arriere_y, tailleBouton_x, tailleBouton_y};
    }
}

// Rend l'ensemble du menu des paramètres à l'écran
void AffichageParametresMenu::render(const Parametres &parametres)
{
    // Choix de la couleur de fond selon le thème
    if (parametres.getTheme() == 0)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else if (parametres.getTheme() == 1)
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Récupère la taille actuelle de la fenêtre
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    // Met à jour les zones interactives si la fenêtre a changé
    calculerBoutons(windowWidth, windowHeight);

    // Charge ou recharge la police selon la taille actuelle
    if (font)
    {
        TTF_CloseFont(font);
    }
    font = TTF_OpenFont("data/arial.ttf", windowWidth / 20);
    if (!font)
    {
        cout << "Erreur chargement police : " << TTF_GetError() << endl;
    }

    // Définition des couleurs de texte
    SDL_Color noir = {0, 0, 0, 255};
    SDL_Color blanc = {255, 255, 255, 255};

    // Titre du menu
    if (parametres.getTheme() == 0)
        renderText("Parametres :", posX_texte_titre, posY_texte_titre, noir);
    else
        renderText("Parametres :", posX_texte_titre, posY_texte_titre, blanc);

    // Libellés et icônes pour chaque option
    if (parametres.getTheme() == 0)
    {
        renderText("Mode nuit :", posX_texte, posY_nuit, noir);
        renderText("Son :", posX_texte, posY_son, noir);
        renderText("Seconde chance :", posX_texte, posY_secondeChance, noir);
        SDL_RenderCopy(renderer, textures["activer"], nullptr, &activerModeNuit);
    }
    else
    {
        renderText("Mode nuit :", posX_texte, posY_nuit, blanc);
        renderText("Son :", posX_texte, posY_son, blanc);
        renderText("Seconde chance :", posX_texte, posY_secondeChance, blanc);
        SDL_RenderCopy(renderer, textures["desactiver"], nullptr, &desactiverModeNuit);
    }

    // Affichage des icônes de son selon l'état
    if (parametres.getSon())
        SDL_RenderCopy(renderer, textures["desactiver"], nullptr, &desactiverSon);
    else
        SDL_RenderCopy(renderer, textures["activer"], nullptr, &activerSon);

    // Affichage des icônes de seconde chance selon l'état
    if (parametres.getSecondeChance())
        SDL_RenderCopy(renderer, textures["desactiver"], nullptr, &desactiverSecondeChance);
    else
        SDL_RenderCopy(renderer, textures["activer"], nullptr, &activerSecondeChance);

    // Flèche de retour selon le thème
    if (parametres.getTheme() == 0)
        SDL_RenderCopy(renderer, textures["fleche_arriere"], nullptr, &boutonRevenirArriere);
    else
        SDL_RenderCopy(renderer, textures["fleche_arriere_nuit"], nullptr, &boutonRevenirArriere);

    SDL_RenderPresent(renderer);  // Affiche tout à l'écran
}

// Détruit toutes les textures stockées
void AffichageParametresMenu::freeTextures()
{
    for (auto &pair : textures)
    {
        if (pair.second)
        {
            SDL_DestroyTexture(pair.second);
        }
    }
    textures.clear();  // Vide la map
}

// Accesseurs pour les différentes zones de clic
const SDL_Rect &AffichageParametresMenu::getActiverModeNuit() const { return activerModeNuit; }
const SDL_Rect &AffichageParametresMenu::getActiverSon() const { return activerSon; }
const SDL_Rect &AffichageParametresMenu::getActiverSecondeChance() const { return activerSecondeChance; }
const SDL_Rect &AffichageParametresMenu::getDesactiverModeNuit() const { return desactiverModeNuit; }
const SDL_Rect &AffichageParametresMenu::getDesactiverSon() const { return desactiverSon; }
const SDL_Rect &AffichageParametresMenu::getDesactiverSecondeChance() const { return desactiverSecondeChance; }
const SDL_Rect &AffichageParametresMenu::getBoutonRevenirArriere() const { return boutonRevenirArriere; }