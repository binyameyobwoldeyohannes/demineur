#ifndef AFFICHAGEPERSONALISATION_H
#define AFFICHAGEPERSONALISATION_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "Parametres.h"
#include <map>
#include <string>
#include "Grille.h"
#include "Cellule.h"

/**
 * @brief Classe responsable de l'affichage de la personalisation de la largeur, hauteur et de nombres de mines.
 */
class AffichagePersonalisation {
public:
    AffichagePersonalisation(SDL_Renderer* renderer);
    ~AffichagePersonalisation();

    void loadTextures();
    void render(const Grille &grille,const Parametres & parametres);
    void renderText(const std::string &text, int x, int y, SDL_Color color);

    // Getters pour récupérer les SDL_Rect
    const SDL_Rect& getMoins10_L() const ;
    const SDL_Rect& getMoins1_L() const ;
    const SDL_Rect& getPlus1_L() const ;
    const SDL_Rect& getPlus10_L() const ;

    const SDL_Rect& getMoins10_H() const ;
    const SDL_Rect& getMoins1_H() const ;
    const SDL_Rect& getPlus1_H() const ;
    const SDL_Rect& getPlus10_H() const ;

    const SDL_Rect& getMoins100_M() const ;
    const SDL_Rect& getMoins10_M() const ;
    const SDL_Rect& getMoins1_M() const ;
    const SDL_Rect& getPlus1_M() const ;
    const SDL_Rect& getPlus10_M() const ;
    const SDL_Rect& getPlus100_M() const ;

    const SDL_Rect& getCharger() const ;
    const SDL_Rect& getJouer() const ;
    const SDL_Rect& getBoutonRevenirArriere() const ;


private:
    SDL_Renderer* renderer;
    std::map<std::string, SDL_Texture*> textures;
    TTF_Font* font;                            ///< Police utilisée pour l'affichage du texte
    SDL_Rect moins10_L, moins1_L, plus1_L, plus10_L;
    SDL_Rect moins10_H, moins1_H, plus1_H, plus10_H;
    SDL_Rect moins100_M, moins10_M, moins1_M, plus1_M, plus10_M, plus100_M;
    SDL_Rect charger, jouer;
    SDL_Rect boutonRevenirArriere;
    int ancienneLargeurFenetre;
    int ancienneHauteurFenetre;
    int posX_texte;
    int posY_largeur;
    int posY_hauteur;
    int posY_mines;
    int moinsX;
    int taille_bouton;
    int espacement;
    int posX_texte_titre;
    int posY_texte_titre;
    int taille_charger_jouer;
    int posY_charger_jouer;
    int plusX ;


    void freeTextures();
    void calculerBoutons(int windowWidth, int windowHeight);
};

#endif // AFFICHAGEPERSONALISATION_H
