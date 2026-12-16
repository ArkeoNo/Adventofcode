# Jour 7 : Lava Flows

Comment retrouver un point caché à partir d'une liste d'indices, et pourquoi
il faut, pour la partie 2, **résoudre un système d'équations**. Aucune
connaissance préalable n'est nécessaire : tout est expliqué sur des exemples.

---

## Le problème

L'input est une liste d'instructions qui décrivent des lieux sur une carte
(des points `x,y`). Il y en a trois sortes :

| Instruction | Signification |
|---|---|
| `A is at 10606,13707` | A est à cette position, connue directement |
| `B is +17,-161 from A` | B est à A, décalé de +17 en x et −161 en y |
| `D is between E and B` | D est exactement au milieu de E et de B |

Les instructions sont dans le désordre. Beaucoup sont inutiles, et certains
lieux sont **définis plusieurs fois**.

- **Partie 1** : trouver la position de `SHOVEL`.
- **Partie 2** : trouver la position de `X`. Ce lieu n'est **jamais défini** :
  il n'apparaît qu'une seule fois, comme point de départ d'une autre
  instruction.

---

## Partie 1 : remonter les dépendances

Pour connaître `SHOVEL`, il faut connaître les lieux dont il dépend, puis les
lieux dont ceux-ci dépendent, et ainsi de suite, jusqu'à tomber sur des
`is at`, qui sont connus directement.

```
SHOVEL is between F and C   →  il faut F et C
  F is at 9960,13817        →  connu
  C is -91,+60 from D       →  il faut D
    D is between E and B    →  il faut E et B
      E is at ...           →  connu
      B is +17,-161 from A  →  il faut A
        A is at ...         →  connu
```

C'est une fonction **récursive** : `pos(nom)` appelle `pos` sur les lieux dont
`nom` dépend. Elle est **mémoïsée** : chaque position calculée est gardée, pour
ne jamais la recalculer si un autre lieu en a aussi besoin.

Cette méthode a une limite : elle ne va que dans **un sens**, du lieu connu
vers le lieu défini. C'est ce qui bloque en partie 2.

---

## Partie 2 : pourquoi la récursion ne suffit plus

`X` n'est défini nulle part. On ne le voit que dans :

```
FRJKTS is -112,-25 from X        (ligne 29)
FRJKTS is -112,-25 from JCKFKF   (ligne 404)
```

`FRJKTS` est à la fois X décalé de (−112, −25) et JCKFKF décalé de
(−112, −25). Donc **X et JCKFKF sont au même endroit**.

Il faut donc lire les instructions **dans tous les sens**. Par exemple :

- dans « B is +17 from A », si l'on connaît B, on connaît aussi A (A = B − 17) ;
- dans « D is between E and B », deux lieux connus sur trois suffisent pour
  trouver le troisième.

Même en exploitant toutes ces déductions de proche en proche, on reste bloqué :
certaines positions ne se trouvent qu'en considérant **plusieurs instructions en
même temps**. C'est exactement la situation d'un système d'équations, comme au
lycée :

```
x + y = 10
x − y = 2
```

Aucune des deux équations, seule, ne donne x. Ensemble, elles donnent
x = 6 et y = 4.

---

## Étape 1 : chaque instruction devient une équation

On traite x et y séparément, avec exactement le même calcul. Ci-dessous, on ne
parle que de x.

La règle est la suivante : **mettre tous les lieux à gauche du `=` et tous les
nombres à droite.**

| Instruction | On écrit | On réarrange |
|---|---|---|
| `A is at 10606` | A = 10606 | **A = 10606** |
| `B is +17 from A` | B = A + 17 | **B − A = 17** |
| `D is between E and B` | D = (E + B) / 2 | **2D − E − B = 0** |

Pour le « between », on multiplie par 2 des deux côtés pour se débarrasser de
la fraction.

Le nombre écrit devant chaque lieu est son **coefficient**. Un lieu absent de
l'équation a un coefficient de 0.

### Vérification sur l'exemple de l'énoncé

- `B − A = 17` avec A = 10606 donne B = 10623. ✔
- `2D − E − B = 0` avec E = 10379 et B = 10623 donne 2D = 21002, donc
  D = 10501. ✔

---

## Étape 2 : ranger les coefficients dans un tableau

Toutes les équations sont rangées dans un tableau, appelé une **matrice** :

- une **ligne** par instruction ;
- une **colonne** par lieu ;
- une dernière colonne pour ce qu'il y a à droite du `=`.

Prenons un petit exemple :

```
A is at 10
B is +4 from A
Z is between A and B
W is +1 from V
```

|                  | A  | B  | Z | V  | W | = |
|------------------|----|----|---|----|---|---|
| `A is at 10`     | 1  | 0  | 0 | 0  | 0 | 10 |
| `B is +4 from A` | −1 | 1  | 0 | 0  | 0 | 4  |
| `Z between A, B` | −1 | −1 | 2 | 0  | 0 | 0  |
| `W is +1 from V` | 0  | 0  | 0 | −1 | 1 | 1  |

Chaque ligne se relit comme une équation. La ligne 3, par exemple, dit
−A − B + 2Z = 0.

Au départ, les coefficients ne valent que 0, 1, −1 ou 2. La colonne de
droite, elle, peut contenir n'importe quel nombre.

Sur l'input complet, on obtient 795 lignes (les instructions) et 893 colonnes
(les lieux).

---

## Étape 3 : l'élimination de Gauss-Jordan

C'est la méthode « par substitution » du lycée, appliquée de façon
systématique pour pouvoir traiter des centaines d'équations.

**Le but** : arriver à un tableau où chaque ligne se lit directement comme
« un lieu = une valeur ».

On traite les lieux **un par un**, colonne par colonne. Pour chaque colonne,
on fait trois choses.

### 3a. Choisir le pivot

On cherche, parmi les équations **pas encore utilisées**, une équation qui
contient ce lieu, c'est-à-dire dont le coefficient dans cette colonne n'est pas
0. Cette équation devient la **référence** pour ce lieu. Son coefficient est
appelé le **pivot**.

S'il y a plusieurs candidates, on prend celle dont le coefficient est **le plus
grand en valeur absolue**. Mathématiquement, n'importe laquelle conviendrait,
mais l'ordinateur calcule avec des nombres à virgule qui ont une précision
limitée. Diviser par un nombre minuscule amplifierait les petites erreurs
d'arrondi.

S'il n'y a **aucune** candidate, ce lieu n'a pas de pivot : on dit que c'est une
**variable libre**. On passe à la colonne suivante.

### 3b. Mettre le pivot à 1

On divise toute l'équation de référence par le pivot. Par exemple :

```
2Z − A − B = 0   devient   Z − 0,5A − 0,5B = 0
```

### 3c. Éliminer ce lieu de toutes les autres équations

Pour chaque autre équation qui contient ce lieu, on lui retranche l'équation de
référence, multipliée par ce qu'il faut pour que le coefficient tombe à 0.
C'est exactement « remplacer A par sa valeur » quand on résout à la main.

« Jordan » veut dire qu'on fait ce nettoyage **dans toutes les autres
équations**, celles du dessus comme celles du dessous. Ainsi, à la fin, le
tableau se lit directement, sans calcul supplémentaire.

### Déroulé sur le petit exemple

**Colonne A.** La ligne `A = 10` sert de référence. On élimine A partout
ailleurs :

```
A = 10
B = 14          (car B − A = 4)
2Z − B = 10     (car 2Z − A − B = 0)
W − V = 1
```

**Colonne B.** La ligne `B = 14` sert de référence. On élimine B :

```
A = 10
B = 14
2Z = 24
W − V = 1
```

**Colonne Z.** La ligne `2Z = 24` sert de référence. On la divise par 2 :

```
A = 10
B = 14
Z = 12
W − V = 1
```

**Colonne V.** La ligne `W − V = 1` sert de référence. On la divise par −1 :

```
V − W = −1
```

**Colonne W.** Aucune équation restante ne contient W : **W est libre**.

Au fil des calculs, des coefficients comme 0,5 ou 0,25 apparaissent : le milieu
d'un milieu, c'est un quart. C'est pour ça que le code calcule avec des nombres
à virgule (`double`).

---

## Étape 4 : lire les résultats

Une fois l'élimination terminée, trois cas sont possibles pour chaque lieu.

| Ce que dit la ligne | Conclusion |
|---|---|
| `A = 10` (aucun autre lieu) | A est **déterminé** |
| `V − W = −1` (contient un lieu libre) | V n'est **pas déterminé** : il dépend de W, qui peut valoir n'importe quoi |
| `0 = 5` (plus aucun lieu, mais pas 0 à droite) | deux instructions se **contredisent** |

Une ligne `0 = 0` voudrait dire qu'une instruction était **redondante** : elle
n'apportait rien de nouveau.

V et W, c'est un petit groupe de lieux reliés entre eux mais **jamais
rattachés** à une position connue (`is at`). On sait où l'un est par rapport à
l'autre, mais pas où ils sont sur la carte.

---

## Résultats sur l'input

```
795 équations, 893 lieux, rang 795, 612 lieux déterminés
SHOVEL en 16535,17531    (identique à la partie 1 : bonne vérification)
X      en 13630,11827
```

- **Le rang** est le nombre d'équations qui ont servi de référence. Ici,
  795 = toutes les équations. Aucune n'est redondante, et aucune ne contredit
  les autres.
- **612 lieux** sont déterminés, dont `X`. Les 281 autres font partie de
  groupes « flottants », comme V et W.
- On retrouve le résultat de la partie 1 pour `SHOVEL`, ce qui confirme que la
  méthode est cohérente.

---

## Où regarder dans le code

| Étape | Dans `day07/main.c` |
|---|---|
| Lecture de toutes les instructions | `charger()`, tableau `C` |
| Partie 1 : récursion + mémoïsation | `pos()` |
| Construction de la matrice | début de `resoudre()` |
| Choix du pivot, normalisation, élimination | boucle `for (col …)` de `resoudre()` |
| Détection des contradictions | lignes sous `rang` |
| Lecture des lieux déterminés | fin de `resoudre()` |

```sh
cd day07 && make run
```
