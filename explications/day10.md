# Jour 10 : Icy Expanse

## Le problème

L'input contient plusieurs **régions** séparées par des lignes vides. Chaque
région est un labyrinthe : `#` pour les cristaux (des murs), `.` pour les
chemins, `@` pour les robots et `S` pour les abris. Il faut amener chaque robot
dans un abri différent, en un minimum d'ordres (haut, bas, gauche, droite).
Deux robots ne peuvent pas occuper la même case.

- **Partie 1** : chaque ordre est envoyé à **un seul** robot.
- **Partie 2** : chaque ordre est envoyé à **tous** les robots de la région
  (mode diffusion). Chacun bouge s'il le peut, sinon il reste sur place. Il
  faut qu'à un moment, tous soient sur un abri en même temps.

La réponse est le produit des minimums de chaque région.

## Partie 1 : distances et affectation

Comme on commande les robots un par un, on peut les déplacer l'un après
l'autre : le coût total est la **somme des distances parcourues**.

1. Un **parcours en largeur** (BFS) depuis chaque robot donne sa distance la
   plus courte à chaque abri.
2. Il reste à choisir **quel robot va dans quel abri** pour que la somme soit
   minimale. C'est le *problème d'affectation*. Avec 12 robots, essayer toutes
   les permutations (12! ≈ 479 millions) serait trop lent.
   L'**algorithme hongrois** le résout en O(n³).

```
           abri A  abri B  abri C
robot 1      8      14      20
robot 2     12       8      16        meilleure affectation :
robot 3     22      18      12        1→A, 2→B, 3→C = 28
```

## Partie 2 : parcours en largeur sur les états

En mode diffusion, les robots ne sont plus indépendants : un même ordre fait
bouger tout le monde. On ne peut donc plus additionner des distances.

On définit un **état** comme la liste des positions de tous les robots. Depuis
un état, les 4 ordres possibles mènent à 4 nouveaux états. Un BFS à partir de
l'état de départ trouve le plus petit nombre d'ordres qui mène à un état où
tous les robots sont sur un abri.

Pour appliquer un ordre, on calcule la case visée par chaque robot. Un robot
reste sur place s'il vise un cristal, si un autre robot vise la même case, ou
s'il vise la case d'un robot qui ne bouge pas.

### Coder un état sur 64 bits

Il faut retenir tous les états déjà vus, et il y en a des centaines de
millions. Chaque état est donc codé dans un **entier de 64 bits**, et ces
entiers sont rangés dans une table de hachage.

Dans la région 2, il y a 12 robots et 204 cases libres. Numéroter une
position parmi les 204 cases demande 8 bits, soit 12 × 8 = 96 bits : ça ne
tient pas. Mais chaque robot est enfermé dans sa propre **zone** (environ 17
cases) et n'en sortira jamais. On numérote donc chaque position **dans sa
zone** : 5 bits par robot, soit 12 × 5 = 60 bits, et ça tient.

Les zones sont les composantes connexes de cases libres, trouvées elles aussi
par un parcours en largeur.

## Accélérer avec A*

Le parcours en largeur explore **tous** les états à distance 1, puis tous
ceux à distance 2, et ainsi de suite, même ceux qui éloignent les robots des
abris. Dans la région 2, cela fait 461 millions d'états, environ 4 minutes et
15 Go de mémoire.

**A*** explore d'abord les états qui *semblent* les plus proches du but. Pour
chaque état, on calcule :

- g : le nombre d'ordres déjà donnés pour l'atteindre ;
- h : une **estimation** du nombre d'ordres restants ;
- f = g + h, et on traite toujours en premier l'état dont f est le plus petit.

Ici, h est la distance du robot le plus éloigné de l'abri le plus proche :

```
h = max sur les robots de (distance du robot à l'abri le plus proche)
```

Les distances aux abris sont calculées une seule fois, par un parcours en
largeur qui part de tous les abris en même temps.

Pourquoi le résultat reste exact : un ordre fait avancer chaque robot d'au plus
une case. Il faut donc au moins h ordres pour que tous les robots arrivent, et
h ne **surestime jamais** le vrai nombre d'ordres restants. Avec une telle
estimation, le premier état final que A* sort de la file est forcément atteint
avec le minimum d'ordres.

La file de priorité est un tableau de « seaux », un par valeur de f, puisque
les coûts sont des entiers. Pour chaque état, la table de hachage retient le
meilleur g trouvé. Une entrée devenue périmée (un meilleur chemin a été trouvé
depuis) est ignorée quand on la sort de la file.

## Vérifications

| Région | Robots | Partie 1 | Partie 2 | États (BFS) | États (A*) |
|---|---|---|---|---|---|
| Exemple 1 | 3 | 28 | 21 | 2 716 | 178 |
| Exemple 2 | 4 | 36 | 16 | 8 943 | 383 |
| Exemple 3 | 3 | 48 | 34 | 25 701 | 3 428 |
| 1 | 4 | 52 | 33 | 456 612 | 17 833 |
| 2 | 12 | 108 | 25 | 461 306 814 | 146 287 |
| 3 | 5 | 84 | 34 | 6 591 911 | 27 869 |
| 4 | 3 | 128 | 72 | 1 162 738 | 63 377 |
| 5 | 2 | 752 | 533 | 992 911 | 145 243 |

Produits : partie 1 **45408190464**, partie 2 **1076446800**. Les deux
méthodes donnent les mêmes résultats.

## Complexité

La partie 1 est instantanée. Pour la partie 2, le parcours en largeur
simple prend environ 4 minutes et 15 Go (il reste disponible avec l'option
`--bfs`). A* prend **0,08 s et 12 Mo** : il visite environ 3 000 fois moins
d'états dans la région 2.
