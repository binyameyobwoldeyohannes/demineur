#ifndef COMPETITION_H
#define COMPETITION_H
#include "AffichageCompetition.h"
#include "Audio.h"
#include <SDL2/SDL.h>
#include "Parametres.h"

/**
 * @class Competition
 * @brief Gère l'affichage et les interactions des competition (de temps) du mode classique.
 *
 * Cette classe permet de naviguer dans les options des competition, de détecter les clics sur les boutons,
 * et de basculer entre les modes plein écran et fenêtré.
 */
class Competition {
public:
    /**
     * @brief Constructeur initialisant le renderer et la fenêtre SDL.
     * @param window La fenêtre SDL associée à l'application.
     * @param renderer Le renderer SDL utilisé pour le dessin.
     * @param parametres Le parametres du jeu.
     */
    Competition(SDL_Window* window,SDL_Renderer* renderer,const Parametres & parametres );

    /**
     * @brief Destructeur libérant les ressources SDL.
     */
    ~Competition();

    /**
     * @brief Affiche le menu et gère les événements utilisateur.
     *
     * Cette méthode contient la boucle principale des temps, gère les clics sur les boutons,
     * et met à jour l'affichage en fonction des interactions.
     */
    void choisirTemps();

    /**
     * @brief Bascule entre le mode plein écran et fenêtré.
     *
     * Utilise la touche F11 pour activer/désactiver le plein écran.
     */
    void basculerPleinecran();

    /**
     * @brief Récupère le choix sélectionné dans le menu.
     * @return int La valeur correspondant à l'option choisie (1 à 3).
     */
    int getChoix() const;



private:
    SDL_Window* window;       ///< Fenêtre SDL de l'application.
    SDL_Renderer* renderer;   ///< Renderer SDL pour l'affichage graphique.
    Parametres parametres;
    int choix;                ///< Stocke le choix de l'utilisateur .
    Audio audio;
};

#endif // COMPETITION_H
