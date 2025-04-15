#ifndef PERSONALISATION_H
#define PERSONALISATION_H
#include "AffichagePersonalisation.h"
#include "Grille.h"
#include "Cellule.h"
#include "Audio.h"
#include "Parametres.h"
#include <SDL2/SDL.h>

/**
 * @class Personalisation
 * @brief Gère la personalisation de la grille.
 *
 * Cette classe permet de selectionner la taille de la largeur,hauteur et mines, de détecter les clics sur les boutons,
 * et de basculer entre les modes plein écran et fenêtré.
 */
class Personalisation {
public:
    /**
     * @brief Constructeur initialisant le renderer et la fenêtre SDL.
     * @param window La fenêtre SDL associée à l'application.
     * @param renderer Le renderer SDL utilisé pour le dessin.
     * @param parametres Le parametres du jeu.
     */
    Personalisation(SDL_Window* window,SDL_Renderer* renderer,Parametres & parametres );

    /**
     * @brief Destructeur libérant les ressources SDL.
     */
    ~Personalisation();

    /**
     * @brief Affiche le menu et gère les événements utilisateur.
     *
     * Cette méthode contient la boucle principale de la personalisation, gère les clics sur les boutons,
     * et met à jour l'affichage en fonction des interactions.
     */
    void choisirPersonalisation();

    /**
     * @brief Bascule entre le mode plein écran et fenêtré.
     *
     * Utilise la touche F11 pour activer/désactiver le plein écran.
     */
    void basculerPleinecran();

    /**
     * @brief Récupère le choix sélectionné dans le menu.
     * @return int La valeur correspondant (1 à 35).
     */
    int getChoixLargeur() const;

    /**
     * @brief Récupère le choix sélectionné dans le menu.
     * @return int La valeur correspondant (1 à 25).
     */
    int getChoixHauteur() const;

     /**
     * @brief Récupère le choix sélectionné dans le menu.
     * @return int La valeur correspondant.
     */
    int getChoixMines() const;

    /**
     * @brief Récupère le choix sélectionné dans le menu.
     * @return bool Le resultat correspondant (true et false).
     */
    bool getChoixRevenir() const;



private:
    SDL_Window* window;       ///< Fenêtre SDL de l'application.
    SDL_Renderer* renderer;   ///< Renderer SDL pour l'affichage graphique.
    Parametres parametres;
    int choixLargeur;                ///< Stocke le choix de largeur de l'utilisateur
    int choixHauteur;                ///< Stocke le choix de hauteur de l'utilisateur
    int choixMines;                ///< Stocke le choix de mines de l'utilisateur
    bool choixRevenir;               ///< Stocke le choix de l'utilisateur de revenir a l'arriere
    Audio audio;


};

#endif // PERSONALISATION_H
