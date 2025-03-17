#include "Cellule.h"
#include "Grille.h"
#include "Jeu.h"
#include <iostream>
#include <cassert>

using namespace std;

int main (void)
{
    Cellule::testRegression();
    Grille::testRegression();
    Jeu::testRegression();
    Jeu demineurConsole;
    demineurConsole.jouerEnConsole();
    return 0;
}
