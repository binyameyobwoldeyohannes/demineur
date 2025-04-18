#ifndef JEUCONSOLE_H
#define JEUCONSOLE_H

#include "Grille.h"
#include "Parametres.h"
#include <iostream>
using namespace std;

/**
 * @brief La classe JeuConsole gère le déroulement complet d'une partie de démineur en mode console.
 *
 * Cette classe gère la logique du jeu de démineur pour une interface en ligne de commande. 
 * Elle prend en charge l'initialisation et la gestion de la grille, le traitement des entrées utilisateur,
 * la vérification des conditions de victoire et l'affichage des informations essentielles dans la console.
 */
class JeuConsole {
public:
    /**
     * @brief Constructeur du jeu.
     *
     * Initialise les composants de base nécessaires pour démarrer une partie en mode console.
     */
    JeuConsole();

    /**
     * @brief Destructeur du jeu.
     *
     * Libère les ressources allouées et effectue les nettoyages nécessaires à la fin d'une session de jeu.
     */
    ~JeuConsole();

    /**
     * @brief Démarre une nouvelle partie avec un premier clic sécurisé.
     *
     * Initialise la partie en prenant en compte le premier clic, garantissant que la case cliquée ne contiendra pas de mine.
     *
     * @param x Coordonnée x du premier clic.
     * @param y Coordonnée y du premier clic.
     */
    void demarrerJeu(int x, int y);

    /**
     * @brief Vérifie si les conditions de victoire sont remplies.
     *
     * Analyse l'état de la grille pour déterminer si le joueur a révélé toutes les cases sûres,
     * et met à jour l'état de victoire en conséquence.
     */
    void verifierVictoire();

    /**
     * @brief Génère une nouvelle grille de jeu.
     *
     * Réinitialise la grille en fonction des paramètres actuels, afin de démarrer une nouvelle partie.
     */
    void genererGrille();

    /**
     * @brief Affiche l'état actuel du jeu dans la console.
     *
     * Affiche la grille, le score, et d'autres informations pertinentes sur l'état de la partie.
     */
    void afficherJeu() const;

    /**
     * @brief Permet de jouer au démineur directement dans la console.
     *
     * Gère l'interaction utilisateur en mode texte, permettant la révélation des cases 
     * et la pose de drapeaux via l'interface de commande.
     */
    void jouerEnConsole();

    /**
     * @brief Teste les fonctionnalités principales de la classe JeuConsole.
     *
     * Cette méthode statique exécute des tests de régression pour s'assurer que
     * les composants essentiels du jeu fonctionnent correctement.
     */
    static void testRegression();

    /**
     * @brief Lance l'interface console du jeu.
     *
     * Démarre une session de jeu en mode console et gère l'ensemble de l'interaction
     * utilisateur en ligne de commande.
     */
    void lancerJeuConsole();

private:
    Grille grille;         ///< La grille du démineur.
    bool finJeu;           ///< Indique si la partie est terminée.
    bool victoire;         ///< Indique si le joueur a gagné la partie.
    Parametres parametres; ///< Paramètres de configuration du jeu.
    bool secondeChance;    ///< Indique si l'option de seconde chance est activée.
};

#endif // JEUCONSOLE_H
