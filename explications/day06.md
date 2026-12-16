# Jour 6 : Obscured Airfield

## Le problème

Des lumières forment une **grille carrée**. Chaque lumière est reliée par un fil
à ses voisines du haut, du bas, de gauche et de droite. L'input donne
seulement la liste des fils, en vrac, sous la forme `5-7,6,2` : la lumière 5
est reliée à 7, 6 et 2.

On ne connaît donc **pas les positions** : seulement qui est relié à qui.

- **Partie 1** : quel est l'identifiant de la lumière **au centre** de la
  grille ?
- **Partie 2** : on place les lumières 1, 2 et 3 à des coordonnées imposées.
  Où se trouve alors la lumière 2026 ?

## Lire l'input comme un graphe

Chaque lumière est un **nœud**, chaque fil une **arête**. Les fils ne sont pas
orientés : si l'input dit `1-2`, on ajoute 2 dans les voisins de 1 **et** 1
dans les voisins de 2. Le même fil peut apparaître deux fois dans l'input :
on évite de l'ajouter en double.

Dans une grille, chaque lumière a au plus 4 voisins. Le nombre de voisins
s'appelle le **degré** :

| Position | Degré |
|---|---|
| coin | 2 |
| bord | 3 |
| intérieur | 4 |

## Outil de base : la distance dans le graphe

Un **parcours en largeur** (BFS) depuis une lumière donne sa distance, en nombre
de fils, à toutes les autres. Dans une grille, cette distance vaut exactement
la **distance de Manhattan** : |Δligne| + |Δcolonne|.

## Partie 1 : le centre est à égale distance des 4 coins

Les **coins** se reconnaissent facilement : ce sont les seules lumières de
degré 2.

Dans une grille de n × n avec n impair, le centre est à la même distance des
4 coins (n − 1 chacun). Aucune autre lumière n'a cette propriété. On fait donc :

1. trouver les 4 lumières de degré 2 ;
2. lancer un BFS depuis chacune ;
3. chercher la lumière dont les 4 distances sont égales.

L'input contient 1681 lumières, soit une grille de 41 × 41. 41 est impair :
il y a bien un centre unique.

## Partie 2 : reconstruire les coordonnées

### Étape 1 : des coordonnées « locales »

On choisit un coin `c0` comme origine, et un coin **voisin** `c1`, situé sur le
même côté de la grille. On le reconnaît parce qu'il est à distance n − 1 de
`c0`. Le coin opposé, lui, serait à 2(n − 1).

Si une lumière est en `(x, y)`, avec `c0` en `(0, 0)` et `c1` en `(n−1, 0)`,
alors :

```
d0 = distance à c0 = x + y
d1 = distance à c1 = (n − 1 − x) + y
```

Deux équations, deux inconnues :

```
x = (d0 − d1 + n − 1) / 2
y = (d0 + d1 − (n − 1)) / 2
```

Deux BFS suffisent donc à placer **toutes** les lumières.

### Étape 2 : trouver la bonne orientation

Ces coordonnées locales sont justes **à une rotation ou un retournement près**.
On ne sait pas quel coin est « vraiment » en haut à gauche. Un carré a
**8 orientations** possibles : 4 rotations, chacune avec ou sans miroir.

Chaque orientation s'écrit `(x, y) → (±x, ±y)` ou `(±y, ±x)`. On ajoute ensuite
une translation pour placer le tout au bon endroit. Pour chacune des
8 orientations :

1. on calcule la translation qui envoie la lumière 1 à sa position imposée ;
2. on vérifie que les lumières 2 et 3 tombent alors aussi à leur place.

Une seule orientation convient. On l'applique à la lumière 2026.

Trois points sont nécessaires : un seul fixe la translation, un deuxième ne
distingue pas toujours une rotation d'un miroir, et le troisième lève toute
ambiguïté.

## Vérifications

- Exemple de l'énoncé, partie 1 : centre 6.
- Exemple de l'énoncé, partie 2 : la lumière 7 en `12,22`.

## Complexité

Quelques BFS sur 1681 nœuds, puis 8 orientations testées : instantané.
