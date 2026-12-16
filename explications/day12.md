# Jour 12 : Unfathomable Workshop

## Le problème

L'input décrit des **types de salles**. Chacun a un nom d'un caractère et
deux dessins de 19 × 19 :

- un **gabarit récursif** : une grille de noms de salles ;
- un **plan** : des murs `#` et du sol `.`, avec exactement **une porte au
  milieu de chacun des 4 côtés**.

On part du gabarit de la salle `T`. Faire une **expansion**, c'est remplacer
chaque nom de la carte par le gabarit de cette salle : la carte devient 19 fois
plus grande dans chaque direction. Après 8 expansions, on remplace chaque nom
par le plan de sa salle.

La carte finale fait 19¹⁰ ≈ 6 × 10¹² cases de côté. On veut le plus court
chemin (pas haut, bas, gauche, droite) d'une case libre de la colonne de gauche
à une case libre de la colonne de droite.

La partie 2 n'a pas de question : c'est la conclusion de l'histoire.

## Pourquoi on ne peut pas faire de parcours en largeur

La carte a environ 4 × 10²⁵ cases : impossible de la construire. Même sans la
construire, le chemin traverse au moins 19⁹ ≈ 3 × 10¹¹ salles, et un Dijkstra
qui avance case par case (ou salle par salle) ne finirait jamais.

## Première étape : raisonner sur les portes

À l'intérieur d'une salle, seules comptent ses 4 portes. Pour chaque type de
salle, un parcours en largeur dans son plan donne la **distance entre chaque
paire de portes** : une matrice 4 × 4. Une case infinie signifie que les deux
portes ne sont pas reliées. Passer de la porte Est d'une salle à la porte Ouest
de sa voisine coûte 1 pas.

On n'a alors plus besoin des cases : un chemin, c'est une suite de traversées
de salles (coût lu dans la matrice) et de passages d'une salle à sa voisine
(coût 1).

## L'observation clé : un bloc se comporte comme une salle

On appelle **bloc de niveau L** du type X :

- au niveau 0, la salle X elle-même (son plan) ;
- au niveau L, la grille 19 × 19 des blocs de niveau L − 1 donnée par le
  gabarit de X.

La carte finale est le bloc de niveau 9 du type `T`.

Regardons la première ligne du gabarit de `W` :

```
tFBTBWFGCsfTFBGFDHD
         ^
         seule salle dont la porte Nord mène quelque part
```

Toutes ces salles ont leur porte Nord **isolée** (reliée à aucune autre porte
de la salle), sauf celle du milieu. C'est vrai sur les 4 côtés de chaque
gabarit. Un bloc n'a donc, comme une salle, **qu'une seule ouverture utile par
côté, au milieu**. Les autres portes du bord sont des culs-de-sac.

Conséquence : un bloc de n'importe quel niveau se résume, lui aussi, par une
**matrice 4 × 4** des distances entre ses 4 portes du milieu.

## Calcul niveau par niveau

Pour chaque niveau L de 1 à 9, et pour chaque type de salle X :

1. On construit le graphe du bloc : 19 × 19 sous-blocs, avec 4 portes chacun,
   soit 1 444 nœuds. Traverser un sous-bloc coûte la valeur de sa matrice de
   niveau L − 1, et passer d'un sous-bloc à son voisin coûte 1.
2. Un Dijkstra depuis chacune des 4 portes du milieu donne la matrice du bloc
   de niveau L.

La réponse est la distance Ouest → Est du bloc `T` de niveau 9.

Les distances atteignent environ 10¹⁵ : on utilise des `long long`.

### On vérifie l'observation au lieu de la supposer

Si une porte de bord hors du milieu menait quelque part, le résumé 4 × 4 serait
faux. À chaque niveau et pour chaque bloc, le programme lance donc un Dijkstra
depuis chaque porte de bord qui n'est pas au milieu, et vérifie qu'elle
n'atteint aucune autre porte du bord. Sur l'input, aucune ne le fait.

## Vérifications

- Exemple de l'énoncé (salles 5 × 5) : 40 sans expansion, et **19472200**
  après 8 expansions, comme attendu.
- Le programme garde une **méthode directe** (`./main input.txt --direct N`) :
  un Dijkstra sur les portes de la carte, sans la construire. Le type d'une
  salle se retrouve en descendant les gabarits. Elle est trop lente pour
  8 expansions avec des salles 19 × 19, mais elle donne les mêmes résultats que
  la méthode par blocs :
  - sur l'exemple, de 0 à 6 expansions ;
  - sur l'input, de 0 à 2 expansions (1228, 36824, 1132434).
- Input : **960252079582618**.

## Complexité

9 niveaux × 36 types × 4 Dijkstra sur 1 444 nœuds, plus les vérifications :
environ 0,35 s.
