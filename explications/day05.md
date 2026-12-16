# Jour 5 : Rhythmic Factory

## Le problème

Un micro-ondes affiche un nombre, qui vaut 0 au départ. Il a des boutons
étranges (l'input) :

| Bouton | Effet |
|---|---|
| `[A]` | ajoute le chiffre A à droite (remplace le 0 initial) |
| `[*A]` | multiplie par A |
| `[/A]` | divise par A, en arrondissant vers le bas |
| `[A->B]` | remplace tous les chiffres A par B |
| `[oct]` | remplace le nombre par l'écriture de sa valeur en base 8 |
| `[bksp]` | efface le dernier chiffre |

- **Partie 1** : la somme de tous les nombres **distincts** atteignables en au
  plus 3 pressions.
- **Partie 2** : même question avec un nombre **quelconque** de pressions,
  mais l'écran n'affiche que 4 chiffres. Un bouton qui ferait dépasser 9999 ne
  fait rien.

## Appliquer un bouton

Le code transforme l'input en une liste de boutons, puis une fonction
`appuyer(bouton, valeur)` renvoie la nouvelle valeur.

Certains boutons sont de l'**arithmétique** (`*`, `/`, `bksp`, qui est une
division par 10). D'autres agissent sur les **chiffres** du nombre :

- ajouter un chiffre : on écrit le nombre en texte, on colle le chiffre au bout,
  puis on relit le nombre ;
- `A->B` : on remplace dans le texte ;
- `oct` : on écrit le nombre en base 8 (`printf("%o")`), puis on **relit ce
  texte comme un nombre décimal**. Par exemple, 9 s'écrit `11` en base 8, et
  l'écran affiche donc onze.

Il y a un cas particulier : `[0->9]` sur l'affichage `0` donne `9`. Ça marche
tout seul, puisque le texte `"0"` devient `"9"`.

## Partie 1 : exploration par niveaux

On construit l'ensemble des nombres atteignables, pression après pression :

```
niveau 0 : {0}
niveau 1 : tous les résultats d'un bouton appliqué à un nombre du niveau 0
niveau 2 : tous les résultats d'un bouton appliqué à un nombre du niveau 1
niveau 3 : idem
```

On réunit tous les niveaux et on **supprime les doublons** : l'énoncé dit de
compter chaque nombre une seule fois. Le code trie le tableau, puis élimine
les valeurs identiques consécutives.

Avec 9 boutons, il y a au plus 9³ = 729 combinaisons : très peu.

## Partie 2 : parcours en largeur sur 10 000 états

Avec un nombre illimité de pressions, on ne peut pas énumérer les combinaisons
de boutons. Mais l'écran ne peut afficher que les valeurs de **0 à 9999** : il
n'y a que **10 000 états possibles**.

C'est un parcours en largeur (**BFS**) classique sur un graphe :

- chaque **nœud** est une valeur affichée ;
- chaque **arête** est un bouton : de `v` vers `appuyer(bouton, v)`.

```
vu[0] = vrai ; file = [0]
tant que la file n'est pas vide :
    v = défiler
    somme += v
    pour chaque bouton :
        w = appuyer(bouton, v)
        si w ≤ 9999 et pas encore vu : marquer vu, enfiler w
```

Quand un bouton ferait dépasser 9999, il « ne fait rien ». On reste donc sur
`v`, qui est déjà vu : on peut simplement ignorer ce cas.

Le tableau `vu` garantit que chaque valeur n'est traitée qu'une fois. Le
parcours s'arrête forcément, puisqu'il n'y a que 10 000 valeurs possibles.

## Vérifications

L'exemple de l'énoncé est testé : 4268 (22 nombres) pour la partie 1, et
35 332 647 pour la partie 2.

## Complexité

Partie 2 : au plus 10 000 états × 9 boutons. Instantané.
