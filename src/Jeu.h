#ifndef JEU_H
#define JEU_H

#include "Grille.h"
#include "Affichage.h"
#include "Menu.h"
#include "Niveau.h"
#include "Competition.h"
#include "Personalisation.h"
#include "AffichageFin.h"
#include "Parametres.h"
#include "ParametresMenu.h"
#include "Audio.h"
#include <iostream>
using namespace std;

/**
 * @brief La classe Jeu gère le déroulement complet d'une partie de démineur.
 *
 * Cette classe centralise la logique du jeu, incluant la gestion de la grille,
 * l'affichage, les événements utilisateur, le son ainsi que les différents modes
 * de jeu (graphique, console, compétition, personnalisation, etc.).
 */
class Jeu {
public:
    /**
     * @brief Constructeur du jeu.
     *
     * Initialise les composants de base du jeu, y compris la fenêtre SDL, le renderer,
     * la grille, les paramètres par défaut et l'audio.
     *
     * @param window Pointeur sur la fenêtre SDL.
     * @param renderer Pointeur sur le renderer SDL.
     */
    Jeu(SDL_Window* window, SDL_Renderer* renderer);

    /**
     * @brief Destructeur du jeu.
     *
     * Libère toutes les ressources allouées (grille, audio, etc.) et termine proprement l'application.
     */
    ~Jeu();

    /**
     * @brief Démarre une nouvelle partie avec un premier clic sécurisé.
     *
     * Initialise la partie en générant la grille et en sécurisant le premier clic qui ne peut contenir de mine.
     *
     * @param x Coordonnée x du premier clic.
     * @param y Coordonnée y du premier clic.
     */
    void demarrerJeu(int x, int y);

    /**
     * @brief Vérifie si les conditions de victoire sont remplies.
     *
     * Analyse la grille afin de déterminer si le joueur a réussi à révéler toutes les cases sûres.
     * Met à jour l'état de victoire en conséquence.
     */
    void verifierVictoire();

    /**
     * @brief Génère une nouvelle grille de jeu.
     *
     * Réinitialise la grille en fonction des paramètres courants du jeu, permettant ainsi de
     * démarrer une nouvelle partie.
     */
    void genererGrille();

    /**
     * @brief Gère la fin de la partie.
     *
     * Met à jour l'état de fin de jeu et déclenche les actions associées comme l'affichage de l'écran de fin,
     * l'enregistrement du score ou d'autres routines de post-partie.
     *
     * @param gagner Indique si le joueur a gagné (true) ou perdu (false).
     * @param temps Temps écoulé lors de la partie.
     */
    void finirJeu(bool gagner, int temps);




    static void testRegression();

    // Fonctions de lancement pour les différents modes et options du jeu

    /**
     * @brief Démarre une partie avec affichage graphique en personnalisant la taille et le nombre de mines.
     *
     * @param largeur Largeur de la grille.
     * @param hauteur Hauteur de la grille.
     * @param mines Nombre de mines dans la grille.
     */
    void jouerAvecAffichage(int largeur, int hauteur, int mines);

    /**
     * @brief Lance le mode niveau.
     *
     * Démarre l'interface pour la sélection du niveau.
     */
    void lancerNiveau();

    /**
     * @brief Lance le mode compétition.
     *
     * Démarre l'interface pour les compétitions de temps.
     */
    void lancerCompetition();



    /**
     * @brief Lance la version graphique du jeu.
     *
     * Démarre une partie en mode affichage graphique.
     */
    void lancerJeuAffichage();

    /**
     * @brief Lance le menu des paramètres.
     *
     * Permet à l'utilisateur d'ajuster les options du jeu via une interface dédiée.
     */
    void lancerParametres();

    /**
     * @brief Bascule entre le mode plein écran et le mode fenêtré.
     *
     * Active ou désactive le mode plein écran (par exemple via la touche F11).
     */
    void basculerPleinecran();

    /**
     * @brief Lance le menu de personnalisation.
     *
     * Permet à l'utilisateur de personnaliser la taille de la grille et le nombre de mines.
     */
    void lancerPersonalisation();

    /**
     * @brief Relance une nouvelle partie.
     *
     * Réinitialise l'état du jeu pour permettre au joueur de rejouer.
     */
    void reJouer();

    /**
     * @brief Redimensionne le jeu.
     *
     * Ajuste la taille et la position des éléments graphiques suite à un redimensionnement de la fenêtre.
     */
    void redimensionnerJeu();

private:
    SDL_Window* window;         ///< Pointeur sur la fenêtre SDL.
    SDL_Renderer* renderer;     ///< Pointeur sur le renderer SDL.
    Grille grille;              ///< La grille du démineur.
    bool finJeu;                ///< Indique si la partie est terminée.
    bool victoire;              ///< Indique si le joueur a gagné la partie.
    Parametres parametres;      ///< Paramètres du jeu.
    bool quitterApplication;    ///< Indique si l'utilisateur a demandé à quitter l'application.
    Audio audio;                ///< Gestion des effets sonores
    bool secondeChance;         ///< Indique si la fonctionnalité "seconde chance" est activée.
};

#endif // JEU_H
