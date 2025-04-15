#define SDL_MAIN_HANDLED
#include "Cellule.h"
#include "Grille.h"
#include "Jeu.h"
#include "JeuConsole.h"
#include "Affichage.h"
#include "Parametres.h"


#include <iostream>
#include <cassert>

using namespace std;

int main(void)
{
    Cellule::testRegression();
   Grille::testRegression();
    JeuConsole::testRegression();
    Parametres::testRegression();
    JeuConsole demineurConsole;
    demineurConsole.lancerJeuConsole();
    return 0;
}
