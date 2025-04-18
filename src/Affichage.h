#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <map>
#include <string>
#include "Grille.h"
#include "Cellule.h"
#include "Parametres.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>

/**
 * @brief La classe Affichage gère l'affichage graphique du démineur via SDL2.
 *
 * Elle s'occupe de charger les textures nécessaires
 * (cases, mines, drapeaux, chiffres, etc.). Elle permet ensuite de rendre la grille du jeu.
 */
class Affichage {
public:
    /**
     * @brief Constructeur.
     * Initialise le renderer et les ressources graphiques.
     * @param renderer Pointeur sur le SDL_Renderer utilisé pour le rendu.
     */
    Affichage(SDL_Renderer* renderer);

    /**
     * @brief Destructeur.
     * Libère les ressources allouées (textures, police).
     */
    ~Affichage();

    /**
     * @brief Charge les textures nécessaires pour l'affichage du jeu.
     */
    void loadTextures();

    /**
     * @brief Rend la grille du jeu sur l'écran.
     * @param grille La grille du démineur à afficher.
     * @param parametres Les paramètres du jeu (par exemple, dimensions, compteurs, etc.).
     */
    void render(const Grille &grille, const Parametres &parametres);

    /**
     * @brief Affiche un texte à l'écran.
     * @param text Le texte à afficher.
     * @param x Position en x où le texte sera affiché.
     * @param y Position en y où le texte sera affiché.
     * @param color Couleur du texte.
     */
    void renderText(const std::string &text, int x, int y, SDL_Color color);

    /**
     * @brief Démarre le chronomètre du jeu.
     */
    void startChrono();

    /**
     * @brief Arrête le chronomètre du jeu.
     */
    void finChrono();

    /**
     * @brief Obtient le temps écoulé depuis le démarrage du chronomètre.
     * @return Le temps écoulé en millisecondes.
     */
    int getElapsedTime() const;


    /**
     * @brief Calcule et met à jour les dimensions des cellules de la grille.
     * @param grille La grille du jeu.
     */
    void calculerDimensionsCellules(const Grille &grille);

    /**
     * @brief Obtient la largeur d'une cellule.
     * @return La largeur en pixels d'une cellule.
     */
    int getCelluleLargeur() const;

    /**
     * @brief Obtient la hauteur d'une cellule.
     * @return La hauteur en pixels d'une cellule.
     */
    int getCelluleHauteur() const;

    /**
     * @brief Obtient la marge utilisée entre les cellules.
     * @return La marge en pixels.
     */
    int getMarge() const;

    /**
     * @brief Met à jour la position des éléments graphiques en fonction de la grille.
     * @param grille La grille du jeu.
     */
    void mettreAJourPos(const Grille& grille);

    /**
     * @brief Obtient la zone rectangulaire du bouton d'activation du son.
     * @return Un SDL_Rect constant représentant la zone du bouton.
     */
    const SDL_Rect& getActiverSon() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton de désactivation du son.
     * @return Un SDL_Rect constant représentant la zone du bouton.
     */
    const SDL_Rect& getDesactiverSon() const;

    /**
     * @brief Obtient la zone rectangulaire du drapeau.
     * @return Un SDL_Rect constant représentant la zone d'affichage du drapeau.
     */
    const SDL_Rect& getDest_drapeau() const;

private:
    std::map<std::string, SDL_Texture*> textures;  ///< Collection des textures chargées
    SDL_Renderer* renderer;                         ///< Pointeur sur le renderer SDL utilisé pour l'affichage
    TTF_Font* font;                                 ///< Police utilisée pour l'affichage du texte
    Uint32 startTime;                               ///< Temps de démarrage du jeu (pour le chronomètre)
    bool chrono;                                    ///< Indique si le chronomètre est actif
    int elapsedTime;                                ///< Temps écoulé du chronomètre en millisecondes
    int ancienneLargeurFenetre;                     ///< Stocke l'ancienne largeur de la fenêtre pour le redimensionnement
    int ancienneHauteurFenetre;                     ///< Stocke l'ancienne hauteur de la fenêtre pour le redimensionnement
    int ancienneGrilleLargeur;                      ///< Stocke l'ancienne largeur de la grille
    int ancienneGrilleHauteur;                      ///< Stocke l'ancienne hauteur de la grille
    int celluleLargeur;                             ///< Largeur d'une cellule
    int celluleHauteur;                             ///< Hauteur d'une cellule
    int marge;                                      ///< Marge entre les cellules
    int iconSize;                                   ///< Taille des icônes en largeur
    int iconSize_y;                                 ///< Taille des icônes en hauteur
    int haut_y;                                     ///< Position en y pour l'affichage des éléments en haut
    int horloge_x;                                  ///< Position en x de l'horloge
    int drapeau_x;                                  ///< Position en x du drapeau
    int son_x;                                      ///< Position en x de l'icône du son
    int ancienneLargeurFenetrePos;                  ///< Ancienne largeur de la fenêtre pour la mise à jour des positions
    int ancienneHauteurFenetrePos;                  ///< Ancienne hauteur de la fenêtre pour la mise à jour des positions
    int scoreTexte_x;                               ///< Position en x du texte du score
    int horlogeTexte_x;                             ///< Position en x du texte de l'horloge
    int drapeauTexte_x;                             ///< Position en x du texte associé au drapeau
    SDL_Rect activerSon, desactiverSon;             ///< Rectangles définissant les zones des boutons pour activer/désactiver le son
    SDL_Rect dest_drapeau;                          ///< Rectangle définissant la zone d'affichage du drapeau

    /**
     * @brief Libère les textures chargées.
     */
    void freeTextures();
};

#endif // AFFICHAGE_H
