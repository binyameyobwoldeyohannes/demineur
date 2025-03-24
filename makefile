
all: bin/test bin/test2 bin/test3


bin/test3: obj/Test3.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o 
	g++ -o bin/test3 obj/Test3.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o -lSDL2 -lSDL2_image -lSDL2_ttf

bin/test2: obj/Test2.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o 
	g++ -o bin/test2 obj/Test2.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o -lSDL2 -lSDL2_image -lSDL2_ttf

bin/test: obj/Test.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o
	g++ -o bin/test obj/Test.o obj/Cellule.o obj/Grille.o obj/Jeu.o obj/Affichage.o -lSDL2 -lSDL2_image -lSDL2_ttf

obj/Test2.o: src/Test2.cpp src/Cellule.h src/Grille.h src/Jeu.h src/Affichage.h
	g++ -g -Wall -c src/Test2.cpp -o obj/Test2.o

obj/Test3.o: src/Test3.cpp src/Cellule.h src/Grille.h src/Jeu.h src/Affichage.h
	g++ -g -Wall -c src/Test3.cpp -o obj/Test3.o

obj/Test.o: src/Test.cpp src/Cellule.h src/Grille.h src/Jeu.h src/Affichage.h
	g++ -g -Wall -c src/Test.cpp -o obj/Test.o

obj/Affichage.o: src/Affichage.cpp src/Affichage.h src/Grille.h src/Cellule.h
	g++ -g -Wall -c src/Affichage.cpp -o obj/Affichage.o

obj/Jeu.o: src/Jeu.cpp src/Jeu.h src/Grille.h src/Affichage.h
	g++ -g -Wall -c src/Jeu.cpp -o obj/Jeu.o

obj/Grille.o: src/Grille.cpp src/Grille.h src/Cellule.h
	g++ -g -Wall -c src/Grille.cpp -o obj/Grille.o

obj/Cellule.o: src/Cellule.cpp src/Cellule.h
	g++ -g -Wall -c src/Cellule.cpp -o obj/Cellule.o
clean:
	rm -rf obj/*.o bin/test bin/test2 bin/test3
