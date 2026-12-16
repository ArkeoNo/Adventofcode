# Jour 3 : Foggy Forest

## Le problème

L'input est une grille de 141 × 141 cases : `#` pour un arbre, `.` pour du sol.
On compte les **carrés** dont les **4 coins** sont des arbres.

- **Partie 1** : seulement les carrés alignés sur la grille (côtés horizontaux
  et verticaux).
- **Partie 2** : les carrés **à n'importe quelle rotation**.

## Partie 1 : force brute

Un carré aligné est entièrement décrit par son coin en haut à gauche `(i, j)`
et la longueur de son côté `k`. Ses 4 coins sont :

```
(i, j)       (i, j+k)
(i+k, j)     (i+k, j+k)
```

On essaie toutes les possibilités :

```
pour chaque arbre (i, j) :
    pour chaque taille k ≥ 1 qui reste dans la grille :
        si les 3 autres coins sont des arbres : compter un carré
```

En prenant toujours le coin **en haut à gauche** comme point de départ, chaque
carré est compté **une seule fois**.

C'est environ 141 × 141 × 141 ≈ 3 millions de tests : instantané.

## Partie 2 : décrire un carré tourné par un vecteur

Un carré tourné n'a plus de « coin en haut à gauche » évident. On le décrit
autrement : par un coin `p` et le vecteur `v = (a, b)` d'un de ses côtés.

Pour fermer le carré, il faut le côté perpendiculaire. Tourner `v` de 90° donne
`w = (−b, a)` : on échange les deux composantes et on change un signe. Les
4 coins sont alors :

```
p,   p + v,   p + v + w,   p + w
```

Exemple avec `p = (1, 0)` et `v = (2, 1)`, donc `w = (−1, 2)`. Les
coordonnées sont `(colonne, ligne)` :

```
. # . . .        p       = (1, 0)
. . . # .        p + v   = (3, 1)
# . . . .        p + w   = (0, 2)
. . # . .        p + v+w = (2, 3)
```

### Ne compter chaque carré qu'une fois

Chaque carré peut être décrit de **8 façons** : 4 coins de départ, et pour
chacun 2 sens de parcours. Il faut n'en garder qu'une.

L'astuce : les 4 côtés d'un carré, parcourus dans le même sens de rotation,
sont le même vecteur tourné de 0°, 90°, 180° et 270°. Parmi ces 4 vecteurs,
**exactement un** a `a > 0` et `b ≥ 0` (il pointe « vers la droite, et pas
vers le haut »). On ne teste donc que ces vecteurs-là :

```
pour chaque arbre p :
    pour a de 1 à la largeur, pour b de 0 à la hauteur :
        si p+v, p+v+w et p+w sont des arbres : compter un carré
```

Les carrés alignés de la partie 1 sont simplement le cas `b = 0`.

### Un piège

Avec un carré tourné, `p + w` peut se trouver **à gauche** de `p` (la
coordonnée devient négative). La fonction qui teste si une case est un arbre
doit donc aussi rejeter les indices négatifs, et pas seulement ceux qui
dépassent la grille.

## Vérifications

Tous les exemples de l'énoncé sont testés. Le plus parlant est la grille pleine
de 7 × 7 : elle doit donner 196 carrés. Ça correspond à la formule connue du
nombre de carrés dans une grille de n × n points, n²(n² − 1) / 12, qui donne
bien 196 pour n = 7.

## Complexité

Partie 2 : environ (nombre d'arbres) × 141 × 141 tests, soit quelques dizaines
de millions. Moins d'une seconde en C.
