# Détection de l'OS
OS := $(shell uname -s)

ifeq ($(OS),Windows_NT)
    EXE := .exe
else
    EXE :=
endif

# Cibles principales
all: bin/testRegression$(EXE) bin/mainDemineurConsole$(EXE) bin/testDemineur$(EXE) bin/mainDemineur$(EXE) bin/testMenu$(EXE) bin/testNiveau$(EXE) bin/testPersonalisation$(EXE) bin/testParametres$(EXE) bin/testCompetition$(EXE)

# Cibles binaires
bin/testCompetition$(EXE): obj/TestCompetition.o obj/AffichageCompetition.o obj/Competition.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/testParametres$(EXE): obj/TestParametres.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/testPersonalisation$(EXE): obj/TestPersonalisation.o obj/AffichagePersonalisation.o obj/Personalisation.o obj/Grille.o obj/Parametres.o obj/Cellule.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/testNiveau$(EXE): obj/TestNiveau.o obj/AffichageNiveau.o obj/Niveau.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/testMenu$(EXE): obj/TestMenu.o obj/AffichageMenu.o obj/Menu.o obj/Parametres.o obj/Audio.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/mainDemineur$(EXE): obj/MainDemineur.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/testDemineur$(EXE): obj/TestDemineur.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o $@ $^ -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer



bin/mainDemineurConsole$(EXE): obj/MainDemineurConsole.o obj/Cellule.o obj/Grille.o obj/JeuConsole.o  obj/Parametres.o
	g++ -o $@ $^

bin/testRegression$(EXE): obj/TestRegression.o obj/Cellule.o obj/Grille.o obj/JeuConsole.o  obj/Parametres.o
	g++ -o $@ $^

# Compilation des .cpp
obj/%.o: src/%.cpp
	g++ -g -Wall -c $< -o $@

docu: doc/doxyfile
	doxygen doc/doxyfile


# Cible pour nettoyer
clean:
	rm -rf obj/*.o bin/testRegression$(EXE) bin/mainDemineurConsole bin/testDemineur bin/mainDemineur bin/testMenu bin/testNiveau bin/testPersonalisation bin/testParametres bin/testCompetition bin/*.exe doc/html
