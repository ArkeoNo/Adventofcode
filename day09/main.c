#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Directions : un bit chacune. Une forme = l'ensemble de ses deux connexions. */
enum { N = 1, E = 2, S = 4, W = 8 };
static const int DR[16] = {[N] = -1, [S] = 1};
static const int DC[16] = {[E] = 1, [W] = -1};
static const int OPP[16] = {[N] = S, [S] = N, [E] = W, [W] = E};

#define NF 6
static const char NOM[NF] = {'|', '-', 'F', '7', 'L', 'J'};
static const int CON[NF] = {N | S, E | W, S | E, S | W, N | E, N | W};
static const long long COUT[NF] = {2, 3, 5, 7, 11, 13};
#define TOUTES ((1 << NF) - 1)

#define MAX 512
static char G[MAX][MAX + 2];
static int P[MAX][MAX]; /* formes encore possibles (bit f = forme NOM[f]) */
static int R, C;

/* La case (r, c) peut-elle avoir (veut = 1) ou ne pas avoir (veut = 0)
   une connexion dans la direction d ? Hors grille ou '#' : jamais de connexion. */
int possible(int r, int c, int d, int veut) {
    if (r < 0 || r >= R || c < 0 || c >= C || G[r][c] == '#') return !veut;
    for (int f = 0; f < NF; f++)
        if ((P[r][c] >> f & 1) && ((CON[f] & d) != 0) == veut) return 1;
    return 0;
}

/* Propagation : on retire d'une case toute forme qu'un voisin rend impossible,
   jusqu'à ce que plus rien ne change. Puis on additionne les cases résolues. */
long long resoudre(char **grille) {
    R = 0;
    for (; grille[R]; R++) strcpy(G[R], grille[R]);
    C = strlen(G[0]);
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            P[r][c] = 0;
            if (G[r][c] == '.') P[r][c] = TOUTES;
            for (int f = 0; f < NF; f++)
                if (G[r][c] == NOM[f]) P[r][c] = 1 << f;
        }

    for (int change = 1; change;) {
        change = 0;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++)
                for (int f = 0; f < NF; f++) {
                    if (!(P[r][c] >> f & 1)) continue;
                    for (int d = N; d <= W; d <<= 1)
                        if (!possible(r + DR[d], c + DC[d], OPP[d], (CON[f] & d) != 0)) {
                            P[r][c] &= ~(1 << f);
                            change = 1;
                            break;
                        }
                }
    }

    long long total = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (G[r][c] == '#') continue;
            if (P[r][c] == 0) fprintf(stderr, "Case (%d,%d) sans forme possible !\n", r, c);
            for (int f = 0; f < NF; f++)
                if (P[r][c] == 1 << f) total += COUT[f] * (1 + r + 1000LL * c);
        }
    return total;
}

/* ---------- Partie 2 : une seule boucle passant par toutes les traces ----------
   On raisonne sur les liaisons entre cases voisines : 0 inconnue, 1 présente,
   2 absente. H[r][c] relie (r,c) à (r,c+1), V[r][c] relie (r,c) à (r+1,c).
   Un union-find regroupe les cases reliées par des liaisons présentes : les
   morceaux de chemin déjà construits. */
#define MAXG 160
typedef struct {
    char H[MAXG][MAXG], V[MAXG][MAXG];
    int pere[MAXG * MAXG], taille[MAXG * MAXG];
} Etat;
static int total; /* nombre de cases trace (non '#') */

int trace(int r, int c) { return r >= 0 && r < R && c >= 0 && c < C && G[r][c] != '#'; }

/* Liaison partant de (r,c) dans la direction d (NULL : hors grille) */
char *liaison(Etat *e, int r, int c, int d) {
    switch (d) {
    case E: return c + 1 < C ? &e->H[r][c] : NULL;
    case W: return c > 0 ? &e->H[r][c - 1] : NULL;
    case S: return r + 1 < R ? &e->V[r][c] : NULL;
    default: return r > 0 ? &e->V[r - 1][c] : NULL;
    }
}
int etat_liaison(Etat *e, int r, int c, int d) {
    char *l = liaison(e, r, c, d);
    return l ? *l : 2;
}

int trouver(Etat *e, int x) {
    while (e->pere[x] != x) x = e->pere[x] = e->pere[e->pere[x]];
    return x;
}

/* Fixe une liaison. Renvoie 1 si changement, 0 si déjà ainsi, -1 si contradiction. */
int fixer(Etat *e, int r, int c, int d, int v) {
    char *l = liaison(e, r, c, d);
    if (!l) return v == 2 ? 0 : -1;
    if (*l == v) return 0;
    if (*l != 0) return -1;
    *l = v;
    if (v == 1) {
        int a = trouver(e, r * C + c), b = trouver(e, (r + DR[d]) * C + c + DC[d]);
        if (a == b) return e->taille[a] == total ? 1 : -1; /* boucle fermée trop tôt */
        if (e->taille[a] < e->taille[b]) { int t = a; a = b; b = t; }
        e->pere[b] = a;
        e->taille[a] += e->taille[b];
    }
    return 1;
}

/* Applique les règles jusqu'à ce que plus rien ne change :
   - une case a exactement 2 liaisons présentes ;
   - une liaison entre deux cases du même morceau fermerait une boucle trop
     petite : elle est absente. Renvoie -1 en cas de contradiction. */
int propager(Etat *e) {
    for (int change = 1; change;) {
        change = 0;
        for (int r = 0; r < R; r++)
            for (int c = 0; c < C; c++) {
                if (!trace(r, c)) continue;
                int on = 0, inc = 0;
                for (int d = N; d <= W; d <<= 1) {
                    int s = etat_liaison(e, r, c, d);
                    on += s == 1;
                    inc += s == 0;
                }
                if (on > 2 || on + inc < 2) return -1;
                if (inc && (on == 2 || on + inc == 2))
                    for (int d = N; d <= W; d <<= 1)
                        if (etat_liaison(e, r, c, d) == 0) {
                            if (fixer(e, r, c, d, on == 2 ? 2 : 1) < 0) return -1;
                            change = 1;
                        }
                for (int d = E; d <= S; d <<= 1) /* chaque liaison vue une fois */
                    if (etat_liaison(e, r, c, d) == 0 &&
                        trouver(e, r * C + c) == trouver(e, (r + DR[d]) * C + c + DC[d]) &&
                        e->taille[trouver(e, r * C + c)] < total) {
                        if (fixer(e, r, c, d, 2) < 0) return -1;
                        change = 1;
                    }
            }
    }
    return 0;
}

static long hypotheses;

/* Propagation, puis hypothèse sur une liaison si on est bloqué. */
int chercher(Etat *e, Etat *sol) {
    if (propager(e) < 0) return 0;
    /* liaison à deviner : de préférence au bout d'un morceau (case avec 1
       liaison) qui a le moins de choix */
    int br = -1, bc = 0, bscore = 99;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (!trace(r, c)) continue;
            int on = 0, inc = 0;
            for (int d = N; d <= W; d <<= 1) {
                int s = etat_liaison(e, r, c, d);
                on += s == 1;
                inc += s == 0;
            }
            if (!inc) continue;
            int score = (on == 1 ? 0 : 10) + inc;
            if (score < bscore) { bscore = score; br = r; bc = c; }
        }
    if (br < 0) { *sol = *e; return 1; } /* tout est fixé : solution */
    int d = N;
    while (etat_liaison(e, br, bc, d) != 0) d <<= 1;
    hypotheses++;
    Etat *copie = malloc(sizeof *copie);
    for (int v = 1; v <= 2; v++) {
        *copie = *e;
        if (fixer(copie, br, bc, d, v) >= 0 && chercher(copie, sol)) { free(copie); return 1; }
    }
    free(copie);
    return 0;
}

long long reparer(char **grille) {
    R = 0;
    for (; grille[R]; R++) strcpy(G[R], grille[R]);
    C = strlen(G[0]);
    Etat *e = calloc(1, sizeof *e), *sol = malloc(sizeof *sol);
    total = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            e->pere[r * C + c] = r * C + c;
            e->taille[r * C + c] = 1;
            total += trace(r, c);
            if (c + 1 < C && !(trace(r, c) && trace(r, c + 1))) e->H[r][c] = 2;
            if (r + 1 < R && !(trace(r, c) && trace(r + 1, c))) e->V[r][c] = 2;
        }
    /* traces intactes : leurs liaisons sont connues */
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++)
            for (int f = 0; f < NF; f++)
                if (G[r][c] == NOM[f])
                    for (int d = N; d <= W; d <<= 1)
                        if (fixer(e, r, c, d, CON[f] & d ? 1 : 2) < 0) {
                            fprintf(stderr, "Trace (%d,%d) incohérente\n", r, c);
                            return -1;
                        }
    hypotheses = 0;
    if (!chercher(e, sol)) { fprintf(stderr, "Pas de solution\n"); return -1; }

    long long res = 0;
    for (int r = 0; r < R; r++)
        for (int c = 0; c < C; c++) {
            if (!trace(r, c)) continue;
            int m = 0;
            for (int d = N; d <= W; d <<= 1)
                if (etat_liaison(sol, r, c, d) == 1) m |= d;
            for (int f = 0; f < NF; f++)
                if (CON[f] == m) res += COUT[f] * (1 + r + 1000LL * c);
        }
    free(e);
    free(sol);
    return res;
}

int main(int argc, char *argv[]) {
    char *ex1[] = {"...#..", "......", "F...F.", "L..7..", "......", "...#..", NULL};
    char *ex2[] = {"F-7", "|#|", "L-J", NULL};
    char *ex3[] = {"..........", ".|.F..|...", "..|....-..", "...L.F-..J", "L...#...-.",
                   ".....-...|", "..7#L..|..", "|.........", "..||..-.-.", "..........", NULL};
    printf("Exemple 1 (attendu 290521) : %lld\n", resoudre(ex1));
    printf("Exemple 2 (attendu 50104) : %lld\n", resoudre(ex2));
    printf("Exemple 3 (attendu 1853455) : %lld\n", resoudre(ex3));
    printf("Exemple 1, partie 2 (attendu 662985) : %lld\n", reparer(ex1));
    printf("Exemple 3, partie 2 (attendu 2663193) : %lld\n", reparer(ex3));

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    static char buf[MAX][MAX + 2];
    static char *lignes[MAX + 1];
    int n = 0;
    while (n < MAX && fgets(buf[n], sizeof buf[n], f)) {
        buf[n][strcspn(buf[n], "\r\n")] = '\0';
        if (buf[n][0]) { lignes[n] = buf[n]; n++; }
    }
    fclose(f);
    lignes[n] = NULL;
    printf("Partie 1 : %lld\n", resoudre(lignes));
    long long p2 = reparer(lignes);
    printf("Partie 2 : %lld (%ld hypothèses)\n", p2, hypotheses);
    return 0;
}
