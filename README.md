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