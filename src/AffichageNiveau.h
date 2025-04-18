#ifndef AFFICHAGENIVEAU_H
#define AFFICHAGENIVEAU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include "Parametres.h"
#include <map>
#include <string>
#include <vector>

using namespace std;

/**
 * @brief Classe responsable de l'affichage des niveaux du démineur avec des images.
 *
 * Cette classe gère le chargement des textures et le rendu graphique pour la sélection des niveaux du jeu.
 * Elle permet également de calculer et de gérer les zones interactives (boutons) associées aux niveaux.
 */
class AffichageNiveau {
public:
    /**
     * @brief Constructeur.
     * Initialise le renderer et prépare les ressources graphiques pour l'affichage des niveaux.
     * @param renderer Pointeur sur le SDL_Renderer utilisé pour le rendu graphique.
     */
    AffichageNiveau(SDL_Renderer* renderer);

    /**
     * @brief Destructeur.
     * Libère les ressources allouées, notamment les textures utilisées pour l'affichage.
     */
    ~AffichageNiveau();

    /**
     * @brief Charge les textures nécessaires pour l'affichage des niveaux.
     */
    void loadTextures();

    /**
     * @brief Rend l'affichage des niveaux à l'écran.
     * @param boutons Vecteur contenant les zones rectangulaires (boutons) à afficher.
     * @param parametres Paramètres du jeu (dimensions, marges, etc.) pour ajuster le rendu.
     */
    void render(const vector<SDL_Rect>& boutons, const Parametres &parametres);

    /**
     * @brief Calcule les zones rectangulaires pour les boutons de sélection de niveaux.
     * @return Un vecteur de SDL_Rect représentant les zones interactives pour chaque niveau.
     */
    vector<SDL_Rect> calculerBoutons();

    /**
     * @brief Obtient la zone rectangulaire du bouton "Revenir Arrière".
     * @return Référence constante vers un SDL_Rect qui représente ce bouton.
     */
    const SDL_Rect& getBoutonRevenirArriere() const;

private:
    SDL_Renderer* renderer;                         ///< Pointeur sur le renderer SDL utilisé pour l'affichage.
    std::map<std::string, SDL_Texture*> textures;   ///< Collection des textures chargées.
    std::vector<std::string> ordreTextures;         ///< Ordre d'affichage et de chargement des textures.
    SDL_Rect boutonRevenirArriere;                  ///< Zone du bouton permettant de revenir en arrière.

    /**
     * @brief Libère les textures chargées.
     *
     * Parcourt la collection des textures et libère la mémoire allouée pour chacune d'elles.
     */
    void freeTextures();
};

#endif // AFFICHAGENIVEAU_H
