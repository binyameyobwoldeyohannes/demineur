#ifndef AFFICHAGEPARAMETRESMENU_H
#define AFFICHAGEPARAMETRESMENU_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <map>
#include <string>
#include "Parametres.h"

/**
 * @brief Classe responsable de l'affichage du menu des paramètres du démineur.
 *
 * Cette classe gère le chargement des textures, l'affichage graphique et le rendu des différents 
 * éléments interactifs (boutons, textes) du menu des paramètres.
 */
class AffichageParametresMenu {
public:
    /**
     * @brief Constructeur.
     * Initialise le renderer, charge les ressources graphiques de base et prépare l'affichage.
     * @param renderer Pointeur sur le SDL_Renderer utilisé pour le rendu graphique.
     */
    AffichageParametresMenu(SDL_Renderer* renderer);

    /**
     * @brief Destructeur.
     * Libère les ressources allouées, telles que les textures et la police.
     */
    ~AffichageParametresMenu();

    /**
     * @brief Charge les textures nécessaires pour l'affichage du menu des paramètres.
     */
    void loadTextures();

    /**
     * @brief Rend à l'écran le menu des paramètres.
     * @param parametres Les paramètres du jeu, qui peuvent influencer l'affichage (dimensions, options, etc.).
     */
    void render(const Parametres &parametres);

    /**
     * @brief Affiche un texte sur l'écran.
     * @param text Le texte à afficher.
     * @param x Position en abscisse où le texte sera rendu.
     * @param y Position en ordonnée où le texte sera rendu.
     * @param color Couleur du texte.
     */
    void renderText(const std::string &text, int x, int y, SDL_Color color);

    // Getters pour récupérer les zones des boutons SDL_Rect

    /**
     * @brief Obtient la zone rectangulaire du bouton "Activer Mode Nuit".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getActiverModeNuit() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Activer Son".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getActiverSon() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Activer Seconde Chance".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getActiverSecondeChance() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Désactiver Mode Nuit".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getDesactiverModeNuit() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Désactiver Son".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getDesactiverSon() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Désactiver Seconde Chance".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getDesactiverSecondeChance() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Revenir Arrière".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getBoutonRevenirArriere() const;

private:
    SDL_Renderer* renderer;                           ///< Pointeur sur le SDL_Renderer utilisé pour le rendu
    std::map<std::string, SDL_Texture*> textures;     ///< Collection des textures chargées
    TTF_Font* font;                                   ///< Police utilisée pour l'affichage du texte
    SDL_Rect activerModeNuit, activerSon, activerSecondeChance; ///< Zones des boutons pour activer les options
    SDL_Rect desactiverModeNuit, desactiverSon, desactiverSecondeChance; ///< Zones des boutons pour désactiver les options
    SDL_Rect boutonRevenirArriere;                    ///< Zone du bouton permettant de revenir en arrière
    int ancienneLargeurFenetre;                       ///< Ancienne largeur de la fenêtre (pour recalculer les positions)
    int ancienneHauteurFenetre;                       ///< Ancienne hauteur de la fenêtre (pour recalculer les positions)
    int posX_texte;                                   ///< Position en abscisse pour l'affichage des textes
    int posY_nuit;                                    ///< Position en ordonnée pour le bouton Mode Nuit
    int posY_son;                                     ///< Position en ordonnée pour le bouton Son
    int posY_secondeChance;                           ///< Position en ordonnée pour le bouton Seconde Chance
    int taille_bouton;                                ///< Taille standard des boutons
    int posX_secondeChance;                           ///< Position en abscisse pour le bouton Seconde Chance
    int posX_texte_titre;                             ///< Position en abscisse pour le titre du menu
    int posY_texte_titre;                             ///< Position en ordonnée pour le titre du menu
    int posX;                                         ///< Position en abscisse de base pour les éléments (utilisation interne)

    /**
     * @brief Libère les textures chargées.
     *
     * Parcourt la collection des textures et libère la mémoire allouée pour chacune.
     */
    void freeTextures();

    /**
     * @brief Calcule les positions et dimensions des boutons en fonction de la taille de la fenêtre.
     * @param windowWidth Largeur actuelle de la fenêtre.
     * @param windowHeight Hauteur actuelle de la fenêtre.
     */
    void calculerBoutons(int windowWidth, int windowHeight);
};

#endif // AFFICHAGEPARAMETRESMENU_H
