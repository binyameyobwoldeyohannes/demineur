# Détection de l'OS
OS := $(shell uname -s)

ifeq ($(OS),Windows_NT)
    EXE := .exe
else
    EXE :=
endif

# Cibles principales
all: bin/test$(EXE) bin/test2$(EXE) bin/test3$(EXE) bin/test4$(EXE) bin/test5$(EXE) bin/test6$(EXE) bin/test7$(EXE) bin/test8$(EXE) bin/test9$(EXE)

# Cibles binaires
bin/test9$(EXE): obj/Test9.o obj/AffichageCompetition.o obj/Competition.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test8$(EXE): obj/Test8.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test7$(EXE): obj/Test7.o obj/AffichagePersonalisation.o obj/Personalisation.o obj/Grille.o obj/Parametres.o obj/Cellule.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test6$(EXE): obj/Test6.o obj/AffichageNiveau.o obj/Niveau.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test5$(EXE): obj/Test5.o obj/AffichageMenu.o obj/Menu.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test4$(EXE): obj/Test4.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test3$(EXE): obj/Test3.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test2$(EXE): obj/Test2.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test$(EXE): obj/Test.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/JeuConsole.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

# Compilation des .cpp
obj/%.o: src/%.cpp
	g++ -g -Wall -c $< -o $@

docu: doc/doxyfile
	doxygen doc/doxyfile


# Cible pour nettoyer
clean:
	rm -rf obj/*.o bin/test bin/test2 bin/test3 bin/test4 bin/test5 bin/test6 bin/test7 bin/test8 bin/test9 bin/*.exe doc/html
