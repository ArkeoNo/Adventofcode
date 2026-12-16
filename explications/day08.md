# Jour 8 : Word Pass

## Le problème

On part d'une courte **graine** (par exemple `abcde`) et on l'allonge étape par
étape. À l'**étape N**, on prend les N lettres qui commencent à la N-ième lettre
de la chaîne, et on les recopie **à l'envers** à la fin.

```
étape 1 : abcde         → copie "a"   → abcdea
étape 2 : abcdea        → copie "cb"  → abcdeacb   ("bc" à l'envers)
étape 3 : abcdeacb      → copie "edc" → abcdeacbedc
...
```

Le mot de passe est formé des `longueur` lettres qui commencent à la position
`start` (comptée à partir de 1).

- **Partie 1** : `start` vaut environ 1700.
- **Partie 2** : on ajoute 100 000 000 000 000 (10¹⁴) à `start`.

## Partie 1 : simuler

La chaîne s'allonge de N lettres à l'étape N. Après 60 étapes, elle fait déjà
environ 1800 lettres. On applique donc l'algorithme tel quel, jusqu'à ce que la
chaîne soit assez longue, puis on lit le mot de passe.

En indices C (qui commencent à 0), l'étape N copie les positions N−1 à 2N−2.
La k-ième lettre ajoutée (k = 0, 1, …, N−1) vient de la position
`(N−1) + (N−1−k)`, ce qui donne bien l'ordre inversé.

## Partie 2 : pourquoi on ne peut plus simuler

Pour atteindre la position 10¹⁴, il faudrait une chaîne de 100 000 milliards de
lettres, soit environ 100 To de mémoire. Impossible.

Mais chaque lettre ajoutée n'est qu'une **copie** d'une lettre plus ancienne.
Pour connaître une lettre, il suffit donc de savoir **de quelle position elle
est la copie**, puis de recommencer avec cette position, jusqu'à tomber dans la
graine.

## Remonter d'une position à sa source

### La longueur après chaque étape

Avec une graine de `s` lettres, chaque étape N ajoute N lettres :

```
L(N) = s + 1 + 2 + … + N = s + N(N+1)/2
```

### Quelle étape a créé la position p ?

Si `p < s`, la lettre est dans la graine : c'est fini.

Sinon, la lettre a été ajoutée à l'étape N telle que

```
L(N−1) ≤ p < L(N)
```

c'est-à-dire que `p` tombe dans le bloc ajouté à l'étape N. Comme
L(N) ≈ N²/2, on a N ≈ √(2(p − s)). On part de cette estimation, puis on
l'ajuste de ±1 pour corriger les arrondis.

### De quelle position est-elle la copie ?

Sa place dans le bloc ajouté est `k = p − L(N−1)`. D'après la règle de la
partie 1, elle est la copie de la position

```
p' = (N−1) + (N−1−k) = 2N − 2 − k
```

On remplace `p` par `p'` et on recommence.

### Exemple

Avec la graine `abcde` (s = 5), quelle est la lettre en position 10 (indice 0) ?

- L(3) = 5 + 6 = 11 et L(2) = 5 + 3 = 8. On a 8 ≤ 10 < 11 : c'est l'étape 3, avec
  k = 10 − 8 = 2.
- Source : p' = 2·3 − 2 − 2 = 2. C'est dans la graine : `abcde`[2] = **c**.

On vérifie : après l'étape 3, la chaîne vaut `abcdeacbedc`, dont la lettre
d'indice 10 est bien `c`.

## Pourquoi c'est si rapide

À chaque remontée, la position passe de p à environ 2N ≈ 2√(2p) : elle est à
peu près remplacée par sa racine carrée.

```
10¹⁴  →  ~2,8·10⁷  →  ~1,5·10⁴  →  ~350  →  ~50  →  … → graine
```

Il suffit d'une dizaine d'itérations par lettre, pour 16 lettres :
instantané.

## Détails techniques

- Les positions dépassent 2³¹ : tout est calculé en `unsigned long long`
  (64 bits). N vaut environ 1,4·10⁷, donc N(N+1)/2 ≈ 10¹⁴ tient sans problème.
- La racine carrée est calculée en `long double` (`sqrtl`), puis corrigée par
  les deux boucles `while` : même si l'arrondi est faux d'une unité, le bon N
  est retrouvé.
- Il faut que la graine fasse au moins 2 lettres. Sinon, à l'étape 2, les
  lettres à copier n'existeraient pas encore (la simulation le vérifie).

## Vérifications

- La remontée est testée sur la partie 1 : elle donne le même mot de passe que
  la simulation.
- Exemples de l'énoncé : `dceacbed` (partie 1) et `edebcaac` (partie 2).
