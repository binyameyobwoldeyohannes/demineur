#include "AffichageCompetition.h"
#include "Parametres.h"
#include <iostream>

using namespace std;

// Constructeur : initialise le renderer et charge les textures utilisées
AffichageCompetition::AffichageCompetition(SDL_Renderer *r)
    : renderer(r)
{
    loadTextures();  // Chargement des images en textures
}

// Destructeur : libère les ressources graphiques
AffichageCompetition::~AffichageCompetition()
{
    freeTextures();  // Destruction de toutes les textures chargées
}

// Charge en mémoire et convertit en textures les fichiers d'image nécessaires
void AffichageCompetition::loadTextures()
{
    SDL_Surface *surface = IMG_Load("data/1_minute.png");
    if (!surface)
    {
        // Affiche une erreur si le fichier n'a pas pu être chargé
        cerr << "Erreur IMG_Load 1_minute.png: " << IMG_GetError() << endl;
    }
    else
    {
        // Crée une texture à partir de la surface et conserve l'ordre pour le rendu
        textures["1_minute"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("1_minute");
        SDL_FreeSurface(surface);  // Libère la surface temporaire
    }

    // Même procédé pour l'image "3_minutes"
    surface = IMG_Load("data/3_minutes.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load 3_minutes.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["3_minutes"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("3_minutes");
        SDL_FreeSurface(surface);
    }

    // Chargement de "5_minutes"
    surface = IMG_Load("data/5_minutes.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load 5_minutes.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["5_minutes"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("5_minutes");
        SDL_FreeSurface(surface);
    }

    // Chargement de la flèche de retour (jour)
    surface = IMG_Load("data/fleche_arriere.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load fleche_arriere.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["fleche_arriere"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }

    // Chargement de la flèche de retour (nuit)
    surface = IMG_Load("data/fleche_arriere_nuit.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load fleche_arriere_nuit.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["fleche_arriere_nuit"] = SDL_CreateTextureFromSurface(renderer, surface);
        SDL_FreeSurface(surface);
    }
}

// Rendu des boutons et de la scène en fonction du thème actuel
void AffichageCompetition::render(const vector<SDL_Rect> &boutons, const Parametres &parametres)
{
    // Choix de la couleur de fond : blanc pour thème clair, noir pour thème sombre
    if (parametres.getTheme() == 0)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer);  // Efface l'écran avec la couleur choisie

    // Affiche chaque texture de bouton dans l'ordre calculé
    for (unsigned int i = 0; i < boutons.size() && i < ordreTextures.size(); ++i)
    {
        SDL_RenderCopy(renderer, textures[ordreTextures[i]], nullptr, &boutons[i]);
    }

    // Affiche la flèche de retour selon le thème
    if (parametres.getTheme() == 0)
        SDL_RenderCopy(renderer, textures["fleche_arriere"], nullptr, &boutonRevenirArriere);
    else
        SDL_RenderCopy(renderer, textures["fleche_arriere_nuit"], nullptr, &boutonRevenirArriere);

    SDL_RenderPresent(renderer);  // Présente le rendu à l'écran
}

// Calcule la position et la taille des boutons en fonction de la taille de la fenêtre
vector<SDL_Rect> AffichageCompetition::calculerBoutons()
{
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);  // Récupère la résolution actuelle

    // Dimensions standard pour les boutons
    int boutonLargeur = windowWidth / 3;
    int boutonHauteur = windowHeight / 10;
    int y = windowHeight / 5;  // Position verticale de départ
    const int spacing = boutonHauteur + windowHeight / 18;  // Espacement entre chaque bouton

    // Position et taille pour le bouton de retour
    int arriere_x = windowWidth * 0.1;
    int arriere_y = windowHeight * 0.07;
    int tailleBouton_x = windowWidth / 18;
    int tailleBouton_y = windowHeight / 18;

    vector<SDL_Rect> boutons;
    // Génère un SDL_Rect pour chaque texture dans l'ordre
    for (unsigned int i = 0; i < ordreTextures.size(); ++i)
    {
        SDL_Rect rect = {
            (windowWidth - boutonLargeur) / 2,
            y,
            boutonLargeur,
            boutonHauteur};
        boutons.push_back(rect);
        y += spacing;  // Passe à la ligne suivante
    }

    // Détermine le SDL_Rect du bouton de retour vers l'arrière
    boutonRevenirArriere = {arriere_x, arriere_y, tailleBouton_x, tailleBouton_y};

    return boutons;  // Retourne la liste des rectangles de boutons
}

// Libération de toutes les textures mémorisées
void AffichageCompetition::freeTextures()
{
    for (auto &pair : textures)
    {
        if (pair.second)
        {
            SDL_DestroyTexture(pair.second);  // Détruit la texture
        }
    }
    textures.clear();  // Vide la map
}

// Accesseur en lecture du rectangle du bouton "Revenir en arrière"
const SDL_Rect &AffichageCompetition::getBoutonRevenirArriere() const { return boutonRevenirArriere; }
