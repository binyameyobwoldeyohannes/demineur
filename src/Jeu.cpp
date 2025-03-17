#include "Jeu.h"
#include "Grille.h"


#include <iostream>
#include <cassert>  // Pour les assertions

using namespace std;

// Constructeur du jeu
Jeu::Jeu()
    : grille(10, 10, 9),  // Exemple : 9x9 avec 45 mines
      finJeu(false),
      victoire(false) {}

Jeu::~Jeu() {}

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
    bool reveleCase = testJeu.grille.revelerCase(1, 1);
    assert(testJeu.grille.estDevoilee(1,1));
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
