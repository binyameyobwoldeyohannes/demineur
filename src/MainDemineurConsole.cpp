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
    JeuConsole demineurConsole;
    demineurConsole.lancerJeuConsole();
    return 0;
}
