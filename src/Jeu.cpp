#include "Jeu.h"
#include "Grille.h"
#include "Affichage.h"

#include <iostream>
#include <cassert>  // Pour les assertions


using namespace std;

// Constructeur du jeu
Jeu::Jeu()
    : grille(9, 9, 10),
      finJeu(false),
      victoire(false),
      affichage(nullptr) {
    // Initialiser SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        cerr << "Erreur SDL_Init: " << SDL_GetError() << endl;
    }
    // Initialiser SDL_image pour supporter PNG (ajuste IMG_INIT_* si besoin)

    if (!(IMG_Init(IMG_INIT_PNG) & IMG_INIT_PNG))
    {
        cerr << "Erreur IMG_Init: " << IMG_GetError() << endl;
    }
    // Initialisation de SDL_ttf
    if (TTF_Init() == -1)
    {
        cerr << "Erreur lors de l'initialisation de SDL_ttf: " << TTF_GetError() << endl;
    }
    // Création de la fenêtre
    window = SDL_CreateWindow("Demineur",
                              SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED,
                              640, 480, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window)
    {
        cerr << "Erreur lors de la creation de la fenetre: " << SDL_GetError() << endl;
    }

    // Création du renderer
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED | SDL_RENDERER_PRESENTVSYNC);
    if (!renderer)
    {
        cerr << "Erreur lors de la creation du renderer: " << SDL_GetError() << endl;
    }
}

Jeu::~Jeu()
{

    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);
    IMG_Quit();
    SDL_Quit();
}

// Démarre une nouvelle partie avec un premier clic
void Jeu::demarrerJeu(int x, int y)
{
    finJeu = false;
    victoire = false;
    grille.genererMines(x, y);
    cout << "Jeu demarre. Nouvelle grille generee." << endl;
}

// Vérifie si toutes les cellules non minées sont révélées
void Jeu::verifierVictoire()
{
    if (grille.estComplete())
    {
        victoire = true;
        finJeu = true;
        cout << "Victoire ! Toutes les cellules sans mine ont ete revelees." << endl;
    }
}

// Affiche la grille de jeu en cachant les cases non révélées
void Jeu::afficherJeu() const
{
    cout << "   ";
    for (int x = 0; x < grille.getLargeur(); ++x)
        cout << x << " ";
    cout << endl;

    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        cout << y << "  ";
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            if (!grille.estDevoilee(x, y))
            {
                if (grille.aDrapeau(x, y))
                {
                    cout << "D ";
                }
                else if (grille.contientMine(x, y) && finJeu)
                {
                    cout << "M ";
                }
                else
                {
                    cout << "# ";
                }
            }
            else if (grille.contientMine(x, y))
            {
                cout << "M ";
            }
            else
            {
                cout << grille.getAdjacentMines(x, y) << " ";
            }
        }
        cout << endl;
    }
}

void Jeu::jouerAvecAffichage()
{
affichage = new Affichage(renderer); // Création de l'affichage
    bool premierClic = true;
    SDL_Event event;

    while (!finJeu)
    {
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                finJeu = true;
                break;
            }



            if (event.type == SDL_MOUSEBUTTONDOWN)
            {
                int x, y;
                SDL_GetMouseState(&x, &y);
                int largeur_click = x / 32, hauteur_click = y / 32;

                if (largeur_click >= 0 && largeur_click < grille.getLargeur() && hauteur_click >= 0 && hauteur_click < grille.getHauteur())
                {


                    if (event.button.button == SDL_BUTTON_LEFT)
                    {
                        if (grille.aDrapeau(largeur_click, hauteur_click))
                        {
                            cout << "Vous ne pouvez pas révéler une case avec un drapeau !" << endl;
                        }
                        else
                        {
                            if (premierClic)
                            {
                                demarrerJeu(largeur_click, hauteur_click);
                                affichage->startChrono();

                                premierClic = false;
                            }
                            if (grille.revelerCase(largeur_click, hauteur_click) && !grille.aDrapeau(largeur_click, hauteur_click))
                            {
                                finJeu = true;

                                grille.revelerMine(largeur_click,hauteur_click);

                                cout << "BOOM ! Vous avez touché une mine. Partie terminée." << endl;
                            }
                        }
                    }
                    else if (event.button.button == SDL_BUTTON_RIGHT)
                    {
                        grille.basculerDrapeau(largeur_click, hauteur_click);
                    }
                }
            }
        }

        verifierVictoire();

        if (affichage)
        {
            affichage->render(grille);
        }
        SDL_Delay(10);
    }

    // Nettoyage de la mémoire
    if (finJeu)
    {
        SDL_Delay(3000);
        delete affichage;
        affichage = nullptr;
    }



    if (victoire)
    {
        cout << "Félicitations ! Vous avez gagné !" << endl;
    }
}



void Jeu::jouerEnConsole()
{
    int x, y;
    char action;
    bool premierClic = true;

    while (!finJeu)
    {
        afficherJeu();
        cout << "Entrez une action (R pour reveler, D pour drapeau, Q pour quitter) suivie des coordonnees x y : ";
        cin >> action;
        if (action == 'Q' || action == 'q')
        {
            cout << "Partie abandonnee." << endl;
            break;
        }
        cin >> x >> y;

        if (x < 0 || x >= grille.getLargeur() || y < 0 || y >= grille.getHauteur())
        {
            cout << "Coordonnees invalides. Reessayez." << endl;
            continue;
        }

        if (action == 'R' || action == 'r')
        {
            if (grille.aDrapeau(x, y))
            {
                cout << "Vous ne pouvez pas reveler une case avec un drapeau !" << endl;
                continue;
            }
            if (premierClic)
            {
                demarrerJeu(x, y);
                premierClic = false;
            }
            if (grille.revelerCase(x, y) && !grille.aDrapeau(x, y))
            {
                finJeu = true;
                afficherJeu();
                cout << "BOOM ! Vous avez touche une mine. Partie terminee." << endl;
            }
            verifierVictoire();
        }
        else if (action == 'D' || action == 'd')
        {
            grille.basculerDrapeau(x, y);
        }
        else
        {
            cout << "Action invalide. Utilisez R pour reveler ou D pour drapeau." << endl;
        }
    }

}


// Test de régression
void Jeu::testRegression()
{
    Jeu testJeu,testJeu1,testJeu2;
    assert(!testJeu.finJeu);
    assert(!testJeu.victoire);
    testJeu.demarrerJeu(0, 0);
    assert(testJeu.finJeu == false);
    assert(testJeu.victoire == false);
    testJeu1.grille.basculerDrapeau(2, 2);
    assert(testJeu1.grille.aDrapeau(2,2) == true);
    testJeu1.grille.basculerDrapeau(2, 2);
    assert(testJeu1.grille.aDrapeau(2,2) == false);

    for (int y = 0; y < testJeu2.grille.getHauteur(); ++y)
    {
        for (int x = 0; x < testJeu2.grille.getLargeur(); ++x)
        {
            if (!testJeu2.grille.contientMine(x,y))
            {
                testJeu2.grille.revelerCase(x,y);
            }
        }
    }
    testJeu2.verifierVictoire();
    assert(testJeu2.victoire == true);
    assert(testJeu2.finJeu == true);
    cout << "Test de regression Jeu : OK" << endl;
}
