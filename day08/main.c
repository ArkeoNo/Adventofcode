#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

/* Étend la graine jusqu'à contenir le mot de passe, puis le lit.
   Étape N : on prend les N lettres à partir de la N-ième (indice N-1)
   et on les recopie à l'envers à la fin de la chaîne. */
void mot_de_passe(const char *graine, long debut, long longueur, char *res) {
    long besoin = debut - 1 + longueur; /* debut est compté à partir de 1 */
    char *s = malloc(besoin + 1000);
    long l = strlen(graine);
    memcpy(s, graine, l);
    for (long n = 1; l < besoin; n++) {
        if (2 * n - 1 > l) { fprintf(stderr, "Graine trop courte\n"); exit(1); }
        for (long k = 0; k < n; k++)
            s[l + k] = s[(n - 1) + (n - 1 - k)]; /* lettres n-1 .. 2n-2, à l'envers */
        l += n;
    }
    memcpy(res, s + debut - 1, longueur);
    res[longueur] = '\0';
    free(s);
}

/* Partie 2 : la chaîne est trop longue pour être construite. On retrouve une
   lettre en remontant à la position dont elle est la copie.
   Longueur après l'étape N : L(N) = s + N(N+1)/2  (s = longueur de la graine).
   La position p (indice 0) a été ajoutée à l'étape N telle que
   L(N-1) <= p < L(N) ; c'est la k-ième lettre ajoutée (k = p - L(N-1)),
   copie de la position (N-1) + (N-1-k). */
typedef unsigned long long u64;

u64 L(u64 s, u64 n) { return s + n * (n + 1) / 2; }

char lettre(const char *graine, u64 p) {
    u64 s = strlen(graine);
    while (p >= s) {
        /* plus petit N tel que L(N) > p : estimation par la racine, puis ajustement */
        u64 n = (u64)sqrtl(2.0L * (p - s));
        while (n > 0 && L(s, n - 1) > p) n--;
        while (L(s, n) <= p) n++;
        u64 k = p - L(s, n - 1);
        p = 2 * n - 2 - k;
    }
    return graine[p];
}

void mot_de_passe_long(const char *graine, u64 debut, u64 longueur, char *res) {
    for (u64 i = 0; i < longueur; i++)
        res[i] = lettre(graine, debut - 1 + i);
    res[longueur] = '\0';
}

int main(int argc, char *argv[]) {
    char res[256];
    mot_de_passe("abcde", 60, 8, res);
    printf("Exemple : %s (attendu dceacbed)\n", res);
    mot_de_passe_long("abcde", 60, 8, res);
    printf("Exemple (remontée) : %s (attendu dceacbed)\n", res);
    mot_de_passe_long("abcde", 100000000000060ULL, 8, res);
    printf("Exemple partie 2 : %s (attendu edebcaac)\n", res);

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    char graine[256];
    long debut, longueur;
    if (fscanf(f, " Seed: %255s Password start: %ld Password length: %ld",
               graine, &debut, &longueur) != 3) {
        fprintf(stderr, "Input illisible\n");
        return 1;
    }
    fclose(f);
    mot_de_passe(graine, debut, longueur, res);
    printf("\nPartie 1 : %s\n", res);
    mot_de_passe_long(graine, debut, longueur, res);
    printf("Partie 1 (remontée) : %s\n", res);
    mot_de_passe_long(graine, debut + 100000000000000ULL, longueur, res);
    printf("Partie 2 : %s\n", res);
    return 0;
}
