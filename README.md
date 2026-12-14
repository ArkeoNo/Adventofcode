# Advent of Code 2026

Mes solutions en **C** pour le challenge quotidien [Advent of Code](https://adventofcode.com), édition 2026.

## Organisation du dépôt

Chaque année a sa propre branche :

| Branche | Contenu |
|---------|---------|
| `main`  | Année en cours : **2026** (C) |
| `2025`  | Participation 2025 (Python) |

## Structure du projet

```
.
├── template/    modèle copié pour chaque nouveau jour
├── newDay.sh    crée le dossier d'un nouveau jour à partir de template/
├── day01/       solution du jour 1
│   ├── main.c
│   └── Makefile
└── .gitignore
```

Chaque dossier `dayXX` est indépendant, avec toujours les mêmes noms de fichiers :

- `main.c` : la solution;
- `Makefile` : compile et lance le programme ;
- `input.txt` : mon input personnel (non versionné).

## Utilisation

### Créer un nouveau jour

```sh
chmod +x newDay.sh    # une seule fois
./newDay.sh 2         # crée day02/ à partir de template/
```

### Lancer un jour

```sh
cd day01
# placer l'input du jour dans input.txt
make run
```

`make run` compile `main.c` puis exécute `./main input.txt`. Le chemin du fichier d'entrée est un **argument du programme**, on peut donc aussi tester un autre fichier (par exemple l'exemple de l'énoncé) :

```sh
./main exemple.txt
```

Sans passer par le Makefile :

```sh
gcc -O2 -Wall -o main main.c
./main input.txt
```

Pour supprimer l'exécutable compilé : `make clean`.
## Classement de difficulté

Du plus difficile au plus facile. Le classement se fonde surtout sur la partie 2, qui fait en général la difficulté du jour. Le détail de chaque solution est dans `explications/dayXX.md`.

| Rang | Jour | Titre | Thèmes | Pourquoi |
|---|---|---|---|---|
| 1 | 10 | Icy Expanse | BFS, algorithme hongrois, BFS sur états multiples, A*, codage d'états en bits, hachage | En mode diffusion, 12 robots donnent des centaines de millions d'états. Il faut un codage compact (position dans la zone du robot) puis A* pour passer de 4 min / 15 Go à 0,08 s. |
| 2 | 12 | Unfathomable Workshop | Récursion, fractales, Dijkstra, abstraction hiérarchique | Carte de 6 × 10¹² cases de côté. Il faut voir qu'un bloc de n'importe quel niveau n'a qu'une sortie utile par côté et se résume par une matrice 4 × 4. |
| 3 | 7 | Lava Flows | Dépendances récursives, systèmes linéaires, Gauss-Jordan | La partie 2 devient un système de ~800 équations à ~900 inconnues, avec des inconnues libres à repérer. |
| 4 | 6 | Obscured Airfield | Graphes, BFS, reconstruction géométrique | Retrouver les coordonnées d'une grille à partir de son seul graphe de voisinage. |
| 5 | 9 | Peaceful Parlor | Propagation de contraintes, masques de bits, union-find | Partie 2 : une seule grande boucle. La règle « pas de petite boucle » (union-find) suffit à tout déduire. |
| 6 | 11 | Sprawling Warehouse | Simulation, calcul à rebours, arithmétique d'intervalles | Compter tous les entiers qui donnent 2026 : on remonte le programme sur des unions d'intervalles. |
| 7 | 8 | Word Pass | Suites auto-référentes, calcul à rebours | La chaîne fait plus de 10¹⁴ lettres : on retrouve chaque lettre en remontant de copie en copie jusqu'à la graine. |
| 8 | 3 | Foggy Forest | Géométrie sur grille, vecteurs, force brute | Compter les carrés tournés, décrits par un vecteur, sans doublons. |
| 9 | 5 | Rhythmic Factory | BFS, réduction de l'espace d'états | BFS sur 10 000 états, une fois vu qu'on peut s'y limiter. |
| 10 | 4 | Perilous Pier | Chaînes, plus petite période, jokers | Trouver la plus petite période malgré les `?`, puis le faire plus vite. |
| 11 | 2 | Fulminating Farmland | Arithmétique modulaire, algorithme glouton | Modulo 6, puis un choix glouton. |
| 12 | 1 | Dusty Shed | Comptage, tri | Compter des fréquences et garder les 3 premiers. |
