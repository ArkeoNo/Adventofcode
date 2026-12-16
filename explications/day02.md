# Jour 2 : Fulminating Farmland

## Le problème

Un robot avance sur une suite infinie de points de couleur qui se répète :

```
roygbvroygbvroygbv...
```

Il part d'un point rouge. Le programme (l'input) est une suite de couleurs. Pour
chaque lettre, le robot avance jusqu'au **prochain** point de cette couleur.

- **Partie 1** : distance totale parcourue en suivant le programme.
- **Partie 2** : on a le droit de **réordonner** le programme. Les Elfes veulent
  qu'à chaque pas le robot fasse le plus grand déplacement possible. Quelle
  distance obtient-on ?

## Partie 1 : un simple calcul modulo 6

Inutile de simuler la suite de points : seule compte la **couleur** sur laquelle
se trouve le robot. On numérote les couleurs de 0 à 5 (`r o y g b v`).

Pour aller de la couleur `pos` à la couleur `cible`, il faut avancer de
`cible − pos` cases, modulo 6. Il y a un piège : si `cible == pos`, le robot ne
reste pas sur place, il va au point **suivant** de la même couleur, soit
6 cases plus loin. La distance est donc toujours entre 1 et 6 :

```
distance = (cible − pos + 5) % 6 + 1
```

| pos → cible | cible − pos | distance |
|---|---|---|
| r → o | 1 | 1 |
| r → b | 4 | 4 |
| r → r | 0 | **6** (et non 0) |
| o → r | −1 | 5 |

Le `+5 … +1` décale l'intervalle : au lieu d'obtenir 0 à 5, on obtient 1 à 6.
Le `+5` évite aussi un nombre négatif avant le `%`, ce que le C gère mal.

On additionne ces distances pour tout le programme.

## Partie 2 : un algorithme glouton

Puisqu'on peut réordonner le programme, l'ordre d'origine n'a plus
d'importance : seul compte le **nombre de lettres de chaque couleur**. On
commence donc par compter les lettres.

Ensuite, à chaque pas, on applique la règle de l'énoncé : choisir l'instruction
qui fait aller le plus loin.

- Le plus loin possible, c'est 6 : la couleur **sur laquelle on est déjà**.
- Ensuite 5 : la couleur **juste avant** (`pos − 1`, soit `pos + 5` modulo 6).
- Puis 4, 3, 2, et enfin 1.

On teste donc les distances de 6 à 1, et on prend la première couleur dont il
reste au moins une lettre :

```
pour d de 6 à 1 :
    cible = (pos + d) % 6
    s'il reste des lettres de la couleur cible :
        en utiliser une, avancer de d, pos = cible
        arrêter de chercher
```

C'est un algorithme **glouton** : il fait à chaque pas le meilleur choix
immédiat, sans réfléchir à la suite. Ici, l'énoncé impose justement cette
règle : on n'a pas à prouver qu'elle donne le maximum global.

## Vérifications

Le code calcule d'abord tous les exemples de l'énoncé et affiche les valeurs
attendues à côté (16, 11, 30, 35 pour la partie 1 ; 32, 33, 55, 103 pour la
partie 2).

## Complexité

Partie 1 : un parcours du programme. Partie 2 : au plus 6 essais par lettre.
Linéaire dans les deux cas.
