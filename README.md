#### Démineur

Auteurs :
[Sufaj Blendi]
Numéro étudiant : 12207975

[Woldeyohannes Binyam Eyob]
Numéro étudiant : 12306986

identifiant du projet sur la forge : 38480


#### Prérequis

- Sur Windows, il sera nécessaire d'Installer make avec MSYS2:


    - Télécharge MSYS2 ici : https://www.msys2.org/

    - Installe-le, puis ouvre "MSYS2 MinGW 64-bit" (pas la version classique MSYS).

    - Mets à jour les paquets :

        $> pacman -Syu

    - Installe les outils nécessaires :

        $> pacman -S make mingw-w64-x86_64-gcc mingw-w64-x86_64-SDL2 mingw-w64-x86_64-SDL2_image mingw-w64-x86_64-SDL2_ttf mingw-w64-x86_64-SDL2_mixer


- Sur Linux , il sera nécessaire d'installer le compilateur gcc et d'installer la librairie SDL:

    - installer le compilateur gcc:
 	    - taper dans le terminal la commande suivante: $> sudo apt install gcc

 	
    - installer la librairie SDL:
	    - taper dans le terminal la commande suivante: $> sudo apt-get install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev

	
- installer doxygen (pour la documentation):
	- sur Linux : $> sudo apt install doxygen
    - sur Windows : $> pacman -S doxygen


#### Compilation

Pour compiler sur Linux :
1. Décompressez l'archive téléchargée sur la plateforme avec : `$> tar -xvf archive_name.tgz` ou 
    avec clic droit sur le fichier, puis en sélectionnant "Extraire tout" sur Windows.
2. Accédez au répertoire de l'archive décompressée.
3. Lancez la compilation avec : `$> make`, qui compile les fichiers nécessaires.
4. Pour nettoyer le répertoire des fichiers non nécessaires, tapez : `$> make clean`


#### Lancement

Pour exécuter le programme, utilisez la commande suivante dans le répertoire de l'archive : 
`$> bin/nom_du_programme`, où `nom_du_programme` est le nom de l'exécutable que vous souhaitez lancer :
ici :
Pour exécuter le jeu en mode graphique :
`$> ./bin/mainDemineur` (Linux) ou `$> ./bin/mainDemineur.exe` (Windows)

Pour exécuter le jeu en mode texte :
`$> ./bin/mainDemineurConsole` (Linux) ou `$> ./bin/mainDemineurConsole.exe` (Windows)


#### Documentation du Module

La documentation Doxygen se génère en se placant à la racine du projet, avec : 
`$> make docu`. Cela crée un dossier `html` dans le repertoire **doc/** contenant la documentation complète du module.


#### Structure de l'Archive

Contenu de l'archive :
- **bin/** : Répertoire des exécutables du module.
- **data/** : Contient les images et les fichiers audio utilisés dans le projet.
- **doc/** :  Inclut la présentation orale, les diagramme des classes UML à jour (simplifiée et détaillée), le diagramme de Gantt 
à jour, la documentation du code. Le diagramme des classes détaillée est en format .svg, donc il est possible de zoomer pour visualiser tous les classes ainsi qu'un diagramme des classes "simplifiée".
- **obj/** : Contient les fichiers objets `.o` issus de la compilation.
- **src/** : Répertoire des fichiers source `.h` et `.cpp`.
- **Makefile** : Facilite la compilation du projet, nettoie les fichiers et génère la documentation.


#### Fonctionnalités et manuel des règles des modes de jeu

- Mode Classique:

    Le joueur doit découvrir une grille de cases sans cliquer sur une mine. Chaque case non minée
    dévoile un chiffre indiquant le nombre de mines présentes dans les cases adjacentes (8 cases si
    ils ne sont pas au bord, inclut les diagonales).
        • Déroulement d'une partie :
            o Début : Le joueur choisit un niveau de difficulté avant de
            démarrer.
            o Clic gauche : Révèle une case.
            o Clic droit : Permet de poser ou retirer un drapeau pour marquer une case suspectée de
            contenir une mine.
            o Cascade : Si une case non minée, sans mine adjacente (tous les voisins de la case cliquée
            ne contiennent pas une mine), est découverte, toutes ses cases adjacentes sont
            automatiquement révélées.
            o Victoire : Lorsque toutes les cases non minées ont été dévoilées.
            o Défaite : Si le joueur clique sur une mine.

- Mode Personnalisation: Donne la possibilité pour le joueur de définir la taille de la grille et le nombre de mines avec 
    les même règles du jeu de mode classique.

- Mode intelligent: Même règles du jeu de mode classique avec l'addition des mines qui vont se déplacer dans les cases qui ne sont
    pas encore révélé, ainsi les indices (le nombre de mines voisins indiqué à chaque case révélée en tant que numéro sur la case) 
    qui vont s’afficher vont également évoluer.

- Mode Compétition : Contre-la-montre où le but est de découvrir le maximum de cases en un temps limité.
    o Victoire : Lorsque toutes les cases non minées ont été dévoilées avant le temps limite.
    o Défaite : Si le joueur clique sur une mine ou si toutes les cases non minées ne sont pas dévoilées avant le temps limite.

- Mode Inversé : 

    Le jeu de mode classique est inversée. Le joueur doit placer les mines correctement en se basant sur des
    indices, plutôt que de les découvrir. 

    • Déroulement d'une partie :
            o Début : Le joueur choisit un niveau de difficulté avant de
            démarrer. Le jeu révèle automatiquement au moins 70 % des cases non minées. En se basant sur les indices de ces cases, 
            le joueur doit identifier et révéler toutes les mines présentes sur la grille. Attention : toutes les mines dans ce jeu 
            sont adjacentes aux cases révélées automatiquement.
            o Clic gauche : Révèle une case.
            o Clic droit : Permet de poser ou retirer un drapeau pour marquer une case suspectée d'être une case non minée.
            o Victoire : lorsque toutes les mines ont été trouvées et révélées.
            o Défaite : Si le joueur clique sur une case non minée.


#### Paramètres

Le jeu propose plusieurs paramètres que l'utilisateur peut configurer pour personnaliser son expérience.
Pour y accéder, il suffit de cliquer sur l’icône Paramètres située dans le menu principal.

Paramètres disponibles :
    - Thèmes graphiques : permet de choisir entre plusieurs styles visuels (classique, mode nuit).

    - Seconde chance : offre au joueur la possibilité de survivre à un premier clic sur une mine 
        (ou à un premier clic sur une case non minée dans le mode inversé), en lui donnant une seconde opportunité.

    - Son : permet d’activer ou de désactiver les effets sonores du jeu.

