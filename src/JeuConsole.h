#ifndef JEUCONSOLE_H
#define JEUCONSOLE_H

#include "Grille.h"
#include "Parametres.h"
#include <iostream>
using namespace std;

/**
 * @brief La classe Jeu g�re le d�roulement complet d'une partie de d�mineur.
 */
class JeuConsole {
public:
    /**
     * @brief Constructeur du jeu.
     * Initialise les composants de base.
     */
     JeuConsole();
    /**
     * @brief Destructeur du jeu.
     */
    ~JeuConsole();

    /**
     * @brief D�marre une nouvelle partie avec un premier clic s�curis�.
     * @param x Coordonn�e x du premier clic.
     * @param y Coordonn�e y du premier clic.
     */
    void demarrerJeu(int x, int y);



    /**
     * @brief V�rifie si les conditions de victoire sont remplies.
     * Met � jour l'�tat de victoire.
     */
    void verifierVictoire();

    /**
     * @brief G�n�re une nouvelle grille de jeu.
     */
    void genererGrille();



    /**
     * @brief Affiche l'�tat actuel du jeu.
     * Peut inclure l'affichage de la grille, du score, etc.
     */
    void afficherJeu() const;


    /**
     * @brief Permet de jouer au d�mineur directement dans la console.
     * L'utilisateur peut r�v�ler des cases et poser des drapeaux.
     */
    void jouerEnConsole();

    /**
     * @brief Teste les fonctionnalit�s principales de la classe Jeu.
     */
    static void testRegression();



void lancerJeuConsole();





private:
    Grille grille;        // La grille du d�mineur.
    bool finJeu;          // Indique si la partie est termin�e.
    bool victoire;        // Indique si le joueur a gagn� la partie.
    Parametres parametres;
    bool secondeChance;





};

#endif // JEU_H

