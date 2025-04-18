#ifndef PARAMETRESMENU_H
#define PARAMETRESMENU_H
#include "AffichageParametresMenu.h"
#include "Parametres.h"
#include "Audio.h"
#include <SDL2/SDL.h>

/**
 * @class ParametresMenu
 * @brief G�re la personalisation de la grille.
 *
 * Cette classe permet de selectionner la taille de la largeur,hauteur et mines, de d�tecter les clics sur les boutons,
 * et de basculer entre les modes plein �cran et fen�tr�.
 */
class ParametresMenu {
public:
    /**
     * @brief Constructeur initialisant le renderer et la fen�tre SDL.
     * @param window La fen�tre SDL associ�e � l'application.
     * @param renderer Le renderer SDL utilis� pour le dessin.
     * @param parametres Le parametres du jeu.
     */
    ParametresMenu(SDL_Window* window,SDL_Renderer* renderer, Parametres & parametres );

    /**
     * @brief Destructeur lib�rant les ressources SDL.
     */
    ~ParametresMenu();

    /**
     * @brief Affiche le menu et g�re les �v�nements utilisateur.
     *
     * Cette m�thode contient la boucle principale de la personalisation, g�re les clics sur les boutons,
     * et met � jour l'affichage en fonction des interactions.
     */
    void choisirParametres();

    /**
     * @brief Bascule entre le mode plein �cran et fen�tr�.
     *
     * Utilise la touche F11 pour activer/d�sactiver le plein �cran.
     */
    void basculerPleinecran();


    /**
     * @brief R�cup�re le choix s�lectionn� dans le menu.
     * @return bool Le resultat correspondant (true et false).
     */
    bool getChoixRevenir() const;



private:
    SDL_Window* window;       ///< Fen�tre SDL de l'application.
    SDL_Renderer* renderer;   ///< Renderer SDL pour l'affichage graphique.
    Parametres parametres;    ///< Paramètres de configuration du jeu.
    bool choixRevenir;        ///< Stocke le choix de l'utilisateur de revenir a l'arriere
    Audio audio;              ///< Gestion des effets sonores


};

#endif // PARAMETRESMENU_H
