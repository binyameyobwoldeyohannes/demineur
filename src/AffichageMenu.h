#ifndef AFFICHAGEMENU_H
#define AFFICHAGEMENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <map>
#include <string>
#include <vector>
#include "Parametres.h"

using namespace std;

/**
 * @brief Classe responsable de l'affichage du menu principal du démineur avec des images.
 *
 * Cette classe gère le chargement des textures et le rendu graphique du menu principal. 
 * Elle permet également de calculer les zones interactives (boutons) et de réinitialiser l'affichage.
 */
class AffichageMenu {
public:
    /**
     * @brief Constructeur.
     * Initialise le renderer et prépare les ressources graphiques pour l'affichage du menu.
     * @param renderer Pointeur sur le SDL_Renderer utilisé pour le rendu graphique.
     */
    AffichageMenu(SDL_Renderer* renderer);

    /**
     * @brief Destructeur.
     * Libère les ressources allouées telles que les textures.
     */
    ~AffichageMenu();

    /**
     * @brief Charge les textures nécessaires pour l'affichage du menu.
     */
    void loadTextures();

    /**
     * @brief Rend le menu principal à l'écran.
     * @param boutons Vecteur contenant les zones rectangulaires (boutons) à afficher.
     * @param parametres Paramètres du jeu, notamment pour ajuster l'affichage (dimensions, etc.).
     */
    void render(const vector<SDL_Rect>& boutons, const Parametres &parametres);

    /**
     * @brief Calcule et retourne les zones rectangulaires pour les boutons du menu.
     * @return Un vecteur de SDL_Rect contenant les zones interactives des boutons.
     */
    vector<SDL_Rect> calculerBoutons();

    /**
     * @brief Réinitialise l'état de l'affichage du menu.
     *
     * Permet de remettre à zéro les variables et paramètres liés à l'affichage afin de préparer une nouvelle session.
     */
    void reset();

    /**
     * @brief Obtient la zone rectangulaire du bouton "Paramètres".
     * @return Référence constante vers le SDL_Rect représentant le bouton "Paramètres".
     */
    const SDL_Rect& getBoutonParametres() const;

private:
    SDL_Renderer* renderer;                         ///< Pointeur sur le renderer SDL utilisé pour l'affichage
    std::map<std::string, SDL_Texture*> textures;   ///< Collection des textures chargées
    std::vector<std::string> ordreTextures;         ///< Ordre d'affichage et de chargement des textures
    SDL_Rect boutonParametres;                      ///< Zone du bouton "Paramètres" sur le menu

    /**
     * @brief Libère les textures chargées.
     *
     * Parcourt la collection des textures et libère la mémoire allouée à chacune d'elles.
     */
    void freeTextures();
};

#endif // AFFICHAGEMENU_H
