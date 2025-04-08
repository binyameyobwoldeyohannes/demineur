#ifndef AFFICHAGEPARAMETRESMENU_H
#define AFFICHAGEPARAMETRESMENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <map>
#include <string>
#include "Parametres.h"


/**
 * @brief Classe responsable de l'affichage du menu des parametres.
 */
class AffichageParametresMenu {
public:
    AffichageParametresMenu(SDL_Renderer* renderer);
    ~AffichageParametresMenu();

    void loadTextures();
    void render(const Parametres &parametres);
    void renderText(const std::string &text, int x, int y, SDL_Color color);

    // Getters pour récupérer les SDL_Rect

    const SDL_Rect& getActiverModeNuit() const ;
    const SDL_Rect& getActiverSon() const ;
    const SDL_Rect& getActiverSecondeChance() const ;

    const SDL_Rect& getDesactiverModeNuit() const ;
    const SDL_Rect& getDesactiverSon() const ;
    const SDL_Rect& getDesactiverSecondeChance() const ;
    const SDL_Rect& getBoutonRevenirArriere() const ;


private:
    SDL_Renderer* renderer;
    std::map<std::string, SDL_Texture*> textures;
    TTF_Font* font;                            ///< Police utilisée pour l'affichage du texte
    SDL_Rect activerModeNuit,activerSon,activerSecondeChance;
    SDL_Rect desactiverModeNuit,desactiverSon,desactiverSecondeChance;
    SDL_Rect boutonRevenirArriere;
    int ancienneLargeurFenetre;
    int ancienneHauteurFenetre;
    int posX_texte;
    int posY_nuit;
    int posY_son;
    int posY_secondeChance;
    int taille_bouton;
    int posX_secondeChance;
    int posX_texte_titre;
    int posY_texte_titre;
    int posX ;


    void freeTextures();
    void calculerBoutons(int windowWidth, int windowHeight);
};

#endif // AFFICHAGEPARAMETRESMENU_H
