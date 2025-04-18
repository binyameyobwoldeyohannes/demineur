#include "AffichageNiveau.h"
#include "Parametres.h"
#include <iostream>

using namespace std;

// Constructeur : initialise le renderer et charge les textures nécessaires
AffichageNiveau::AffichageNiveau(SDL_Renderer *r)
    : renderer(r)
{
    loadTextures(); // Charge toutes les images en textures pour l'affichage
}

// Destructeur : libère les ressources graphiques allouées
AffichageNiveau::~AffichageNiveau()
{
    freeTextures(); // Détruit toutes les textures chargées
}

// Charge les images depuis les fichiers et crée les textures correspondantes
void AffichageNiveau::loadTextures()
{
    // Chargement du niveau facile
    SDL_Surface *surface = IMG_Load("data/niveau_facile.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load niveau_facile.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["niveau_facile"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("niveau_facile"); // Conserve l'ordre pour le rendu
        SDL_FreeSurface(surface);
    }

    // Chargement du niveau moyen
    surface = IMG_Load("data/niveau_moyen.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load niveau_moyen.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["niveau_moyen"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("niveau_moyen");
        SDL_FreeSurface(surface);
    }

    // Chargement du niveau difficile
    surface = IMG_Load("data/niveau_difficile.png");
    if (!surface)
    {
        cerr << "Erreur IMG_Load niveau_difficile.png: " << IMG_GetError() << endl;
    }
    else
    {
        textures["niveau_difficile"] = SDL_CreateTextureFromSurface(renderer, surface);
        ordreTextures.push_back("niveau_difficile");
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

// Rend les boutons et le fond selon le thème actuel
void AffichageNiveau::render(const vector<SDL_Rect> &boutons, const Parametres &parametres)
{
    // Définit la couleur de fond : blanc en mode clair, noir en mode sombre
    if (parametres.getTheme() == 0)
        SDL_SetRenderDrawColor(renderer, 255, 255, 255, 255);
    else
        SDL_SetRenderDrawColor(renderer, 0, 0, 0, 255);
    SDL_RenderClear(renderer); // Efface l'écran

    // Affiche chaque bouton dans l'ordre défini
    for (unsigned int i = 0; i < boutons.size() && i < ordreTextures.size(); ++i)
    {
        SDL_RenderCopy(renderer, textures[ordreTextures[i]], nullptr, &boutons[i]);
    }

    // Affiche la flèche de retour appropriée selon le thème
    if (parametres.getTheme() == 0)
        SDL_RenderCopy(renderer, textures["fleche_arriere"], nullptr, &boutonRevenirArriere);
    else
        SDL_RenderCopy(renderer, textures["fleche_arriere_nuit"], nullptr, &boutonRevenirArriere);

    SDL_RenderPresent(renderer); // Met à jour l'affichage
}

// Calcule les positions et tailles des boutons en fonction de la taille de la fenêtre
vector<SDL_Rect> AffichageNiveau::calculerBoutons()
{
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);

    // Définition de la taille standard des boutons
    int boutonLargeur = windowWidth / 3;
    int boutonHauteur = windowHeight / 10;
    int y = windowHeight / 5;                              // Position verticale de départ
    const int spacing = boutonHauteur + windowHeight / 18; // Espacement entre chaque bouton

    // Position et taille du bouton de retour
    int arriere_x = windowWidth * 0.1;
    int arriere_y = windowHeight * 0.07;
    int tailleBouton_x = windowWidth / 18;
    int tailleBouton_y = windowHeight / 18;

    vector<SDL_Rect> boutons;
    // Crée un rectangle pour chaque texture et l'ajoute à la liste
    for (unsigned int i = 0; i < ordreTextures.size(); ++i)
    {
        SDL_Rect rect = {
            (windowWidth - boutonLargeur) / 2,
            y,
            boutonLargeur,
            boutonHauteur};
        boutons.push_back(rect);
        y += spacing;
    }

    // Définit le rectangle du bouton "Revenir en arrière"
    boutonRevenirArriere = {arriere_x, arriere_y, tailleBouton_x, tailleBouton_y};

    return boutons; // Retourne tous les rectangles de boutons
}

// Libère toutes les textures stockées dans la map
void AffichageNiveau::freeTextures()
{
    for (auto &pair : textures)
    {
        if (pair.second)
        {
            SDL_DestroyTexture(pair.second); // Supprime la texture
        }
    }
    textures.clear(); // Vide la map
}

// Accesseur au rectangle du bouton de retour
const SDL_Rect &AffichageNiveau::getBoutonRevenirArriere() const
{
    return boutonRevenirArriere;
}