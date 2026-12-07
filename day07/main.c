#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAXL 4096

enum { AT, FROM, BETWEEN };
typedef struct {
    char nom[16];
    int type;
    long long x, y;    /* AT : position ; FROM : décalage */
    int a, b;          /* indices des lieux dont on dépend */
    int etat;          /* 0 = non calculé, 1 = en cours, 2 = calculé */
    long long px, py;  /* position calculée */
} Lieu;

Lieu L[MAXL];
int nl;

/* Partie 2 : toutes les instructions, y compris les redéfinitions d'un même nom */
typedef struct { int type, z, a, b; long long x, y; } Contrainte;
Contrainte C[MAXL];
int nc;

/* Indice d'un lieu d'après son nom (créé s'il n'existe pas encore) */
int idx(const char *nom) {
    for (int i = 0; i < nl; i++)
        if (!strcmp(L[i].nom, nom)) return i;
    strcpy(L[nl].nom, nom);
    L[nl].type = -1;
    L[nl].etat = 0;
    return nl++;
}

void charger(const char *s) {
    nl = nc = 0;
    char ligne[256];
    while (*s) {
        int n = strcspn(s, "\n");
        if (n >= (int)sizeof ligne) n = sizeof ligne - 1;
        memcpy(ligne, s, n);
        ligne[n] = '\0';
        s += n;
        if (*s) s++;
        char x[16], y[16];
        long long u, v;
        if (sscanf(ligne, "%15s is at %lld,%lld", x, &u, &v) == 3) {
            int i = idx(x);
            L[i].type = AT; L[i].x = u; L[i].y = v;
            C[nc++] = (Contrainte){AT, i, -1, -1, u, v};
        } else if (sscanf(ligne, "%15s is %lld,%lld from %15s", x, &u, &v, y) == 4) {
            int i = idx(x), j = idx(y);
            L[i].type = FROM; L[i].x = u; L[i].y = v; L[i].a = j;
            C[nc++] = (Contrainte){FROM, i, j, -1, u, v};
        } else if (sscanf(ligne, "%15s is between %15s and %15s", x, y, ligne) == 3) {
            int i = idx(x), j = idx(y), k = idx(ligne);
            L[i].type = BETWEEN; L[i].a = j; L[i].b = k;
            C[nc++] = (Contrainte){BETWEEN, i, j, k, 0, 0};
        }
    }
}

/* Position d'un lieu : récursion + mémoïsation */
void pos(int i) {
    Lieu *l = &L[i];
    if (l->etat == 2) return;
    if (l->etat == 1) { fprintf(stderr, "Cycle sur %s\n", l->nom); exit(1); }
    l->etat = 1;
    switch (l->type) {
    case AT: l->px = l->x; l->py = l->y; break;
    case FROM:
        pos(l->a);
        l->px = L[l->a].px + l->x;
        l->py = L[l->a].py + l->y;
        break;
    case BETWEEN: {
        pos(l->a);
        pos(l->b);
        long long sx = L[l->a].px + L[l->b].px, sy = L[l->a].py + L[l->b].py;
        if (sx % 2 || sy % 2)
            fprintf(stderr, "Attention : milieu non entier pour %s\n", l->nom);
        l->px = sx / 2;
        l->py = sy / 2;
        break;
    }
    default: fprintf(stderr, "Lieu %s jamais défini\n", l->nom); exit(1);
    }
    l->etat = 2;
}

void pelle(void) {
    int i = idx("SHOVEL");
    pos(i);
    int utiles = 0;
    for (int k = 0; k < nl; k++) utiles += L[k].etat == 2;
    printf("SHOVEL en %lld,%lld (%d lieux calculés sur %d)\n", L[i].px, L[i].py, utiles, nl);
}

/* Partie 2 : chaque instruction est une équation linéaire (une en x, une en y) :
     at       Z = (x, y)
     from     Z - A = (dx, dy)
     between  2Z - A - B = 0
   On résout tout le système par élimination de Gauss-Jordan. Un lieu est
   déterminé si sa ligne pivot ne contient plus aucune variable libre. */
#define EPS 1e-9
static double M[MAXL][MAXL + 2]; /* colonnes : lieux, puis second membre x, y */

int resoudre(const char *nom, double *rx, double *ry) {
    int n = nl, nr = nc;
    for (int r = 0; r < nr; r++) {
        memset(M[r], 0, (n + 2) * sizeof(double));
        Contrainte *c = &C[r];
        M[r][c->z] += c->type == BETWEEN ? 2 : 1;
        if (c->type == FROM) M[r][c->a] -= 1;
        if (c->type == BETWEEN) { M[r][c->a] -= 1; M[r][c->b] -= 1; }
        M[r][n] = c->x;
        M[r][n + 1] = c->y;
    }
    static int pivcol[MAXL]; /* pivcol[r] = colonne pivot de la ligne r */
    static char estpivot[MAXL];
    memset(estpivot, 0, n);
    int rang = 0;
    for (int col = 0; col < n && rang < nr; col++) {
        int best = rang; /* pivot partiel : plus grand coefficient */
        for (int r = rang + 1; r < nr; r++)
            if (fabs(M[r][col]) > fabs(M[best][col])) best = r;
        if (fabs(M[best][col]) < EPS) continue;
        if (best != rang)
            for (int k = 0; k < n + 2; k++) { double t = M[best][k]; M[best][k] = M[rang][k]; M[rang][k] = t; }
        double p = M[rang][col];
        for (int k = col; k < n + 2; k++) M[rang][k] /= p;
        for (int r = 0; r < nr; r++) {
            if (r == rang || fabs(M[r][col]) < EPS) continue;
            double f = M[r][col];
            for (int k = col; k < n + 2; k++) M[r][k] -= f * M[rang][k];
        }
        pivcol[rang] = col;
        estpivot[col] = 1;
        rang++;
    }
    /* lignes nulles restantes : second membre nul, sinon instructions contradictoires */
    for (int r = rang; r < nr; r++)
        if (fabs(M[r][n]) > 1e-6 || fabs(M[r][n + 1]) > 1e-6)
            fprintf(stderr, "Instructions contradictoires !\n");
    int determines = 0, res = 0, cible = -1;
    for (int i = 0; i < nl; i++)
        if (!strcmp(L[i].nom, nom)) cible = i;
    for (int r = 0; r < rang; r++) {
        int libre = 0;
        for (int k = 0; k < n && !libre; k++)
            if (!estpivot[k] && fabs(M[r][k]) > EPS) libre = 1;
        if (libre) continue;
        determines++;
        if (pivcol[r] == cible) { *rx = M[r][n]; *ry = M[r][n + 1]; res = 1; }
    }
    printf("(%d équations, %d lieux, rang %d, %d lieux déterminés)\n", nr, n, rang, determines);
    return res;
}

int main(int argc, char *argv[]) {
    printf("Exemple (attendu 10185,13797) : ");
    charger("A is at 10606,13707\nB is +17,-161 from A\nC is -91,+60 from D\n"
            "E is at 10379,13888\nG is +0,-0 from H\nSHOVEL is between F and C\n"
            "F is at 9960,13817\nD is between E and B\n");
    pelle();

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    static char buf[1 << 20];
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    buf[n] = '\0';
    fclose(f);
    printf("\nPartie 1 : ");
    charger(buf);
    pelle();

    double x, y;
    printf("Partie 2 ");
    if (resoudre("SHOVEL", &x, &y))
        printf("  vérification : SHOVEL en %.0f,%.0f\n", x, y);
    if (resoudre("X", &x, &y)) {
        if (fabs(x - llround(x)) > 1e-6 || fabs(y - llround(y)) > 1e-6)
            fprintf(stderr, "Attention : position non entière %f,%f\n", x, y);
        printf("  X en %lld,%lld\n", llround(x), llround(y));
    } else
        printf("  X n'est pas déterminé par les instructions\n");
    return 0;
}
