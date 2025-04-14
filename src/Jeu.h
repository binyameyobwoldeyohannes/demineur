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
 * @brief La classe Jeu g�re le d�roulement complet d'une partie de d�mineur.
 */
class Jeu {
public:
    /**
     * @brief Constructeur du jeu.
     * Initialise les composants de base.
     */
    Jeu(SDL_Window* window, SDL_Renderer* renderer);

    /**
     * @brief Destructeur du jeu.
     */
    ~Jeu();

    /**
     * @brief D�marre une nouvelle partie avec un premier clic s�curis�.
     * @param x Coordonn�e x du premier clic.
     * @param y Coordonn�e y du premier clic.
     */
    void demarrerJeu(int x, int y);

    /**
     * @brief Met � jour l'�tat du jeu.
     * Traite la boucle principale en combinant la gestion des �v�nements,
     * la mise � jour de la grille et l'affichage.
     */
    void update();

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
     * @brief G�re la fin de la partie.
     * Met � jour l'�tat de fin de jeu et d�clenche les actions associ�es.
     */
    void finirJeu(bool gagner, int temps);

    /**
     * @brief Affiche l'�tat actuel du jeu.
     * Peut inclure l'affichage de la grille, du score, etc.
     */
    void afficherJeu() const;

    /**
     * @brief Traite les �v�nements utilisateur.
     * D�l�gue la gestion aux composants EventHandler et Parametres si n�cessaire.
     */
    void gererEvenements();

    /**
     * @brief Joue les effets sonores en fonction des actions du jeu.
     */
    void jouerAudio() const;

    /**
     * @brief Permet de jouer au d�mineur directement dans la console.
     * L'utilisateur peut r�v�ler des cases et poser des drapeaux.
     */
    void jouerEnConsole();

    /**
     * @brief Teste les fonctionnalit�s principales de la classe Jeu.
     */
    static void testRegression();


    // Nouvelle fonction pour jouer avec l'affichage graphique
void jouerAvecAffichage (int largeur, int hauteur, int mines);
void lancerNiveau();
void lancerCompetition();
void lancerJeuConsole();
void lancerJeuAffichage();
void lancerParametres();
void basculerPleinecran();
void lancerPersonalisation();
void reJouer();
void redimensionnerJeu();






private:
    SDL_Window* window;                        ///< Pointeur sur la fen�tre SDL
    SDL_Renderer* renderer;                    ///< Pointeur sur le renderer SDL
    Grille grille;        // La grille du d�mineur.
    bool finJeu;          // Indique si la partie est termin�e.
    bool victoire;        // Indique si le joueur a gagn� la partie.
    Parametres parametres;
    bool quitterApplication;
    Audio audio;
    bool secondeChance;





};

#endif // JEU_H

