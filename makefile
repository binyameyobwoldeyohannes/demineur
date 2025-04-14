
all: bin/test bin/test2 bin/test3 bin/test4 bin/test5 bin/test6 bin/test7 bin/test8 bin/test9

bin/test9: obj/Test9.o obj/AffichageCompetition.o obj/Competition.o obj/Parametres.o obj/Audio.o
	g++ -o bin/test9 obj/Test9.o obj/AffichageCompetition.o obj/Competition.o obj/Parametres.o obj/Audio.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test8: obj/Test8.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Parametres.o
	g++ -o bin/test8 obj/Test8.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Parametres.o obj/Audio.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test7: obj/Test7.o obj/AffichagePersonalisation.o obj/Personalisation.o obj/Grille.o obj/Parametres.o obj/Cellule.o
	g++ -o bin/test7 obj/Test7.o obj/AffichagePersonalisation.o obj/Personalisation.o obj/Grille.o obj/Parametres.o obj/Cellule.o obj/Audio.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test6: obj/Test6.o obj/AffichageNiveau.o obj/Niveau.o obj/Parametres.o obj/Audio.o
	g++ -o bin/test6 obj/Test6.o obj/AffichageNiveau.o obj/Niveau.o obj/Parametres.o obj/Audio.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test5: obj/Test5.o obj/AffichageMenu.o obj/Menu.o obj/Parametres.o obj/Audio.o
	g++ -o bin/test5 obj/Test5.o obj/AffichageMenu.o obj/Menu.o obj/Parametres.o obj/Audio.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test4: obj/Test4.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o bin/test4 obj/Test4.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test3: obj/Test3.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o bin/test3 obj/Test3.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Niveau.o obj/Menu.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test2: obj/Test2.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o bin/test2 obj/Test2.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

bin/test: obj/Test.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/JeuConsole.o obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Audio.o obj/Menu.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o
	g++ -o bin/test obj/Test.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/JeuConsole.o  obj/Affichage.o obj/Parametres.o obj/AffichageMenu.o obj/AffichageNiveau.o obj/AffichagePersonalisation.o obj/AffichageFin.o obj/Menu.o obj/Audio.o obj/Niveau.o obj/Personalisation.o obj/AffichageParametresMenu.o obj/ParametresMenu.o obj/Competition.o obj/AffichageCompetition.o -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer


obj/Test2.o: src/Test2.cpp src/Cellule.h src/Grille.h src/Jeu.h src/Affichage.h src/AffichageMenu.h src/AffichageNiveau.h src/AffichagePersonalisation.h src/AffichageFin.h src/Audio.h src/Menu.h src/Niveau.h src/Personalisation.h src/AffichageParametresMenu.h src/Competition.h
	g++ -g -Wall -c src/Test2.cpp -o obj/Test2.o

obj/Test3.o: src/Test3.cpp src/Cellule.h src/Grille.h src/Jeu.h src/Affichage.h src/AffichageMenu.h src/AffichageNiveau.h src/AffichagePersonalisation.h src/AffichageFin.h src/Audio.h src/Menu.h src/Niveau.h src/Personalisation.h src/ParametresMenu.h src/Competition.h
	g++ -g -Wall -c src/Test3.cpp -o obj/Test3.o

obj/Test4.o: src/Test4.cpp src/Cellule.h src/Grille.h src/Jeu.h src/Affichage.h src/AffichageMenu.h src/AffichageNiveau.h src/AffichagePersonalisation.h src/AffichageFin.h src/Audio.h src/Menu.h src/Niveau.h src/Personalisation.h src/ParametresMenu.h src/Competition.h
	g++ -g -Wall -c src/Test4.cpp -o obj/Test4.o

obj/Test5.o: src/Test5.cpp   src/AffichageMenu.h  src/Menu.h src/Parametres.h src/Audio.h
	g++ -g -Wall -c src/Test5.cpp -o obj/Test5.o

obj/Test6.o: src/Test6.cpp   src/AffichageNiveau.h  src/Niveau.h 
	g++ -g -Wall -c src/Test6.cpp -o obj/Test6.o

obj/Test7.o: src/Test7.cpp   src/AffichagePersonalisation.h  src/Personalisation.h src/Grille.h src/Cellule.h src/Parametres.h
	g++ -g -Wall -c src/Test7.cpp -o obj/Test7.o

obj/Test8.o: src/Test8.cpp   src/AffichageParametresMenu.h  src/ParametresMenu.h src/Parametres.h
	g++ -g -Wall -c src/Test8.cpp -o obj/Test8.o

obj/Test9.o: src/Test9.cpp   src/AffichageCompetition.h  src/Competition.h 
	g++ -g -Wall -c src/Test9.cpp -o obj/Test9.o

obj/Test.o: src/Test.cpp src/Cellule.h src/Grille.h src/Jeu.h src/Affichage.h src/AffichageMenu.h src/AffichageNiveau.h src/AffichagePersonalisation.h src/AffichageFin.h src/Audio.h src/JeuConsole.h src/Menu.h src/Niveau.h src/Personalisation.h src/ParametresMenu.h src/Competition.h
	g++ -g -Wall -c src/Test.cpp -o obj/Test.o

obj/Affichage.o: src/Affichage.cpp src/Affichage.h src/Grille.h src/Cellule.h src/Parametres.h
	g++ -g -Wall -c src/Affichage.cpp -o obj/Affichage.o

obj/Jeu.o: src/Jeu.cpp src/Jeu.h src/Grille.h src/Affichage.h src/Parametres.h src/Niveau.h src/Personalisation.h src/AffichageFin.h src/Menu.h src/ParametresMenu.h src/Competition.h
	g++ -g -Wall -c src/Jeu.cpp -o obj/Jeu.o
	
obj/JeuConsole.o: src/JeuConsole.cpp src/JeuConsole.h src/Grille.h
	g++ -g -Wall -c src/JeuConsole.cpp -o obj/JeuConsole.o

obj/Grille.o: src/Grille.cpp src/Grille.h src/Cellule.h
	g++ -g -Wall -c src/Grille.cpp -o obj/Grille.o

obj/Cellule.o: src/Cellule.cpp src/Cellule.h
	g++ -g -Wall -c src/Cellule.cpp -o obj/Cellule.o

obj/Parametres.o: src/Parametres.cpp src/Parametres.h
	g++ -g -Wall -c src/Parametres.cpp -o obj/Parametres.o

obj/AffichageMenu.o: src/AffichageMenu.cpp src/AffichageMenu.h src/Parametres.h
	g++ -g -Wall -c src/AffichageMenu.cpp -o obj/AffichageMenu.o
obj/Menu.o: src/Menu.cpp src/Menu.h src/AffichageMenu.h src/Parametres.h src/Audio.h
	g++ -g -Wall -c src/Menu.cpp -o obj/Menu.o

obj/AffichageNiveau.o: src/AffichageNiveau.cpp src/AffichageNiveau.h src/Parametres.h
	g++ -g -Wall -c src/AffichageNiveau.cpp -o obj/AffichageNiveau.o

obj/Niveau.o: src/Niveau.cpp src/Niveau.h src/AffichageNiveau.h src/Parametres.h src/Audio.h
	g++ -g -Wall -c src/Niveau.cpp -o obj/Niveau.o

obj/AffichagePersonalisation.o: src/AffichagePersonalisation.cpp src/AffichagePersonalisation.h src/Grille.h src/Cellule.h src/Parametres.h
	g++ -g -Wall -c src/AffichagePersonalisation.cpp -o obj/AffichagePersonalisation.o

obj/Personalisation.o: src/Personalisation.cpp src/AffichagePersonalisation.h src/Grille.h src/Personalisation.h src/Parametres.h src/Cellule.h src/Audio.h
	g++ -g -Wall -c src/Personalisation.cpp -o obj/Personalisation.o

obj/AffichageFin.o: src/AffichageFin.cpp src/AffichageFin.h src/Grille.h src/Cellule.h src/Parametres.h
	g++ -g -Wall -c src/AffichageFin.cpp -o obj/AffichageFin.o

obj/AffichageParametresMenu.o: src/AffichageParametresMenu.cpp src/AffichageParametresMenu.h src/Parametres.h
	g++ -g -Wall -c src/AffichageParametresMenu.cpp -o obj/AffichageParametresMenu.o

obj/ParametresMenu.o: src/ParametresMenu.cpp src/AffichageParametresMenu.h src/ParametresMenu.h src/Parametres.h src/Audio.h
	g++ -g -Wall -c src/ParametresMenu.cpp -o obj/ParametresMenu.o

obj/AffichageCompetition.o: src/AffichageCompetition.cpp src/AffichageCompetition.h src/Parametres.h
	g++ -g -Wall -c src/AffichageCompetition.cpp -o obj/AffichageCompetition.o

obj/Competition.o: src/Competition.cpp src/Competition.h src/AffichageCompetition.h src/Parametres.h src/Audio.h
	g++ -g -Wall -c src/Competition.cpp -o obj/Competition.o

obj/Audio.o: src/Audio.cpp src/Audio.h
	g++ -g -Wall -c src/Audio.cpp -o obj/Audio.o
clean:
	rm -rf obj/*.o bin/test bin/test2 bin/test3 bin/test4 bin/test5 bin/test6 bin/test7 bin/test8 bin/test9
