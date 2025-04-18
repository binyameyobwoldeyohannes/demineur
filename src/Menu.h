#ifndef MENU_H
#define MENU_H
#include "AffichageMenu.h"
#include <SDL2/SDL.h>
#include "Parametres.h"
#include "Audio.h"

/**
 * @class Menu
 * @brief G�re l'affichage et les interactions du menu principal.
 *
 * Cette classe permet de naviguer dans les options du menu, de d�tecter les clics sur les boutons,
 * et de basculer entre les modes plein �cran et fen�tr�.
 */
class Menu {
public:
    /**
     * @brief Constructeur initialisant le renderer et la fen�tre SDL.
     * @param window La fen�tre SDL associ�e � l'application.
     * @param renderer Le renderer SDL utilis� pour le dessin.
     * @param parametres Le parametres du jeu.
     */
    Menu(SDL_Window* window,SDL_Renderer* renderer,const Parametres & parametres );

    /**
     * @brief Destructeur lib�rant les ressources SDL.
     */
    ~Menu();

    /**
     * @brief Affiche le menu et g�re les �v�nements utilisateur.
     *
     * Cette m�thode contient la boucle principale du menu, g�re les clics sur les boutons,
     * et met � jour l'affichage en fonction des interactions.
     */
    void choisirMenu();

    /**
     * @brief Bascule entre le mode plein �cran et fen�tr�.
     *
     * Utilise la touche F11 pour activer/d�sactiver le plein �cran.
     */
    void basculerPleinecran();

    /**
     * @brief R�cup�re le choix s�lectionn� dans le menu.
     * @return int La valeur correspondant � l'option choisie (1 � 5).
     */
    int getChoix() const;



private:
    SDL_Window* window;       ///< Fen�tre SDL de l'application.
    SDL_Renderer* renderer;   ///< Renderer SDL pour l'affichage graphique.
    Parametres parametres;    ///< Paramètres de configuration du jeu.
    int choix;                ///< Stocke le choix de l'utilisateur (1: Classique, 2: Personnalisation, etc.).
    Audio audio;              ///< Gestion des effets sonores
};

#endif // MENU_H
