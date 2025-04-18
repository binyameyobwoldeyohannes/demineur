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
    parametres.load(); // Charge les paramètres (son, thème, etc.)
}

// Destructeur
Jeu::~Jeu()
{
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

// Lance la boucle principale du jeu : menu, sélection de mode et redirection
void Jeu::lancerJeuAffichage()
{
    Menu menu(window,renderer,parametres);
    menu.choisirMenu(); // Affiche le menu principal
    parametres.setModeJeu(menu.getChoix());


    if (parametres.getModeJeu() == 1 || parametres.getModeJeu() == 3 || parametres.getModeJeu() == 4 || parametres.getModeJeu() == 5 )
    {
        lancerNiveau(); // Mode basé sur niveaux prédéfinis
    }
    else if (parametres.getModeJeu() == 2) lancerPersonalisation();
    else if (parametres.getModeJeu() == 6) lancerParametres();
}

// Sélection du niveau de difficulté dans les modes paramétrés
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

// Sélection du temps pour le mode compétition, puis lancement du jeu
void Jeu::lancerCompetition()
{
    Competition competition(window,renderer,parametres);
    competition.choisirTemps(); // Affiche choix 1, 3 ou 5 minutes
    parametres.setTempsDifficulte(competition.getChoix());
    if (parametres.getTempsDifficulte()==1 || parametres.getTempsDifficulte()==2 || parametres.getTempsDifficulte()==3)
    {
        if (parametres.getDifficulte()==1) jouerAvecAffichage(9, 9, 10);
        else if (parametres.getDifficulte()==2) jouerAvecAffichage(16, 16, 40);
        else if (parametres.getDifficulte()==3) jouerAvecAffichage(30, 16, 99);
    }

    else if (parametres.getTempsDifficulte()==6) lancerNiveau();
}

// Mode de personnalisation manuel des dimensions et nombre de mines
void Jeu::lancerPersonalisation()
{
    Personalisation personalisation(window,renderer,parametres);
    personalisation.choisirPersonalisation();
    if (personalisation.getChoixRevenir()) lancerJeuAffichage();
    else if (personalisation.getChoixLargeur()!= -1 && personalisation.getChoixHauteur()!=-1 && personalisation.getChoixMines()!=-1 )
    {
        // Applique les choix et sauvegarde
        parametres.setTailleGrille({personalisation.getChoixLargeur(),personalisation.getChoixHauteur()});
        parametres.setNbMines(personalisation.getChoixMines());
        parametres.save();
        jouerAvecAffichage(personalisation.getChoixLargeur(),personalisation.getChoixHauteur(), personalisation.getChoixMines());
    }


}

// Écran des paramètres (son, thème), puis retour selon choix utilisateur
void Jeu::lancerParametres()
{
    ParametresMenu parametresMenu(window,renderer,parametres);
    parametresMenu.choisirParametres();
    parametres.load(); // Recharge les paramètres en cas de modification
    if (parametresMenu.getChoixRevenir()) lancerJeuAffichage();

}

// Boucle de jeu principale avec rendu, gestion des clics et chrono
void Jeu::jouerAvecAffichage(int largeur, int hauteur, int mines)
{
    finJeu = false;
    victoire = false;
    bool quitter = false;
    bool pleinEcran = false;
    Affichage affichage(renderer);
    grille = Grille(largeur, hauteur, mines); // Initialise nouvelle grille
    int l_taille, h_taille;
    SDL_GetRendererOutputSize(renderer, &l_taille, &h_taille);
    secondeChance=parametres.getSecondeChance(); // Option seconde chance
    if (parametres.getModeJeu()==5)
    {
        grille.genererGrilleInverse(); // Mode inverse : révéler les mines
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

    bool premierClic = true; // Garde le chrono en attente jusqu'au premier clic
    SDL_Event event;

    while (!finJeu && !quitter && !quitterApplication)
    {
        if (parametres.getModeJeu()==4)
        {
            // Mode compétition : fin si chrono atteint 0
            if (affichage.getElapsedTime()==0) finJeu=true;
        }
        while (SDL_PollEvent(&event))
        {
            // Gestion des événements : quitter, plein écran, redimensionnement...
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
            
            // Gestion des clics souris pour révéler ou poser/enlever drapeau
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

// Affiche l'écran de fin de partie et permet au joueur de choisir entre rejouer ou retourner au menu.
void Jeu::finirJeu(bool gagner, int temps)
{
    AffichageFin affichageFin(renderer);
    bool quitter = false;             // Indique si on doit quitter la boucle d'affichage
    SDL_Event event;                  // Événement SDL pour capter les interactions utilisateur
    int choix = 0;                    // Choix final de l'utilisateur : 1 = rejouer, 2 = menu
    bool pleinEcran = false;          // Statut du plein écran
    int windowWidth, windowHeight;    // Dimensions actuelles de la fenêtre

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
                // Basculer plein écran si F11 est pressée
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
            // Gestion des clics souris
            else if (event.type == SDL_MOUSEBUTTONDOWN && event.button.button == SDL_BUTTON_LEFT)
            {
                int x, y;
                SDL_GetMouseState(&x, &y);  // Récupère la position du clic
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

    if (choix==1) reJouer();    // Si l'utilisateur a choisi de rejouer, relancer une partie
    if (choix==2) lancerJeuAffichage();     // Si l'utilisateur a choisi de revenir au menu principal
}

// Relance une nouvelle partie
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

// Ajuster la taille de la fenêtre en fonction de la taille de la grille de jeu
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

// Redimensionne dynamiquement la fenêtre du jeu en fonction de la taille de la grille
void Jeu::redimensionnerJeu()
{
    int taille_ecran_largeur = grille.getLargeur() * 32;
    int taille_ecran_hauteur = grille.getHauteur() * 40;
    int taille_ecran_largeur_minimale = 224; // Définition de la largeur minimale de la fenêtre
    int taille_ecran_hauteur_minimale = 280; // Définition de la hauteur minimale de la fenêtre
    // Cas où la grille est plus petite que 7x7 : on fixe la taille minimale pour ne pas avoir une fenêtre trop petite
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