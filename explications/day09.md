# Jour 9 : Peaceful Parlor

## Le problème

L'input est une grille de 140 × 140 cases. Chaque case est :

- `#` : un obstacle, aucune trace ne peut y passer ;
- une trace intacte, qui relie la case à **exactement deux** voisines :
  `|` (haut-bas), `-` (gauche-droite), `F` (bas-droite), `7` (bas-gauche),
  `L` (haut-droite), `J` (haut-gauche) ;
- `.` : une trace abîmée, dont on ne connaît pas la forme.

Une trace ne peut se relier ni à un obstacle ni au bord de la grille, et deux
cases voisines doivent être d'accord : si une case se relie vers la droite, sa
voisine de droite se relie vers la gauche.

Chaque forme a un coût (`|` 2, `-` 3, `F` 5, `7` 7, `L` 11, `J` 13), multiplié
par `1 + ligne + 1000 × colonne` (lignes et colonnes comptées à partir de 0).

- **Partie 1** : déduire toutes les formes qui sont **forcées** par leurs
  voisines, puis additionner le coût des cases connues.
- **Partie 2** : les traces doivent former **une seule grande boucle** qui passe
  par toutes les cases non `#`. Retrouver toute la boucle et additionner les
  coûts.

## Partie 1 : propagation de contraintes

Chaque case garde la liste des formes **encore possibles** :

- une trace intacte : sa forme, et seulement elle ;
- une trace abîmée : les 6 formes au départ.

On retire ensuite toute forme qu'une voisine rend impossible. Prenons une forme
qui se relie vers le haut : la case du dessus doit pouvoir se relier vers le
bas. Si aucune des formes encore possibles au-dessus ne le permet, ou si le
dessus est un `#` ou le bord, la forme est éliminée. C'est pareil dans l'autre
sens : une forme qui ne se relie **pas** vers le haut exige que la case du
dessus puisse ne pas se relier vers le bas.

Retirer une forme peut en rendre d'autres impossibles chez les voisines. On
recommence donc à balayer la grille jusqu'à ce que plus rien ne change.

Exemple de l'énoncé : le coin en haut à gauche ne peut se relier ni vers le haut
ni vers la gauche, donc c'est forcément un `F`.

Pour stocker les formes possibles d'une case, on utilise un **masque de bits** :
6 bits, un par forme. Une case est résolue quand il ne reste qu'un seul bit.

## Partie 2 : une seule boucle

La propagation de la partie 1 ne suffit plus : beaucoup de cases gardent
plusieurs formes possibles. Il manque une information, celle qui dit que tout
forme **une seule** boucle.

### Raisonner sur les liaisons plutôt que sur les formes

Entre deux cases voisines, il y a une **liaison** qui peut être inconnue,
présente ou absente. La forme d'une case, c'est simplement l'ensemble de ses
deux liaisons présentes. Au départ :

- les liaisons vers un `#` ou vers le bord sont absentes ;
- les liaisons des traces intactes sont connues (présentes ou absentes).

### Règle 1 : chaque case a exactement 2 liaisons

- Une case qui a déjà 2 liaisons présentes : ses autres liaisons sont absentes.
- Une case qui n'a plus que 2 liaisons possibles : elles sont présentes.

### Règle 2 : pas de petite boucle

Les liaisons présentes forment des **morceaux de chemin**. Si une liaison
inconnue relie les deux bouts du même morceau, elle fermerait une boucle. Ce
n'est permis que si ce morceau contient **toutes** les cases : c'est alors la
grande boucle finale. Sinon, la boucle serait trop petite, et la liaison est
donc absente.

```
F-7      Le . du milieu en bas ne peut pas se relier aux deux bouts :
| |      la boucle se fermerait sans passer par le reste de la grille.
L.J ...
```

Pour savoir rapidement si deux cases sont sur le même morceau, on utilise un
**union-find**. Chaque morceau a un représentant. Relier deux cases fusionne
leurs morceaux, et on garde la taille de chaque morceau.

### Et si on est bloqué ?

Le programme sait faire une **hypothèse** : il choisit une liaison inconnue, la
suppose présente, propage, et revient en arrière (en la supposant absente) s'il
tombe sur une contradiction. Sur l'input, cela n'arrive jamais : les deux
règles suffisent à déduire toute la boucle, avec **0 hypothèse**. Cela prouve
aussi que la solution est unique, puisque chaque liaison a été forcée.

## Vérifications

| Test | Attendu | Obtenu |
|---|---|---|
| Exemple 1, partie 1 | 290521 | 290521 |
| Exemple 2, partie 1 | 50104 | 50104 |
| Exemple 3, partie 1 | 1853455 | 1853455 |
| Exemple 1, partie 2 | 662985 | 662985 |
| Exemple 3, partie 2 | 2663193 | 2663193 |

Sur l'input : partie 1 **8086139415**, partie 2 **8740966149**.

## Complexité

Un balayage coûte O(R × C), environ 20 000 cases. Le nombre de balayages dépend
de la distance sur laquelle les déductions se propagent, mais l'ensemble tourne
en moins de 30 ms.

## Où regarder dans le code

- `resoudre` : partie 1 (masques de formes possibles).
- `fixer` : pose une liaison et fusionne les morceaux (refuse une boucle trop
  petite).
- `propager` : applique les règles 1 et 2 jusqu'à ce que plus rien ne change.
- `chercher` : propagation, plus une hypothèse si nécessaire (inutile sur
  l'input).
- `reparer` : partie 2 complète.
