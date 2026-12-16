# Jour 11 : Sprawling Warehouse

## Le problème

L'input est un programme pour une machine à un seul registre, `acc`. Il n'y a
que deux instructions, chacune avec une condition facultative :

```
acc = acc + X            (translation)
acc = X - acc            (symétrie autour de X/2)
... if acc < Y           (exécutée seulement si acc < Y)
... if acc > Y           (exécutée seulement si acc > Y)
```

On exécute les instructions une seule fois, de haut en bas.

- **Partie 1** : que vaut `acc` à la fin si on part de 2026 ?
- **Partie 2** : combien d'entiers de départ (négatifs compris, sans aucune
  borne) donnent 2026 à la fin ?

## Partie 1 : exécuter

On lit chaque ligne et on l'exécute. Les nombres vont jusqu'à environ 10¹⁴,
donc on utilise des `long long` (entiers sur 64 bits).

## Partie 2 : remonter le programme à l'envers

On ne peut pas essayer tous les entiers : il y en a une infinité. On part donc
de la fin et on remonte le programme.

### L'idée

On note E l'ensemble des valeurs qui, à partir d'un certain point du
programme, finissent sur 2026. À la toute fin, E = {2026}. On remonte les
instructions une par une, de la dernière à la première, et on calcule à chaque
fois **l'ensemble des valeurs avant l'instruction** qui donnent une valeur de E
après.

Pour une instruction `acc = g(acc) if condition`, une valeur v de E peut venir :

1. d'une valeur u pour laquelle la condition était **vraie** et g(u) = v. On
   inverse g : u = v − X pour `acc + X`, et u = X − v pour `X - acc`, qui est
   son propre inverse ;
2. de v elle-même, si la condition était **fausse** pour v, puisque
   l'instruction n'a alors rien changé.

### Pourquoi des intervalles

Les ensembles deviennent vite énormes (la réponse dépasse 10¹⁴), mais ils se
décrivent bien comme des **unions d'intervalles** `[a, b]` :

- l'image inverse d'un intervalle par une translation ou une symétrie est
  encore un intervalle ;
- une condition `acc < Y` coupe un intervalle en deux morceaux au plus.

Exemple avec `acc = acc + 10 if acc < 100`, et E = [95, 120] après :

```
cas 1 (condition vraie) : u = v − 10 ∈ [85, 110], et u < 100  → [85, 99]
cas 2 (condition fausse) : u = v ∈ [95, 120], et u ≥ 100       → [100, 120]
avant l'instruction : [85, 99] ∪ [100, 120] = [85, 120]
```

Après chaque instruction, on **trie** les intervalles et on **fusionne** ceux
qui se touchent ou se chevauchent, pour que leur nombre reste raisonnable.

À la fin, la réponse est la somme des longueurs `b − a + 1`.

## Vérifications

- Exemple : 40 valeurs trouvées. Une force brute qui teste tous les entiers
  de −100 000 à 100 000 en trouve aussi 40.
- Input : la partie 1 donne **49492139** ; la partie 2 donne
  **190619905590320**, sous la forme d'une union de 108 254 intervalles.
  Pour chaque intervalle, on exécute le programme sur ses deux bouts : tous
  donnent bien 2026.

## Complexité

Chaque instruction peut au plus doubler le nombre d'intervalles, mais les
fusions le limitent (environ 100 000 au final). Le tri domine :
O(n × k log k) pour n instructions et k intervalles, soit environ 50 ms.
