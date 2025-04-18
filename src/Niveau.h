#ifndef NIVEAU_H
#define NIVEAU_H
#include "AffichageNiveau.h"
#include "Audio.h"
#include <SDL2/SDL.h>
#include "Parametres.h"

/**
 * @class Niveau
 * @brief G�re l'affichage et les interactions des niveau du mode classique.
 *
 * Cette classe permet de naviguer dans les options des niveaux, de d�tecter les clics sur les boutons,
 * et de basculer entre les modes plein �cran et fen�tr�.
 */
class Niveau {
public:
    /**
     * @brief Constructeur initialisant le renderer et la fen�tre SDL.
     * @param window La fen�tre SDL associ�e � l'application.
     * @param renderer Le renderer SDL utilis� pour le dessin.
     * @param parametres Le parametres du jeu.
     */
    Niveau(SDL_Window* window,SDL_Renderer* renderer,const Parametres & parametres );

    /**
     * @brief Destructeur lib�rant les ressources SDL.
     */
    ~Niveau();

    /**
     * @brief Affiche le menu et g�re les �v�nements utilisateur.
     *
     * Cette m�thode contient la boucle principale des niveaux, g�re les clics sur les boutons,
     * et met � jour l'affichage en fonction des interactions.
     */
    void choisirNiveau();

    /**
     * @brief Bascule entre le mode plein �cran et fen�tr�.
     *
     * Utilise la touche F11 pour activer/d�sactiver le plein �cran.
     */
    void basculerPleinecran();

    /**
     * @brief R�cup�re le choix s�lectionn� dans le menu.
     * @return int La valeur correspondant � l'option choisie (1 � 3).
     */
    int getChoix() const;



private:
    SDL_Window* window;       ///< Fen�tre SDL de l'application.
    SDL_Renderer* renderer;   ///< Renderer SDL pour l'affichage graphique.
    Parametres parametres;    ///< Paramètres de configuration du jeu.
    int choix;                ///< Stocke le choix de l'utilisateur .
    Audio audio;              ///< Gestion des effets sonores 
};

#endif // NIVEAU_H
