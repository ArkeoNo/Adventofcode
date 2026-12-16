# Jour 1 : Dusty Shed

## Le problème

L'input est une liste de nombres entiers (des identifiants entre 0 et 1000).
On veut :

1. les **3 identifiants les plus fréquents**, et le produit de ces 3 identifiants ;
2. les **3 identifiants les moins fréquents** (parmi ceux qui apparaissent au
   moins une fois), et leur produit.

## L'idée

Les identifiants sont petits (au plus 1000) : pas besoin de table de hachage,
un simple tableau suffit.

```
c[id] = nombre de fois où id apparaît
```

On lit chaque nombre de l'input et on fait `c[x]++`. C'est un **histogramme**.

## Trouver les 3 meilleurs

On répète trois fois :

1. parcourir tout le tableau et repérer l'identifiant qui a le plus grand
   compteur (ou le plus petit compteur non nul, selon la question) ;
2. l'afficher et le multiplier dans le produit ;
3. mettre son compteur à 0 dans une **copie** du tableau, pour qu'il ne soit
   pas choisi une deuxième fois.

Trier serait aussi possible, mais avec seulement 3 éléments à extraire, trois
parcours de 1001 cases sont plus simples.

La même fonction `calc(plus)` sert aux deux questions : le paramètre `plus`
choisit si l'on cherche le maximum ou le minimum.

## Détails

- Le produit peut dépasser la capacité d'un `int` : il est calculé en
  `long long`.
- La recherche du minimum ignore les compteurs à 0 (`if (t[i] && …)`), sinon
  elle choisirait un identifiant absent de l'input.

## Complexité

Lecture en O(n), puis 3 × 1001 comparaisons par question : instantané.
