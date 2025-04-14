#include "Jeu.h"
#include "Grille.h"
#include "Affichage.h"
#include "Menu.h"
#include "Niveau.h"
#include "Competition.h"
#include "Personalisation.h"
#include "ParametresMenu.h"
#include "AffichageFin.h"
#include "Parametres.h"
#include "Audio.h"
#include <iomanip>

#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <SDL2/SDL_mixer.h>



#include <iostream>
#include <cassert>  // Pour les assertions


using namespace std;

// Constructeur du Jeu
Jeu::Jeu(SDL_Window* window, SDL_Renderer* renderer)
    : window(window),
      renderer(renderer), // Initialisation des nouveaux param�tres
      grille(9, 9, 10),
      finJeu(false),
      victoire(false),
      quitterApplication(false)
{
    parametres.load();
}

// Destructeur
Jeu::~Jeu()
{
    if (renderer) SDL_DestroyRenderer(renderer);
    if (window) SDL_DestroyWindow(window);

}

// D�marre une nouvelle partie avec un premier clic
void Jeu::demarrerJeu(int x, int y)
{
    finJeu = false;
    victoire = false;
    grille.genererMines(x, y);
    cout << "Jeu demarre. Nouvelle grille generee." << endl;
}

// V�rifie si toutes les cellules non min�es sont r�v�l�es
void Jeu::verifierVictoire()
{
    if (parametres.getModeJeu()==5)
    {
        if (grille.estCompleteInverse())
        {
            victoire = true;
            finJeu = true;
            cout << "Victoire ! Toutes les mines ont ete revelees." << endl;
        }
    }
    else
    {
        if (grille.estComplete())
        {
            victoire = true;
            finJeu = true;
            cout << "Victoire ! Toutes les cellules sans mine ont ete revelees." << endl;
        }
    }

}





void Jeu::lancerJeuAffichage()
{
    Menu menu(window,renderer,parametres);
    menu.choisirMenu();
    parametres.setModeJeu(menu.getChoix());


    if (parametres.getModeJeu() == 1 || parametres.getModeJeu() == 3 || parametres.getModeJeu() == 4 || parametres.getModeJeu() == 5 )
    {
        lancerNiveau();
    }
    else if (parametres.getModeJeu() == 2) lancerPersonalisation();
    else if (parametres.getModeJeu() == 6) lancerParametres();
}

void Jeu::lancerNiveau()
{
    Niveau niveau(window,renderer,parametres);
    niveau.choisirNiveau();
    parametres.setDifficulte(niveau.getChoix());
    if (parametres.getDifficulte()==6) lancerJeuAffichage();
    else
    {
        if (parametres.getModeJeu() == 4) lancerCompetition();
        else if (parametres.getDifficulte()==1) jouerAvecAffichage(9, 9, 10);
        else if (parametres.getDifficulte()==2) jouerAvecAffichage(16, 16, 40);
        else if (parametres.getDifficulte()==3) jouerAvecAffichage(30, 16, 99);
    }


}

void Jeu::lancerCompetition()
{
    Competition competition(window,renderer,parametres);
    competition.choisirTemps();
    parametres.setTempsDifficulte(competition.getChoix());
    if (parametres.getTempsDifficulte()==1 || parametres.getTempsDifficulte()==2 || parametres.getTempsDifficulte()==3)
    {
        if (parametres.getDifficulte()==1) jouerAvecAffichage(9, 9, 10);
        else if (parametres.getDifficulte()==2) jouerAvecAffichage(16, 16, 40);
        else if (parametres.getDifficulte()==3) jouerAvecAffichage(30, 16, 99);
    }

    else if (parametres.getTempsDifficulte()==6) lancerNiveau();
}

void Jeu::lancerPersonalisation()
{
    Personalisation personalisation(window,renderer,parametres);
    personalisation.choisirPersonalisation();
    if (personalisation.getChoixRevenir()) lancerJeuAffichage();
    else if (personalisation.getChoixLargeur()!= -1 && personalisation.getChoixHauteur()!=-1 && personalisation.getChoixMines()!=-1 )
    {
        parametres.setTailleGrille({personalisation.getChoixLargeur(),personalisation.getChoixHauteur()});
        parametres.setNbMines(personalisation.getChoixMines());
        parametres.save();
        jouerAvecAffichage(personalisation.getChoixLargeur(),personalisation.getChoixHauteur(), personalisation.getChoixMines());
    }


}

void Jeu::lancerParametres()
{
    ParametresMenu parametresMenu(window,renderer,parametres);
    parametresMenu.choisirParametres();
    parametres.load();
    if (parametresMenu.getChoixRevenir()) lancerJeuAffichage();

}




void Jeu::jouerAvecAffichage(int largeur, int hauteur, int mines)
{
    finJeu = false;
    victoire = false;
    bool quitter = false;
    bool pleinEcran = false;
    Affichage affichage(renderer);
    grille = Grille(largeur, hauteur, mines);
    int l_taille, h_taille;
    SDL_GetRendererOutputSize(renderer, &l_taille, &h_taille);
    secondeChance=parametres.getSecondeChance();
    if (parametres.getModeJeu()==5)
    {
        grille.genererGrilleInverse();
        affichage.startChrono();
    }

    if (l_taille < 1125 && h_taille < 1005)
    {
        redimensionnerJeu();
    }
    else
    {
        pleinEcran = true;
    }

    bool premierClic = true;
    SDL_Event event;

    while (!finJeu && !quitter && !quitterApplication)
    {
        if (parametres.getModeJeu()==4)
        {
            if (affichage.getElapsedTime()==0) finJeu=true;
        }
        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                quitter = true;
                quitterApplication = true;
                break;
            }
            if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_F11)
                {
                    basculerPleinecran();
                }
            }
            if (event.type == SDL_WINDOWEVENT)
            {
                if (event.window.event == SDL_WINDOWEVENT_RESIZED)
                {
                    if (pleinEcran)
                    {
                        redimensionnerJeu();
                        pleinEcran = false;
                    }
                }
            }

            if (event.type == SDL_MOUSEBUTTONDOWN)
            {
                int x, y;
                int celluleLargeur = affichage.getCelluleLargeur();
                int celluleHauteur = affichage.getCelluleHauteur();
                int marge = affichage.getMarge();

                SDL_GetMouseState(&x, &y);
                SDL_Point clic = {x, y};
                if (parametres.getSon())
                {
                    if (SDL_PointInRect(&clic, &affichage.getDesactiverSon()))
                    {
                        parametres.setSon(false);
                        parametres.save();
                    }
                }
                else
                {
                    if (SDL_PointInRect(&clic, &affichage.getActiverSon()))
                    {
                        audio.jouerSon("clic");
                        parametres.setSon(true);
                        parametres.save();
                    }
                }
                if (SDL_PointInRect(&clic, &affichage.getDest_drapeau()))
                {
                    if (parametres.getSon())
                        audio.jouerSon("clic");
                    grille.EnleverTousDrapeaux();
                }

                if (y >= marge)
                {
                    int largeur_click = x / celluleLargeur;
                    int hauteur_click = (y - marge) / celluleHauteur;

                    if (largeur_click >= 0 && largeur_click < grille.getLargeur() && hauteur_click >= 0 && hauteur_click < grille.getHauteur())
                    {
                        bool etaitDevoilee = grille.estDevoilee(largeur_click, hauteur_click);
                        if (event.button.button == SDL_BUTTON_LEFT)
                        {

                            if (grille.aDrapeau(largeur_click, hauteur_click))
                            {
                                cout << "Vous ne pouvez pas r�v�ler une case avec un drapeau !" << endl;
                            }
                            else
                            {
                                if (parametres.getModeJeu()==5)
                                {
                                    if (grille.estDevoilee(largeur_click,hauteur_click)) continue;

                                    if (grille.revelerCase(largeur_click, hauteur_click) && !grille.aDrapeau(largeur_click, hauteur_click) && !etaitDevoilee)
                                    {
                                        if (parametres.getSon())
                                            audio.jouerSon("mine");
                                        cout<<"Mine! Bravo!"<<endl;

                                    }
                                    else if (!grille.revelerCase(largeur_click, hauteur_click) && !grille.aDrapeau(largeur_click, hauteur_click) && !etaitDevoilee)
                                    {
                                        if (parametres.getSon())
                                            audio.jouerSon("reveler_inverse");
                                        if (secondeChance)
                                        {
                                            secondeChance=false;
                                        }
                                        else
                                        {
                                            finJeu = true;

                                        }
                                    }


                                }
                                else
                                {
                                    if (premierClic)
                                    {
                                        demarrerJeu(largeur_click, hauteur_click);
                                        premierClic = false;
                                        affichage.startChrono();
                                    }
                                    if (parametres.getModeJeu()==3 && grille.estDevoilee(largeur_click,hauteur_click)) continue;
                                    if (grille.revelerCase(largeur_click, hauteur_click) && !grille.aDrapeau(largeur_click, hauteur_click))
                                    {
                                        if (parametres.getSon())
                                            audio.jouerSon("mine");
                                        if (secondeChance)
                                        {
                                            secondeChance=false;
                                        }
                                        else
                                        {
                                            finJeu = true;

                                            grille.revelerMine(largeur_click, hauteur_click);
                                            cout << "BOOM ! Vous avez touch� une mine. Partie termin�e." << endl;
                                        }
                                    }
                                    else
                                    {
                                        if (parametres.getSon())
                                        {
                                            if (!etaitDevoilee) audio.jouerSon("reveler");
                                        }

                                        if (parametres.getModeJeu()==3)
                                            grille.deplacerMines();
                                    }
                                }
                            }
                        }
                        else if (event.button.button == SDL_BUTTON_RIGHT)
                        {
                            if (!grille.estDevoilee(largeur_click,hauteur_click))
                            {
                                grille.basculerDrapeau(largeur_click, hauteur_click);
                                if (grille.aDrapeau(largeur_click, hauteur_click))
                                {
                                    if (parametres.getSon())
                                        audio.jouerSon("mettre_drapeau");
                                }
                                else
                                {
                                    if (parametres.getSon())
                                        audio.jouerSon("enlever_drapeau");
                                }
                            }
                        }
                    }
                }
            }
        }

        verifierVictoire();

        affichage.render(grille,parametres);

    }
    if (finJeu)
    {
        int temps = affichage.getElapsedTime();
        affichage.finChrono();
        finirJeu(victoire, temps);
    }


}



void Jeu::finirJeu(bool gagner, int temps)
{
    AffichageFin affichageFin(renderer);
    bool quitter = false;
    SDL_Event event;
    int choix=0;
    bool pleinEcran = false;
    int windowWidth, windowHeight;
    SDL_GetRendererOutputSize(renderer, &windowWidth, &windowHeight);
    if (windowWidth < 1125 && windowHeight < 1005)
    {
        redimensionnerJeu();
    }
    else
    {
        pleinEcran = true;
    }

    while (!quitter && !quitterApplication)
    {

        while (SDL_PollEvent(&event))
        {
            if (event.type == SDL_QUIT)
            {
                quitter = true;
                quitterApplication = true;
                break;
            }
            else if (event.type == SDL_KEYDOWN)
            {
                if (event.key.keysym.sym == SDLK_F11)
                {
                    basculerPleinecran();
                }
            }
            else if (event.type == SDL_WINDOWEVENT)
            {
                if (event.window.event == SDL_WINDOWEVENT_RESIZED)
                {
                    if (pleinEcran)
                    {
                        redimensionnerJeu();
                        pleinEcran = false;
                    }
                }
            }
            else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
            {
                int x, y;
                SDL_GetMouseState(&x, &y);
                SDL_Point clic = {x, y};

                if (SDL_PointInRect(&clic, &affichageFin.getDest_rejouer()))
                {
                    choix=1;
                    if (parametres.getSon()) audio.jouerSon("clic");
                    quitter = true;
                }
                else if (SDL_PointInRect(&clic, &affichageFin.getDest_menu()))
                {

                    choix=2;
                    if (parametres.getSon()) audio.jouerSon("clic");
                    quitter = true;
                }
            }
        }


        affichageFin.render(grille, gagner, temps,parametres);
    }


    if (choix==1) reJouer();
    if (choix==2) lancerJeuAffichage();
}


void Jeu::reJouer()
{
    if (parametres.getModeJeu()==1 || parametres.getModeJeu()==3 || parametres.getModeJeu()==4 || parametres.getModeJeu()==5)
    {
        if (parametres.getDifficulte()==1)
        {
            jouerAvecAffichage(9,9,10);

        }
        else if (parametres.getDifficulte()==2)
        {
            jouerAvecAffichage(16,16,40);

        }
        else if (parametres.getDifficulte()==3)
        {
            jouerAvecAffichage(30,16,99);

        }

    }
    if (parametres.getModeJeu()==2)
    {
        jouerAvecAffichage(parametres.getTailleGrille().first,parametres.getTailleGrille().second,parametres.getNbMines());

    }
}








void Jeu::basculerPleinecran()
{
    Uint32 flags = SDL_GetWindowFlags(window);
    if (flags & SDL_WINDOW_FULLSCREEN_DESKTOP)
    {
        // Sortir du plein �cran
        SDL_SetWindowFullscreen(window, 0);
        cout << "Passage en mode fen�tr�" << endl;
    }
    else
    {
        // Repasser en plein �cran
        SDL_SetWindowFullscreen(window, SDL_WINDOW_FULLSCREEN_DESKTOP);
        cout << "Passage en plein �cran" << endl;
    }
}

void Jeu::redimensionnerJeu()
{



    int taille_ecran_largeur = grille.getLargeur() * 32;
    int taille_ecran_hauteur = grille.getHauteur() * 40;
    int taille_ecran_largeur_minimale = 224;
    int taille_ecran_hauteur_minimale = 280;
    if (grille.getLargeur() < 7 && grille.getHauteur() < 7)
    {
        SDL_SetWindowSize(window, taille_ecran_largeur_minimale, taille_ecran_hauteur_minimale);
    }
    else if (grille.getLargeur() < 7)
    {
        SDL_SetWindowSize(window, taille_ecran_largeur_minimale, taille_ecran_hauteur);
    }
    else if (grille.getHauteur() < 7)
    {
        SDL_SetWindowSize(window, taille_ecran_largeur, taille_ecran_hauteur_minimale);
    }
    else
    {
        SDL_SetWindowSize(window, taille_ecran_largeur, taille_ecran_hauteur);
    }
}





