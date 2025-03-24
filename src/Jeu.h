#ifndef JEU_H
#define JEU_H

#include "Grille.h"
#include "Affichage.h"
#include <iostream>

/**
 * @brief La classe Jeu gère le déroulement complet d'une partie de démineur.
 */
class Jeu {
public:
    /**
     * @brief Constructeur du jeu.
     * Initialise les composants de base.
     */
    Jeu();

    /**
     * @brief Destructeur du jeu.
     */
    ~Jeu();

    /**
     * @brief Démarre une nouvelle partie avec un premier clic sécurisé.
     * @param x Coordonnée x du premier clic.
     * @param y Coordonnée y du premier clic.
     */
    void demarrerJeu(int x, int y);

    /**
     * @brief Met à jour l'état du jeu.
     * Traite la boucle principale en combinant la gestion des événements,
     * la mise à jour de la grille et l'affichage.
     */
    void update();

    /**
     * @brief Vérifie si les conditions de victoire sont remplies.
     * Met à jour l'état de victoire.
     */
    void verifierVictoire();

    /**
     * @brief Génère une nouvelle grille de jeu.
     */
    void genererGrille();

    /**
     * @brief Gère la fin de la partie.
     * Met à jour l'état de fin de jeu et déclenche les actions associées.
     */
    void finirJeu();

    /**
     * @brief Affiche l'état actuel du jeu.
     * Peut inclure l'affichage de la grille, du score, etc.
     */
    void afficherJeu() const;

    /**
     * @brief Traite les événements utilisateur.
     * Délègue la gestion aux composants EventHandler et Parametres si nécessaire.
     */
    void gererEvenements();

    /**
     * @brief Joue les effets sonores en fonction des actions du jeu.
     */
    void jouerAudio() const;

    /**
     * @brief Permet de jouer au démineur directement dans la console.
     * L'utilisateur peut révéler des cases et poser des drapeaux.
     */
    void jouerEnConsole();

    /**
     * @brief Teste les fonctionnalités principales de la classe Jeu.
     */
    static void testRegression();


    // Nouvelle fonction pour jouer avec l'affichage graphique
void jouerAvecAffichage();



private:
    SDL_Window* window;                        ///< Pointeur sur la fenêtre SDL
    SDL_Renderer* renderer;                    ///< Pointeur sur le renderer SDL
    Grille grille;        // La grille du démineur.
    bool finJeu;          // Indique si la partie est terminée.
    bool victoire;        // Indique si le joueur a gagné la partie.
    Affichage* affichage;

};

#endif // JEU_H

