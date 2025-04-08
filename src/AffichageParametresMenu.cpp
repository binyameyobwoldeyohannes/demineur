#include "AffichageParametresMenu.h"
#include "Parametres.h"
#include <iostream>
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
using namespace std;

AffichageParametresMenu::AffichageParametresMenu(SDL_Renderer* r)
    :renderer(r),font(nullptr),ancienneLargeurFenetre(-1),ancienneHauteurFenetre(-1)
{


    loadTextures();
}

AffichageParametresMenu::~AffichageParametresMenu()
{
    freeTextures();
    if (font) {
        TTF_CloseFont(font);
        font = nullptr;
    }


}



void AffichageParametresMenu::loadTextures()
{

    SDL_Surface* surface = IMG_Load("data/activer.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load activer.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["activer"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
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

void AffichageParametresMenu::renderText(const string &text, int x, int y, SDL_Color color) {
    // Nettoyage préventif de l'ancienne texture
    auto it = textures.find("affichage_texte");
    if (it != textures.end()) {
        SDL_DestroyTexture(it->second);
        textures.erase(it);
    }

    // Création de la surface
    SDL_Surface* surface = TTF_RenderText_Solid(font, text.c_str(), color);
    if (!surface) {
        cerr << "Erreur création surface texte: " << TTF_GetError() << endl;
        return;
    }

    // Création de la texture
    SDL_Texture* texture = SDL_CreateTextureFromSurface(renderer, surface);
    SDL_FreeSurface(surface); // Libération IMMÉDIATE de la surface

    if (!texture) {
        cerr << "Erreur création texture texte: " << SDL_GetError() << endl;
        return;
    }

    // Mise à jour de la map
    textures["affichage_texte"] = texture;

    // Rendu
    SDL_Rect dest = {x, y, surface->w, surface->h};
    SDL_RenderCopy(renderer, texture, nullptr, &dest);
}


void AffichageParametresMenu::calculerBoutons(int windowWidth, int windowHeight)
{
    // Recalculer uniquement si la taille a changé
    if (windowWidth != ancienneLargeurFenetre || windowHeight != ancienneHauteurFenetre) {
        ancienneLargeurFenetre = windowWidth;
        ancienneHauteurFenetre = windowHeight;

        // Garder la logique originale pour la taille des boutons et le positionnement
        taille_bouton = windowWidth / 12+25;


        // Positions ajustées
        posY_nuit = windowHeight * 0.3;
        posY_son = windowHeight * 0.55 -30;
        posY_secondeChance = windowHeight * 0.80 -30;

        // Calcul des positions

        posX_texte_titre = windowWidth * 0.4;
        posY_texte_titre = windowHeight * 0.05;
        posX = windowWidth * 0.50;
        posX_secondeChance = windowWidth * 0.60;
        posX_texte = windowWidth * 0.15;

        // Calcul des positions du bouton fleche arriere
        int arriere_x=windowWidth * 0.05;
        int arriere_y = windowHeight * 0.07;
        int tailleBouton_x = windowWidth / 18;
        int tailleBouton_y = windowHeight / 18;

        // Calcul des boutons
    activerModeNuit = {posX, posY_nuit - windowHeight / 50, taille_bouton, taille_bouton};
    desactiverModeNuit = {posX, posY_nuit - windowHeight / 50, taille_bouton, taille_bouton};
    activerSon = {posX, posY_son - windowHeight / 50, taille_bouton, taille_bouton};
    desactiverSon = {posX, posY_son - windowHeight / 50, taille_bouton, taille_bouton};
    activerSecondeChance = {posX_secondeChance, posY_secondeChance - windowHeight / 50, taille_bouton, taille_bouton};
    desactiverSecondeChance = {posX_secondeChance, posY_secondeChance - windowHeight / 50, taille_bouton, taille_bouton};
    boutonRevenirArriere={arriere_x,arriere_y,tailleBouton_x,tailleBouton_y};
    }
}



void AffichageParametresMenu::render(const Parametres &parametres)
{   if (parametres.getTheme()==0)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else if (parametres.getTheme()==1)
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);

    // Récupérer la taille de la fenêtre
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    // Recalculer les boutons uniquement si la taille a changé
    calculerBoutons(windowWidth, windowHeight);

    // Mise à jour de la police selon la taille de la fenêtre
    if (font) {
        TTF_CloseFont(font);
    }
    font = TTF_OpenFont("data/arial.ttf", windowWidth / 20);
    if (!font) {
        std::cout << "Erreur chargement police : " << TTF_GetError() << std::endl;
    }

    SDL_Color noir = {0, 0, 0, 255};
    SDL_Color blanc = {255, 255, 255, 255};

    // Utilisation des positions calculées précédemment
    if (parametres.getTheme()==0) renderText("Parametres :", posX_texte_titre, posY_texte_titre, noir);
    else if (parametres.getTheme()==1) renderText("Parametres :", posX_texte_titre, posY_texte_titre, blanc);

    // Theme graphique, son et seconde chance (activer ou desactiver)

    if (parametres.getTheme()==0){
        renderText("Mode nuit: ", posX_texte, posY_nuit, noir);
        renderText("Son: ", posX_texte, posY_son, noir);
        renderText("Seconde chance: " , posX_texte, posY_secondeChance, noir);
        SDL_RenderCopy(renderer, textures["activer"], nullptr, &activerModeNuit);

    }
    else if (parametres.getTheme()==1){
        renderText("Mode nuit: ", posX_texte, posY_nuit, blanc);
        renderText("Son: ", posX_texte, posY_son, blanc);
        renderText("Seconde chance: " , posX_texte, posY_secondeChance, blanc);
        SDL_RenderCopy(renderer, textures["desactiver"], nullptr, &desactiverModeNuit);

    }

    if (parametres.getSon()) SDL_RenderCopy(renderer, textures["desactiver"], nullptr, &desactiverSon);
    else SDL_RenderCopy(renderer, textures["activer"], nullptr, &activerSon);

    if (parametres.getSecondeChance()) SDL_RenderCopy(renderer, textures["desactiver"], nullptr, &desactiverSecondeChance);
    else SDL_RenderCopy(renderer, textures["activer"], nullptr, &activerSecondeChance);

    if (parametres.getTheme()==0) SDL_RenderCopy(renderer, textures["fleche_arriere"], nullptr, &boutonRevenirArriere);
    else SDL_RenderCopy(renderer, textures["fleche_arriere_nuit"], nullptr, &boutonRevenirArriere);

    SDL_RenderPresent(renderer);
}





void AffichageParametresMenu::freeTextures()
{
    for (auto& pair : textures)
    {
        if (pair.second)
        {
            SDL_DestroyTexture(pair.second);
        }
    }
    textures.clear();
}



const SDL_Rect& AffichageParametresMenu:: getActiverModeNuit() const { return activerModeNuit; }
const SDL_Rect& AffichageParametresMenu:: getActiverSon() const { return activerSon; }
const SDL_Rect& AffichageParametresMenu:: getActiverSecondeChance() const { return activerSecondeChance; }
const SDL_Rect& AffichageParametresMenu:: getDesactiverModeNuit() const { return desactiverModeNuit; }
const SDL_Rect& AffichageParametresMenu:: getDesactiverSon() const { return desactiverSon; }
const SDL_Rect& AffichageParametresMenu:: getDesactiverSecondeChance() const { return desactiverSecondeChance; }
const SDL_Rect& AffichageParametresMenu:: getBoutonRevenirArriere() const { return boutonRevenirArriere; }


