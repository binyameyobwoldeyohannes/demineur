#ifndef AFFICHAGEPERSONALISATION_H
#define AFFICHAGEPERSONALISATION_H

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include "Parametres.h"
#include <map>
#include <string>
#include "Grille.h"
#include "Cellule.h"

/**
 * @brief Classe responsable de l'affichage de la personnalisation.
 *
 * Cette classe gère l'affichage interactif permettant à l'utilisateur de personnaliser 
 * la largeur, la hauteur du plateau de jeu ainsi que le nombre de mines. Elle affiche 
 * les boutons pour augmenter ou diminuer ces valeurs, ainsi que les textes associés.
 */
class AffichagePersonalisation {
public:
    /**
     * @brief Constructeur.
     * Initialise le renderer et prépare les ressources graphiques nécessaires.
     * @param renderer Pointeur sur le SDL_Renderer utilisé pour le rendu graphique.
     */
    AffichagePersonalisation(SDL_Renderer* renderer);

    /**
     * @brief Destructeur.
     * Libère les ressources allouées (textures, police, etc.).
     */
    ~AffichagePersonalisation();

    /**
     * @brief Charge les textures nécessaires pour l'affichage de la personnalisation.
     */
    void loadTextures();

    /**
     * @brief Rend l'affichage de la personnalisation à l'écran.
     * @param grille La grille du jeu, servant de référence pour l'affichage.
     * @param parametres Les paramètres du jeu (largeur, hauteur, nombre de mines).
     */
    void render(const Grille &grille, const Parametres &parametres);

    /**
     * @brief Affiche un texte sur l'écran.
     * @param text Le texte à afficher.
     * @param x Position horizontale (x) d'affichage.
     * @param y Position verticale (y) d'affichage.
     * @param color Couleur du texte.
     */
    void renderText(const std::string &text, int x, int y, SDL_Color color);

    // Getters pour récupérer les zones des boutons

    /**
     * @brief Obtient la zone rectangulaire du bouton "Moins 10" pour la largeur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getMoins10_L() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Moins 1" pour la largeur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getMoins1_L() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Plus 1" pour la largeur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getPlus1_L() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Plus 10" pour la largeur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getPlus10_L() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Moins 10" pour la hauteur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getMoins10_H() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Moins 1" pour la hauteur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getMoins1_H() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Plus 1" pour la hauteur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getPlus1_H() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Plus 10" pour la hauteur.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getPlus10_H() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Moins 100" pour le nombre de mines.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getMoins100_M() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Moins 10" pour le nombre de mines.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getMoins10_M() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Moins 1" pour le nombre de mines.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getMoins1_M() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Plus 1" pour le nombre de mines.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getPlus1_M() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Plus 10" pour le nombre de mines.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getPlus10_M() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Plus 100" pour le nombre de mines.
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getPlus100_M() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Charger".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getCharger() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Jouer".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getJouer() const;

    /**
     * @brief Obtient la zone rectangulaire du bouton "Revenir Arrière".
     * @return Référence constante vers le SDL_Rect correspondant.
     */
    const SDL_Rect& getBoutonRevenirArriere() const;

private:
    SDL_Renderer* renderer;                         ///< Pointeur sur le renderer SDL utilisé pour le rendu graphique.
    std::map<std::string, SDL_Texture*> textures;   ///< Collection des textures chargées.
    TTF_Font* font;                                 ///< Police utilisée pour l'affichage du texte.
    SDL_Rect moins10_L, moins1_L, plus1_L, plus10_L;  ///< Boutons pour ajuster la largeur.
    SDL_Rect moins10_H, moins1_H, plus1_H, plus10_H;  ///< Boutons pour ajuster la hauteur.
    SDL_Rect moins100_M, moins10_M, moins1_M, plus1_M, plus10_M, plus100_M; ///< Boutons pour ajuster le nombre de mines.
    SDL_Rect charger, jouer;                        ///< Boutons pour charger ou commencer avec les paramètres personnalisés.
    SDL_Rect boutonRevenirArriere;                  ///< Bouton pour revenir au menu précédent.
    int ancienneLargeurFenetre;                     ///< Ancienne largeur de la fenêtre pour le recalcul des positions.
    int ancienneHauteurFenetre;                     ///< Ancienne hauteur de la fenêtre pour le recalcul des positions.
    int posX_texte;                                 ///< Position en x pour l'affichage des textes.
    int posY_largeur;                               ///< Position en y pour afficher la valeur de la largeur.
    int posY_hauteur;                               ///< Position en y pour afficher la valeur de la hauteur.
    int posY_mines;                                 ///< Position en y pour afficher le nombre de mines.
    int moinsX;                                     ///< Décalage en x pour les boutons de décrémentation.
    int taille_bouton;                              ///< Taille standard des boutons.
    int espacement;                                 ///< Espacement entre les boutons.
    int posX_texte_titre;                           ///< Position en x pour l'affichage du titre.
    int posY_texte_titre;                           ///< Position en y pour l'affichage du titre.
    int taille_charger_jouer;                       ///< Taille des boutons "Charger" et "Jouer".
    int posY_charger_jouer;                         ///< Position en y pour les boutons "Charger" et "Jouer".
    int plusX;                                      ///< Décalage en x pour les boutons d'incrémentation.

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

#endif // AFFICHAGEPERSONALISATION_H
