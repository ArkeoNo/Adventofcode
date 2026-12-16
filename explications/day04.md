# Jour 4 : Perilous Pier

## Le problème

Chaque ligne de l'input est un code-barres : une suite de couleurs
(`r o y g b v`), où certaines couleurs illisibles sont remplacées par `?`.

Une imprimante reçoit une courte liste d'instructions et la **répète** jusqu'à
atteindre la longueur voulue. Les `?` peuvent recevoir n'importe quelle couleur.

- **Partie 1** : pour chaque ligne, le nombre minimum d'instructions, puis la
  somme sur toutes les lignes.
- **Partie 2** : en fait, tout le fichier est **un seul** code-barres
  (20 000 couleurs). Même question.

## L'idée : chercher la plus petite période

Donner `p` instructions à l'imprimante revient à produire une chaîne
**périodique de période p** : la position `i` reçoit l'instruction numéro
`i mod p`.

Les positions qui ont le même reste modulo `p` forment une **classe** et
reçoivent toutes la même couleur. Une période `p` est donc possible si, dans
chaque classe, toutes les couleurs **connues** sont identiques. Les `?` ne
gênent jamais.

Exemple avec `o??v???y` et `p = 5` :

```
position :  0 1 2 3 4 5 6 7
couleur  :  o ? ? v ? ? ? y
classe   :  0 1 2 3 4 0 1 2
```

- Classe 0 : `o` et `?`, d'accord.
- Classe 2 : `?` et `y`, d'accord.
- Classe 3 : `v` seul, d'accord.

Donc `p = 5` fonctionne. Avec `p = 4`, en revanche, la classe 3 contiendrait
`v` (position 3) et `y` (position 7) : conflit.

On teste `p = 1, 2, 3, …` et on garde le **premier** qui fonctionne. Dans le
pire cas, `p` vaut la longueur de la chaîne : on recopie tout.

## Partie 1 : version directe

Les lignes font au plus 8 caractères. Pour chaque position, on la compare à
toutes les positions précédentes de la même classe. C'est un peu naïf, mais
largement suffisant.

## Partie 2 : version efficace

Avec 20 000 caractères, la comparaison à toutes les positions précédentes
devient trop coûteuse. On remarque qu'il suffit de retenir **une seule
couleur par classe** : la première couleur connue rencontrée.

```
pour p = 1, 2, 3, … :
    classe[0..p−1] = « vide »
    pour chaque position i (en ignorant les '?') :
        c = i mod p
        si classe[c] est vide : classe[c] = couleur
        sinon, si classe[c] ≠ couleur : conflit, essayer le p suivant
    pas de conflit : la réponse est p
```

Chaque période se vérifie en **un seul passage** (O(n)), et on s'arrête dès le
premier conflit.

## Vérifications

Les exemples de l'énoncé sont testés : 3, 2, 5, 4, 1, 1 (total 16) pour la
partie 1, et 16 pour l'exemple de la partie 2.

## Complexité

Partie 2 : au pire O(n × réponse), soit environ 20 000 × 1 591 opérations. En
pratique, le passage s'arrête tôt pour la plupart des périodes. Le programme
s'exécute en environ 0,05 s.
