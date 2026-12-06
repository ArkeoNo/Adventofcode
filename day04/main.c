#include <stdio.h>
#include <string.h>

/* Plus petite période p telle que toutes les couleurs connues d'une même
   classe (position mod p) soient identiques ; les '?' sont des jokers. */
int instructions(const char *s) {
    int n = strlen(s);
    for (int p = 1; p < n; p++) {
        int ok = 1;
        for (int i = p; i < n && ok; i++)
            /* compare à toutes les positions précédentes de la même classe */
            for (int j = i - p; j >= 0 && ok; j -= p)
                if (s[i] != '?' && s[j] != '?' && s[i] != s[j])
                    ok = 0;
        if (ok) return p;
    }
    return n > 0 ? n : 0;
}

/* Partie 2 : même problème sur une très longue chaîne, en O(n) par période :
   on mémorise la couleur connue de chaque classe (position mod p). */
int instructions_long(const char *s) {
    int n = strlen(s);
    static char classe[1 << 20];
    for (int p = 1; p < n; p++) {
        memset(classe, 0, p);
        int ok = 1;
        for (int i = 0; i < n && ok; i++) {
            if (s[i] == '?') continue;
            char *c = &classe[i % p];
            if (!*c) *c = s[i];
            else if (*c != s[i]) ok = 0;
        }
        if (ok) return p;
    }
    return n > 0 ? n : 0;
}

int main(int argc, char *argv[]) {
    /* Exemples de l'énoncé */
    const char *ex[] = {"rgbrgbrgbr", "?rv", "o??v???y", "??bg?v??", "??b?????", "???"};
    int attendu[] = {3, 2, 5, 4, 1, 1};
    int somme = 0;
    for (int i = 0; i < 6; i++) {
        int r = instructions(ex[i]);
        somme += r;
        printf("Exemple %-10s : %d (attendu %d)\n", ex[i], r, attendu[i]);
    }
    printf("Total exemples : %d (attendu 16)\n", somme);
    const char *ex2 = "rro???g?g?????r???????g???yy?v?o???vb?g???y??v?or????r?o????????r??v?r";
    printf("Exemple partie 2 : %d (attendu 16)\n", instructions_long(ex2));
    static char tout[1 << 20];
    size_t lt = 0;

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    char ligne[4096];
    long long total = 0;
    int nb = 0;
    while (fgets(ligne, sizeof ligne, f)) {
        ligne[strcspn(ligne, "\r\n")] = '\0';
        if (!*ligne) continue;
        total += instructions(ligne);
        nb++;
        size_t l = strlen(ligne);
        if (lt + l >= sizeof tout) { fprintf(stderr, "Entrée trop longue\n"); return 1; }
        memcpy(tout + lt, ligne, l);
        lt += l;
    }
    fclose(f);
    tout[lt] = '\0';
    printf("\nPartie 1 - %d codes-barres, total d'instructions : %lld\n", nb, total);
    printf("Partie 2 - code-barre unique de %zu couleurs : %d instructions\n",
           lt, instructions_long(tout));
    return 0;
}
