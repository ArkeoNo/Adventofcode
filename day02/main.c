#include <stdio.h>
#include <string.h>

/* Distance totale parcourue en suivant le programme, en partant d'un point rouge */
long long distance(const char *prog) {
    const char *couleurs = "roygbv";
    int pos = 0; /* indice de la couleur courante dans "roygbv" */
    long long total = 0;
    for (const char *p = prog; *p; p++) {
        const char *q = strchr(couleurs, *p);
        if (!q || !*p) continue; /* ignore retours à la ligne, etc. */
        int cible = q - couleurs;
        total += (cible - pos + 5) % 6 + 1; /* 1..6 : toujours le point *suivant* */
        pos = cible;
    }
    return total;
}

/* Partie 2 : on réordonne le programme, à chaque pas on prend l'instruction
   qui fait aller le plus loin (même couleur = 6, puis couleur précédente = 5, ...) */
long long distance2(const char *prog) {
    const char *couleurs = "roygbv";
    int cpt[6] = {0}, reste = 0;
    for (const char *p = prog; *p; p++) {
        const char *q = strchr(couleurs, *p);
        if (q) { cpt[q - couleurs]++; reste++; }
    }
    int pos = 0;
    long long total = 0;
    for (; reste > 0; reste--) {
        for (int d = 6; d >= 1; d--) {
            int cible = (pos + d) % 6;
            if (cpt[cible]) {
                cpt[cible]--;
                total += d;
                pos = cible;
                break;
            }
        }
    }
    return total;
}

int main(int argc, char *argv[]) {
    /* Exemples de l'énoncé */
    const char *ex[] = {"obbvb", "roygbv", "vbgyor", "vvvvvv"};
    long long attendu[] = {16, 11, 30, 35};
    for (int i = 0; i < 4; i++)
        printf("Exemple %-6s : %lld (attendu %lld)\n", ex[i], distance(ex[i]), attendu[i]);
    const char *ex2[] = {"rybryb", "vrvbvg", "groovyyoyo", "roygbvroygbvroygbv"};
    long long attendu2[] = {32, 33, 55, 103};
    for (int i = 0; i < 4; i++)
        printf("Exemple 2 %-18s : %lld (attendu %lld)\n", ex2[i], distance2(ex2[i]), attendu2[i]);

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    static char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    buf[n] = '\0';
    fclose(f);
    printf("\nPartie 1 - distance totale : %lld\n", distance(buf));
    printf("Partie 2 - distance totale : %lld\n", distance2(buf));
    return 0;
}
