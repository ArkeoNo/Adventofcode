#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Une instruction : acc = acc + X (moins = 0) ou acc = X - acc (moins = 1),
   éventuellement conditionnée par acc < Y (cond = '<') ou acc > Y (cond = '>'). */
typedef struct {
    int moins;
    long long x;
    char cond; /* 0 si pas de condition */
    long long y;
} Instr;

#define MAXI 1000
static Instr P[MAXI];
static int n;

void lire(const char *ligne) {
    Instr *i = &P[n];
    char reste[64] = "";
    if (sscanf(ligne, "acc = acc + %lld%63[^\n]", &i->x, reste) >= 1) i->moins = 0;
    else if (sscanf(ligne, "acc = %lld - acc%63[^\n]", &i->x, reste) >= 1) i->moins = 1;
    else { fprintf(stderr, "Ligne illisible : %s", ligne); exit(1); }
    i->cond = 0;
    if (sscanf(reste, " if acc %c %lld", &i->cond, &i->y) != 2) i->cond = 0;
    n++;
}

long long executer(long long acc) {
    for (int k = 0; k < n; k++) {
        Instr *i = &P[k];
        if (i->cond == '<' && !(acc < i->y)) continue;
        if (i->cond == '>' && !(acc > i->y)) continue;
        acc = i->moins ? i->x - acc : acc + i->x;
    }
    return acc;
}

/* ---------- Partie 2 : remonter le programme à l'envers ----------
   On part de l'ensemble {cible} et on calcule, instruction par instruction en
   partant de la fin, l'ensemble des valeurs qui y mènent. Ces ensembles sont
   des unions d'intervalles [a, b] d'entiers. Pour une instruction
   « acc = g(acc) if cond », une valeur v de l'ensemble vient :
     - d'une valeur u avec cond(u) vrai et g(u) = v  → u = g⁻¹(v) ;
     - de v elle-même si cond(v) est faux (l'instruction n'a rien fait).
   g est une translation (acc + X) ou une symétrie (X - acc) : l'image
   réciproque d'un intervalle est encore un intervalle. */
typedef struct { long long a, b; } Inter;
#define MAXV 1000000
static Inter V[MAXV], T[MAXV];
static int nv;

int cmp(const void *p, const void *q) {
    long long x = ((const Inter *)p)->a, y = ((const Inter *)q)->a;
    return (x > y) - (x < y);
}

/* Ajoute à T l'intersection de [a, b] avec [lo, hi] */
void ajouter(int *nt, long long a, long long b, long long lo, long long hi) {
    if (a < lo) a = lo;
    if (b > hi) b = hi;
    if (a > b) return;
    if (*nt == MAXV) { fprintf(stderr, "Trop d'intervalles\n"); exit(1); }
    T[(*nt)++] = (Inter){a, b};
}

long long compter(long long cible) {
    const long long MIN = -(1LL << 62), MAX = 1LL << 62;
    nv = 1;
    V[0] = (Inter){cible, cible};
    for (int k = n - 1; k >= 0; k--) {
        Instr *i = &P[k];
        long long clo = MIN, chi = MAX; /* valeurs où la condition est vraie */
        if (i->cond == '<') chi = i->y - 1;
        if (i->cond == '>') clo = i->y + 1;
        int nt = 0;
        for (int j = 0; j < nv; j++) {
            long long a = V[j].a, b = V[j].b;
            /* antécédent par g, restreint à la zone où la condition est vraie */
            if (i->moins) ajouter(&nt, i->x - b, i->x - a, clo, chi);
            else ajouter(&nt, a - i->x, b - i->x, clo, chi);
            /* valeur inchangée, là où la condition est fausse */
            if (i->cond == '<') ajouter(&nt, a, b, i->y, MAX);
            if (i->cond == '>') ajouter(&nt, a, b, MIN, i->y);
        }
        /* tri et fusion des intervalles qui se touchent */
        qsort(T, nt, sizeof *T, cmp);
        nv = 0;
        for (int j = 0; j < nt; j++)
            if (nv && T[j].a <= V[nv - 1].b + 1) {
                if (T[j].b > V[nv - 1].b) V[nv - 1].b = T[j].b;
            } else V[nv++] = T[j];
    }
    long long total = 0;
    for (int j = 0; j < nv; j++) total += V[j].b - V[j].a + 1;
    return total;
}

int main(int argc, char *argv[]) {
    const char *ex[] = {"acc = acc + 48 if acc < 460", "acc = 1538 - acc",
                        "acc = 2109 - acc if acc > 1055", "acc = acc + 513",
                        "acc = acc + -8 if acc > 1554", "acc = 3937 - acc",
                        "acc = 4773 - acc if acc > 2385", "acc = acc + 1 if acc > 2380",
                        "acc = 4765 - acc if acc < 2382", "acc = acc + -1 if acc < 2384",
                        "acc = 4769 - acc if acc < 2385", "acc = acc + -359", NULL};
    for (int k = 0; ex[k]; k++) lire(ex[k]);
    printf("Exemple (attendu 3545) : %lld\n", executer(2026));
    printf("Exemple, partie 2 (attendu 40) : %lld", compter(2026));
    long long nok = 0; /* vérification directe sur l'exemple */
    for (long long x = -100000; x <= 100000; x++) nok += executer(x) == 2026;
    printf(" (force brute sur [-1e5, 1e5] : %lld)\n", nok);

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    n = 0;
    char ligne[256];
    while (fgets(ligne, sizeof ligne, f))
        if (ligne[0] == 'a') lire(ligne);
    fclose(f);
    printf("Partie 1 : %lld\n", executer(2026));
    long long p2 = compter(2026);
    printf("Partie 2 : %lld (%d intervalles)\n", p2, nv);
    /* vérification : chaque bout d'intervalle doit bien donner 2026 */
    int bons = 0;
    for (int j = 0; j < nv; j++) bons += executer(V[j].a) == 2026 && executer(V[j].b) == 2026;
    printf("Vérification : %d/%d intervalles corrects aux deux bouts\n", bons, nv);
    return 0;
}
