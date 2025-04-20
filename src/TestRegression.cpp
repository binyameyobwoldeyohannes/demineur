#define SDL_MAIN_HANDLED
#include "Cellule.h"
#include "Grille.h"
#include "JeuConsole.h"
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
    return 0;
}
