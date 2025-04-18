#include "Grille.h"
#include "Cellule.h"
#include <cstdlib> // Pour rand()
#include <ctime>   // Pour srand()
#include <cassert>
#include <algorithm>
using namespace std;

// Constructeur
Grille::Grille(int largeur, int hauteur, int nbMines)
    : largeur(largeur), hauteur(hauteur), nbMines(nbMines), nbCasesRevelee(0), nbMinesRevelee(0), nbDrapeauRestant(nbMines), minesGenerees(false), xMineTouchee(-1), yMineTouchee(-1), cellules(hauteur, vector<Cellule>(largeur))
{
    srand(time(0)); // Initialisation du g�n�rateur de nombres al�atoires
}

// Destructeur
Grille::~Grille() {}

// G�n�re les mines en �vitant la premi�re case cliqu�e
void Grille::genererMines(int xExclu, int yExclu)
{
    minesGenerees = true;
    int minesPlacees = 0;
    while (minesPlacees < nbMines)
    {
        int x = rand() % largeur;
        int y = rand() % hauteur;

        // V�rifie que la case choisie n'est pas d�j� une mine et n'est pas la case exclue
        if ((x != xExclu || y != yExclu) && !cellules[y][x].contientMine())
        {
            cellules[y][x] = Cellule(true, cellules[y][x].aDrapeau());
            minesPlacees++;
        }
    }
    calculerMinesAdjacentes();
    calculerDrapeauxMalPlaces();
    calculerDrapeauxMalPlacesInverse();
}

void Grille::genererGrilleInverse()
{
    int x = rand() % largeur;
    int y = rand() % hauteur;
    int score_max = largeur * hauteur - nbMines;
    int caseARevelerDebut = 0.7 * score_max;
    genererMines(x, y);
    revelerCase(x, y);
    while (nbCasesRevelee < caseARevelerDebut)
    {
        int x1 = rand() % largeur;
        int y1 = rand() % hauteur;
        if (!cellules[y1][x1].contientMine() && !cellules[y1][x1].estDevoilee())
        {
            revelerCase(x1, y1);
        }
    }

    // Assurez que chaque mine possède au moins une cellule adjacente révélée

    for (int y_mine = 0; y_mine < hauteur; ++y_mine)
    {
        for (int x_mine = 0; x_mine < largeur; ++x_mine)
        {
            if (contientMine(x_mine, y_mine))
            {
                bool hasRevealed = false;

                for (int dx = -1; dx <= 1; ++dx)
                {
                    for (int dy = -1; dy <= 1; ++dy)
                    {
                        if (dx == 0 && dy == 0)
                            continue;
                        int nx = x_mine + dx;
                        int ny = y_mine + dy;
                        if (nx >= 0 && nx < largeur && ny >= 0 && ny < hauteur)
                        {
                            if (estDevoilee(nx, ny))
                            {
                                hasRevealed = true;
                                break;
                            }
                        }
                    }
                    if (hasRevealed)
                        break;
                }
                if (!hasRevealed)
                {

                    vector<pair<int, int>> candidates;
                    for (int dx = -1; dx <= 1; ++dx)
                    {
                        for (int dy = -1; dy <= 1; ++dy)
                        {
                            if (dx == 0 && dy == 0)
                                continue;
                            int nx = x_mine + dx;
                            int ny = y_mine + dy;
                            if (nx >= 0 && nx < largeur && ny >= 0 && ny < hauteur)
                            {
                                if (!contientMine(nx, ny) && !estDevoilee(nx, ny))
                                {
                                    candidates.emplace_back(nx, ny);
                                }
                            }
                        }
                    }
                    if (!candidates.empty())
                    {
                        int idx = rand() % candidates.size();
                        int nx = candidates[idx].first;
                        int ny = candidates[idx].second;
                        revelerCase(nx, ny);
                    }
                }
            }
        }
    }

    nbDrapeauRestantInverse = (largeur * hauteur - nbMines) - nbCasesRevelee;

    for (int y = 0; y < hauteur; ++y)
    {
        for (int x = 0; x < largeur; ++x)
        {
            if (estDevoilee(x, y))
            {
                cellulesGenereeDebut.emplace_back(x, y);
            }
        }
    }
}

void Grille::deplacerMines()
{
    int minesPlacees = 0;

    // On enl�ve toutes les mines au d�but sauf la mine r�v�l�e (si le joueur joue en seconde chance)
    for (int y1 = 0; y1 < hauteur; ++y1)
    {
        for (int x1 = 0; x1 < largeur; ++x1)
        {
            // Si la case contient une mine et qu'elle n'est pas r�v�l�e, on la supprime
            if (cellules[y1][x1].contientMine() && !cellules[y1][x1].estDevoilee())
                cellules[y1][x1] = Cellule(false, cellules[y1][x1].aDrapeau());

            // Si la mine est touch�e une fois en seconde chance
            if (cellules[y1][x1].contientMine() && cellules[y1][x1].estDevoilee())
            {
                minesPlacees = 1; // Marquer la mine d�j� touch�e
            }
        }
    }

    // Placer les mines restantes
    while (minesPlacees < nbMines)
    {
        int x = rand() % largeur;
        int y = rand() % hauteur;

        // V�rifie que la case choisie n'est pas d�j� une mine, n'est pas r�v�l�e et qu'elle est vide
        if (!cellules[y][x].estDevoilee() && !cellules[y][x].contientMine())
        {
            cellules[y][x] = Cellule(true, cellules[y][x].aDrapeau()); // Placer la mine
            minesPlacees++;
        }
    }

    // Recalculer les nombres autour de chaque case
    calculerMinesAdjacentes();
    calculerDrapeauxMalPlaces();
    calculerDrapeauxMalPlacesInverse();
}

void Grille::calculerMinesAdjacentes()
{
    for (int y = 0; y < hauteur; y++)
    {
        for (int x = 0; x < largeur; x++)
        {
            if (!cellules[y][x].contientMine())
            {
                int compteur = 0;

                for (int dx = -1; dx <= 1; dx++)
                {
                    for (int dy = -1; dy <= 1; dy++)
                    {
                        int nx = x + dx;
                        int ny = y + dy;

                        if (nx >= 0 && nx < largeur && ny >= 0 && ny < hauteur && cellules[ny][nx].contientMine())
                            compteur++;
                    }
                }
                cellules[y][x].setAdjacentMines(compteur);
            }
        }
    }
}

bool Grille::revelerCase(int x, int y)
{
    if (x < 0 || x >= largeur || y < 0 || y >= hauteur)
        return false;

    if (cellules[y][x].estDevoilee())
    {
        // Utiliser la fonction existante pour calculer les drapeaux adjacents
        calculerDrapeauxAdjacents(x, y);
        const int drapeauxAdjacents = cellules[y][x].getAdjacentDrapeaux();

        if (drapeauxAdjacents == cellules[y][x].getAdjacentMines())
        {
            for (int dx = -1; dx <= 1; dx++)
            {
                for (int dy = -1; dy <= 1; dy++)
                {
                    if (dx == 0 && dy == 0)
                        continue;

                    const int nx = x + dx;
                    const int ny = y + dy;

                    if (nx >= 0 && nx < largeur &&
                        ny >= 0 && ny < hauteur &&
                        !aDrapeau(nx, ny) &&
                        !estDevoilee(nx, ny))
                    {
                        if (revelerCase(nx, ny))
                        {
                            return true; // Propagation imm�diate si mine trouv�e
                        }
                    }
                }
            }
        }
        return false;
    }

    cellules[y][x].reveler();

    if (cellules[y][x].contientMine())
    {
        nbMinesRevelee++;
        xMineTouchee = x;
        yMineTouchee = y;
        return true;
    }

    if (!cellules[y][x].contientMine())
    {
        nbCasesRevelee++;
        nbDrapeauRestantInverse--;
        if (cellules[y][x].getAdjacentMines() == 0)
        {
            // Effet de cascade si la case n'a pas de mines adjacentes
            revelerEnCascade(x, y);
        }
    }

    return false;
}

void Grille::calculerDrapeauxAdjacents(int x, int y)
{
    int compteur = 0;
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++)
        {
            if (dx == 0 && dy == 0)
                continue;
            int nx = x + dx;
            int ny = y + dy;
            if (nx >= 0 && nx < largeur &&
                ny >= 0 && ny < hauteur &&
                (aDrapeau(nx, ny) || (estDevoilee(nx, ny) && contientMine(nx, ny))))
            {
                compteur++;
            }
        }
    }

    cellules[y][x].setAdjacentDrapeaux(compteur);
}

// R�v�lation en cascade des cases vides adjacentes
void Grille::revelerEnCascade(int x, int y)
{
    for (int dx = -1; dx <= 1; dx++)
    {
        for (int dy = -1; dy <= 1; dy++)
        {
            int nx = x + dx;
            int ny = y + dy;

            if (nx >= 0 && nx < largeur && ny >= 0 && ny < hauteur && !cellules[ny][nx].estDevoilee())
            {
                if (aDrapeau(nx, ny))
                {
                    basculerDrapeau(nx, ny);
                }

                revelerCase(nx, ny);
            }
        }
    }
}

void Grille::revelerMine(int x, int y)
{

    // Parcourt toutes les cellules de la grille
    for (int i = 0; i < hauteur; i++)
    {
        for (int j = 0; j < largeur; j++)
        {
            // On exclut la cellule (x, y) d�j� g�r�e par revelerCase
            if (j == x && i == y)
                continue;
            // Si la cellule contient une mine et n'est pas encore r�v�l�e
            if (cellules[i][j].contientMine() && !cellules[i][j].estDevoilee())
            {
                // Si la cellule est marqu�e d'un drapeau, on le retire
                if (!cellules[i][j].aDrapeau())
                {

                    // Force la r�v�lation de la mine
                    cellules[i][j].reveler();
                }
            }
        }
    }
    calculerDrapeauxMalPlaces();
    calculerDrapeauxMalPlacesInverse();
}

void Grille::basculerDrapeau(int x, int y)
{
    if (x >= 0 && x < largeur && y >= 0 && y < hauteur)

    {
        cellules[y][x].basculerDrapeau();
        if (!cellules[y][x].estDevoilee())
        {
            if (aDrapeau(x, y))
            {
                nbDrapeauRestant--;
                nbDrapeauRestantInverse--;
            }
            else
            {
                nbDrapeauRestant++;
                nbDrapeauRestantInverse++;
            }
        }
        if (minesGenerees)
        {
            calculerDrapeauxMalPlaces();
            calculerDrapeauxMalPlacesInverse();
        }
    }
}

void Grille::EnleverTousDrapeaux()
{
    for (int y = 0; y < hauteur; y++)
    {
        for (int x = 0; x < largeur; x++)
        {
            if (aDrapeau(x, y))
            {
                basculerDrapeau(x, y);
            }
        }
    }
}

// V�rifie si toutes les cellules non min�es sont r�v�l�es
bool Grille::estComplete() const
{
    for (int y = 0; y < hauteur; y++)
    {
        for (int x = 0; x < largeur; x++)
        {
            if (!cellules[y][x].contientMine() && !cellules[y][x].estDevoilee())
                return false;
        }
    }
    return true;
}

bool Grille::estCompleteInverse() const
{
    for (int y = 0; y < hauteur; y++)
    {
        for (int x = 0; x < largeur; x++)
        {
            if (cellules[y][x].contientMine() && !cellules[y][x].estDevoilee())
                return false;
        }
    }
    return true;
}

// Retourne la largeur de la grille
int Grille::getLargeur() const { return largeur; }

// Retourne la hauteur de la grille
int Grille::getHauteur() const { return hauteur; }

// Retourne le nombre total de mines
int Grille::getNombreMines() const { return nbMines; }

bool Grille::contientMine(int x, int y) const
{
    // V�rifier si les coordonn�es sont dans les limites de la grille
    if (x < 0 || x >= largeur || y < 0 || y >= hauteur)
    {
        return false; // Hors de la grille, donc pas de mine
    }

    // Retourner si la cellule contient une mine
    return cellules[y][x].contientMine();
}

int Grille::getAdjacentMines(int x, int y) const
{
    // V�rifier si les coordonn�es sont hors de la grille
    if (x < 0 || x >= largeur || y < 0 || y >= hauteur)
    {
        return 0; // Hors des limites, on consid�re qu'il n'y a pas de mines adjacentes
    }

    // Retourner le nombre de mines adjacentes
    return cellules[y][x].getAdjacentMines();
}

bool Grille::estDevoilee(int x, int y) const { return cellules[y][x].estDevoilee(); }
bool Grille::aDrapeau(int x, int y) const { return cellules[y][x].aDrapeau(); }
int Grille::getNbCasesRevelee() const { return nbCasesRevelee; }
int Grille::getNbMinesRevelee() const { return nbMinesRevelee; }
int Grille::getNbDrapeauRestant() const { return nbDrapeauRestant; }
int Grille::getNbDrapeauRestantInverse() const { return nbDrapeauRestantInverse; }
int Grille::getXMineTouchee() const { return xMineTouchee; }
int Grille::getYMineTouchee() const { return yMineTouchee; }
void Grille::incrementationGrille(int increment_largeur, int increment_hauteur, int increment_mines)
{
    int increment_l = increment_largeur + largeur;
    int increment_h = increment_hauteur + hauteur;
    int increment_m = increment_mines + nbMines;

    if (increment_l >= 1 && increment_l <= 35)
    {
        largeur = increment_l;
    }
    if (increment_l < 1)
    {
        largeur = 1;
    }
    if (increment_l > 35)
    {
        largeur = 35;
    }
    if (increment_h >= 1 && increment_h <= 25)
    {
        hauteur = increment_h;
    }
    if (increment_h < 1)
    {
        hauteur = 1;
    }
    if (increment_h > 25)
    {
        hauteur = 25;
    }

    int mines_max = getHauteur() * getLargeur() - 1;

    if (increment_m >= 0 && increment_m <= mines_max)
    {
        nbMines = increment_m;
    }
    if (increment_m < 0)
    {
        nbMines = 0;
    }
    if (increment_m > mines_max)
    {
        nbMines = mines_max;
    }
}

void Grille::calculerDrapeauxMalPlaces()
{
    drapeauxMalPlaces.clear();
    for (int y = 0; y < hauteur; ++y)
    {
        for (int x = 0; x < largeur; ++x)
        {
            if (aDrapeau(x, y) && !contientMine(x, y))
            {
                drapeauxMalPlaces.emplace_back(x, y);
            }
        }
    }
}

void Grille::calculerDrapeauxMalPlacesInverse()
{
    drapeauxMalPlacesInverse.clear();
    for (int y = 0; y < hauteur; ++y)
    {
        for (int x = 0; x < largeur; ++x)
        {
            if (aDrapeau(x, y) && contientMine(x, y))
            {
                drapeauxMalPlacesInverse.emplace_back(x, y);
            }
        }
    }
}

bool Grille::estDansCellulesGenereeDebut(int x, int y) const
{
    std::pair<int, int> cible(x, y);
    return std::find(cellulesGenereeDebut.begin(), cellulesGenereeDebut.end(), cible) != cellulesGenereeDebut.end();
}

const vector<pair<int, int>> &Grille::getDrapeauxMalPlaces() const
{
    return drapeauxMalPlaces;
}

const vector<pair<int, int>> &Grille::getDrapeauxMalPlacesInverse() const
{
    return drapeauxMalPlacesInverse;
}

// Test de r�gression
void Grille::testRegression()
{
    Grille grille1(5, 5, 5);
    grille1.genererMines(2, 2);
    Grille grille2(2, 2, 3);
    grille2.genererMines(0, 0);
    Grille grille3(2, 2, 0);
    Grille grille4(2, 2, 0);

    // V�rification des dimensions
    assert(grille1.getLargeur() == 5);
    assert(grille1.getHauteur() == 5);
    assert(grille1.getNombreMines() == 5);
    assert(grille2.getLargeur() == 2);
    assert(grille2.getHauteur() == 2);
    assert(grille2.getNombreMines() == 3);

    // Test de r�v�lation
    assert(!grille1.revelerCase(2, 2));
    assert(!grille2.revelerCase(0, 0));
    assert(grille2.revelerCase(0, 1));
    assert(grille2.revelerCase(1, 1));
    assert(grille2.revelerCase(1, 0));
    assert(grille2.contientMine(0, 1));
    assert(grille2.contientMine(1, 1));
    assert(grille2.contientMine(1, 0));
    assert(grille2.getAdjacentMines(0, 0) == 3);
    assert(!grille3.revelerCase(1, 1));

    grille4.basculerDrapeau(1, 1);
    assert(grille4.aDrapeau(1, 1) == true);

    grille4.basculerDrapeau(1, 1);
    assert(grille4.aDrapeau(1, 1) == false);

    // V�rification de la victoire
    assert(!grille1.estComplete());
    assert(grille2.estComplete());
    assert(grille3.estComplete());

    // Test de l'incr�mentation et des limites
    Grille grille5(10, 10, 10);
    grille5.incrementationGrille(-15, -15, -20); // Descente sous les limites
    assert(grille5.getLargeur() == 1);
    assert(grille5.getHauteur() == 1);
    assert(grille5.getNombreMines() == 0);

    grille5.incrementationGrille(100, 100, 1000); // D�passe les limites max
    assert(grille5.getLargeur() == 35);
    assert(grille5.getHauteur() == 25);
    int minesMax = grille5.getLargeur() * grille5.getHauteur() - 1;
    assert(grille5.getNombreMines() == minesMax);

    // Test du mode inverse : v�rifie qu'une quantit� suffisante de cases est r�v�l�e
    Grille grilleInverse(10, 10, 10); // 100 cases, 10 mines, donc 90 sans mines
    grilleInverse.genererGrilleInverse();
    int casesRevelees = grilleInverse.getNbCasesRevelee();
    int objectif = static_cast<int>(0.7 * (10 * 10 - 10));
    assert(casesRevelees >= objectif);

    // V�rifie qu'aucune case r�v�l�e ne contient de mine
    for (int y = 0; y < grilleInverse.getHauteur(); ++y)
    {
        for (int x = 0; x < grilleInverse.getLargeur(); ++x)
        {
            if (grilleInverse.estDevoilee(x, y))
            {
                assert(!grilleInverse.contientMine(x, y));
            }
        }
    }

    // Test du d�placement des mines : aucune mine ne doit �tre sur une case d�j� r�v�l�e
    Grille grilleDeplacement(8, 8, 10);
    grilleDeplacement.genererMines(0, 0);
    grilleDeplacement.revelerCase(0, 0); // R�v�ler une case s�re
    grilleDeplacement.deplacerMines();
    for (int y = 0; y < grilleDeplacement.getHauteur(); ++y)
    {
        for (int x = 0; x < grilleDeplacement.getLargeur(); ++x)
        {
            if (grilleDeplacement.estDevoilee(x, y))
            {
                assert(!grilleDeplacement.contientMine(x, y));
            }
        }
    }

    // V�rifie que le nombre total de mines est bien conserv� apr�s d�placement
    int compteurMines = 0;
    for (int y = 0; y < grilleDeplacement.getHauteur(); ++y)
    {
        for (int x = 0; x < grilleDeplacement.getLargeur(); ++x)
        {
            if (grilleDeplacement.contientMine(x, y))
            {
                compteurMines++;
            }
        }
    }
    assert(compteurMines == grilleDeplacement.getNombreMines());

    cout << "Test de regression Grille : OK" << endl;
}