#ifndef AFFICHAGECOMPETITION_H
#define AFFICHAGECOMPETITION_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Parametres.h"
#include <map>
#include <string>
#include <vector>

using namespace std;

/**
 * @brief Classe responsable de l'affichage des différents modes de compétition du démineur avec des images.
 *
 * La classe gère le chargement et l'affichage des textures spécifiques aux modes de compétition.
 */
class AffichageCompetition {
public:
    /**
     * @brief Constructeur.
     * @param renderer Pointeur sur le SDL_Renderer utilisé pour le rendu graphique.
     */
    AffichageCompetition(SDL_Renderer* renderer);

    /**
     * @brief Destructeur.
     * Libère les ressources allouées telles que les textures.
     */
    ~AffichageCompetition();

    /**
     * @brief Charge les textures nécessaires pour l'affichage des modes de compétition.
     */
    void loadTextures();

    /**
     * @brief Rend l'affichage des modes de compétition à l'écran.
     * @param boutons Vecteur contenant les zones rectangulaires (boutons) à afficher.
     * @param parametres Paramètres du jeu (dimensions, compteurs, etc.).
     */
    void render(const vector<SDL_Rect>& boutons, const Parametres &parametres);

    /**
     * @brief Calcule les positions et dimensions des boutons pour le mode compétition.
     * @return Un vecteur de SDL_Rect contenant les zones de clic pour chaque bouton.
     */
    vector<SDL_Rect> calculerBoutons();

    /**
     * @brief Obtient la zone rectangulaire du bouton "Revenir Arrière".
     * @return Référence constante vers le SDL_Rect représentant le bouton.
     */
    const SDL_Rect& getBoutonRevenirArriere() const;

private:
    SDL_Renderer* renderer;                         ///< Pointeur sur le renderer SDL utilisé pour l'affichage.
    std::map<std::string, SDL_Texture*> textures;   ///< Collection des textures chargées.
    std::vector<std::string> ordreTextures;         ///< Ordre d'affichage et de chargement des textures.
    SDL_Rect boutonRevenirArriere;                  ///< Zone du bouton permettant de revenir en arrière.

    /**
     * @brief Libère les textures allouées.
     */
    void freeTextures();
};

#endif // AFFICHAGECOMPETITION_H
