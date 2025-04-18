#include "JeuConsole.h"
#include "Grille.h"
#include "Parametres.h"
#include <iomanip>

#include <iostream>
#include <cassert> // Pour les assertions

using namespace std;

// Constructeur du Jeu
JeuConsole::JeuConsole()
    : grille(9, 9, 10),
      finJeu(false),
      victoire(false)

{
}

// Destructeur
JeuConsole::~JeuConsole()
{
}

// D�marre une nouvelle partie avec un premier clic
void JeuConsole::demarrerJeu(int x, int y)
{
    finJeu = false;
    victoire = false;
    grille.genererMines(x, y);
    cout << "Jeu demarre. Nouvelle grille generee." << endl;
}

// V�rifie si toutes les cellules non min�es sont r�v�l�es
void JeuConsole::verifierVictoire()
{
    if (grille.estComplete())
    {
        victoire = true;
        finJeu = true;
        cout << "Victoire ! Toutes les cellules sans mine ont ete revelees." << endl;
    }
}

// Affiche la grille de jeu en cachant les cases non r�v�l�es
void JeuConsole::afficherJeu() const
{
    cout << "    "; // Espace initial pour l'alignement des colonnes
    for (int x = 0; x < grille.getLargeur(); ++x)
        cout << setw(3) << x;
    cout << endl;

    for (int y = 0; y < grille.getHauteur(); ++y)
    {
        cout << setw(3) << y << " "; // Affiche l�indice de la ligne align�
        for (int x = 0; x < grille.getLargeur(); ++x)
        {
            if (!grille.estDevoilee(x, y))
            {
                if (grille.aDrapeau(x, y))
                    cout << setw(3) << "D";
                else if (grille.contientMine(x, y) && finJeu)
                    cout << setw(3) << "M";
                else
                    cout << setw(3) << "#";
            }
            else if (grille.contientMine(x, y))
            {
                cout << setw(3) << "M";
            }
            else
            {
                cout << setw(3) << grille.getAdjacentMines(x, y);
            }
        }
        cout << endl;
    }
}

// Lance le jeu en mode console : propose à l'utilisateur des choix...
void JeuConsole::lancerJeuConsole()
{
    int choix;
    cout << "Choisissez la difficulte :" << endl;
    cout << "1. Facile (9x9, 9 mines)" << endl;
    ;
    cout << "2. Moyen (16x16, 40 mines)" << endl;
    cout << "3. Difficile (30x16, 99 mines)" << endl;
    cout << "4. Personnalisee" << endl;
    cout << "5. Charger une configuration sauvegardee" << endl;
    cout << "Votre choix : ";
    cin >> choix;

    int largeur, hauteur, mines;

    switch (choix)
    {
    case 1:
        largeur = 9;
        hauteur = 9;
        mines = 9;
        break;
    case 2:
        largeur = 16;
        hauteur = 16;
        mines = 40;
        break;
    case 3:
        largeur = 30;
        hauteur = 16;
        mines = 99;
        break;
    case 4:
        cout << "Entrez la largeur (1-35) : ";
        cin >> largeur;
        cout << "Entrez la hauteur (1-25) : ";
        cin >> hauteur;
        if (largeur < 1 || largeur > 35 || hauteur < 1 || hauteur > 25)
        {
            cout << "Dimensions invalides. Abandon." << endl;
            return;
        }
        cout << "Entrez le nombre de mines (0 - " << (largeur * hauteur - 1) << ") : ";
        cin >> mines;
        if (mines < 0 || mines >= largeur * hauteur)
        {
            cout << "Nombre de mines invalide. Abandon." << endl;
            return;
        }
        break;
    case 5:
        parametres.load();
        largeur = parametres.getTailleGrille().first;
        hauteur = parametres.getTailleGrille().second;
        mines = parametres.getNbMines();
        cout << "Configuration chargee : " << largeur << "x" << hauteur << ", " << mines << " mines." << endl;
        break;
    default:
        cout << "Choix invalide. Abandon." << endl;
        return;
    }

    // Proposer la sauvegarde si choix 1 � 4
    if (choix >= 1 && choix <= 4)
    {
        int saveChoice;
        cout << "Voulez-vous sauvegarder cette configuration ? : " << endl;
        cout << "1. Oui" << endl;
        cout << "2. Non" << endl;
        cin >> saveChoice;
        if (saveChoice == 1)
        {
            parametres.setTailleGrille({largeur, hauteur});
            parametres.setNbMines(mines);
            parametres.save();
            cout << "Configuration sauvegardee." << endl;
        }
    }

    // Mettre � jour la grille avec la configuration choisie
    grille = Grille(largeur, hauteur, mines);
    jouerEnConsole();
}

// Permettre de jouer en mode console.
void JeuConsole::jouerEnConsole()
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

// Test de r�gression
void JeuConsole::testRegression()
{
    JeuConsole testJeu, testJeu1, testJeu2;
    assert(!testJeu.finJeu);
    assert(!testJeu.victoire);
    testJeu.demarrerJeu(0, 0);
    assert(testJeu.finJeu == false);
    assert(testJeu.victoire == false);
    testJeu1.grille.basculerDrapeau(2, 2);
    assert(testJeu1.grille.aDrapeau(2, 2) == true);
    testJeu1.grille.basculerDrapeau(2, 2);
    assert(testJeu1.grille.aDrapeau(2, 2) == false);

    for (int y = 0; y < testJeu2.grille.getHauteur(); ++y)
    {
        for (int x = 0; x < testJeu2.grille.getLargeur(); ++x)
        {
            if (!testJeu2.grille.contientMine(x, y))
            {
                testJeu2.grille.revelerCase(x, y);
            }
        }
    }
    testJeu2.verifierVictoire();
    assert(testJeu2.victoire == true);
    assert(testJeu2.finJeu == true);
    cout << "Test de regression Jeu Console: OK" << endl;
}
