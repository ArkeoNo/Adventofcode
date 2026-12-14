#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

/* Salles : un nom d'un caractère, un gabarit récursif k×k (noms de salles) et
   un plan k×k (# et .) avec une porte sur chacun des 4 côtés. */
#define MAXK 32
#define MAXS 128
static int k, ns;
static char nom[MAXS];
static int id[256];
static int gab[MAXS][MAXK][MAXK]; /* gabarit récursif : indices de salles */
static char plan[MAXS][MAXK][MAXK + 2];

/* Portes : 0 = N, 1 = E, 2 = S, 3 = W. porte[s][d] = position le long du côté.
   intra[s][a][b] = pas entre les portes a et b sans sortir de la salle (-1 si
   impossible). */
enum { NO, EST, SUD, OUEST };
static int porte[MAXS][4];
static int intra[MAXS][4][4];

void lire(const char *fichier) {
    FILE *f = fopen(fichier, "r");
    if (!f) { perror(fichier); exit(1); }
    char l[256];
    memset(id, -1, sizeof id);
    char lignes[2 * MAXK][MAXK + 2];
    int nl = -1; /* -1 : pas dans une salle */
    for (int fin = 0; !fin;) {
        fin = !fgets(l, sizeof l, f);
        if (!fin) l[strcspn(l, "\r\n")] = '\0';
        if (fin || !strncmp(l, "Room", 4)) {
            if (nl > 0) { /* termine la salle précédente */
                k = nl / 2;
                for (int i = 0; i < k; i++) strcpy(plan[ns - 1][i], lignes[k + i]);
                for (int i = 0; i < k; i++)
                    for (int j = 0; j < k; j++) gab[ns - 1][i][j] = lignes[i][j]; /* noms, résolus plus tard */
            }
            if (!fin) {
                nom[ns] = l[6];
                id[(unsigned char)l[6]] = ns++;
                nl = 0;
            }
        } else if (l[0] && nl >= 0) strcpy(lignes[nl++], l);
    }
    fclose(f);
    for (int s = 0; s < ns; s++)
        for (int i = 0; i < k; i++)
            for (int j = 0; j < k; j++) {
                int n = id[gab[s][i][j]];
                if (n < 0) { fprintf(stderr, "Salle inconnue '%c'\n", gab[s][i][j]); exit(1); }
                gab[s][i][j] = n;
            }
}

/* Position (ligne, colonne) dans la salle de la porte d */
void case_porte(int s, int d, int *r, int *c) {
    int p = porte[s][d];
    *r = d == NO ? 0 : d == SUD ? k - 1 : p;
    *c = d == OUEST ? 0 : d == EST ? k - 1 : p;
}

void preparer_salles(void) {
    for (int s = 0; s < ns; s++) {
        for (int d = 0; d < 4; d++) {
            porte[s][d] = -1;
            for (int p = 1; p < k - 1; p++) {
                char ch = d == NO ? plan[s][0][p] : d == SUD ? plan[s][k - 1][p]
                        : d == OUEST ? plan[s][p][0] : plan[s][p][k - 1];
                if (ch == '.') {
                    if (porte[s][d] >= 0) { fprintf(stderr, "Salle %c : 2 portes côté %d\n", nom[s], d); exit(1); }
                    porte[s][d] = p;
                }
            }
            if (porte[s][d] < 0) { fprintf(stderr, "Salle %c : pas de porte côté %d\n", nom[s], d); exit(1); }
        }
        /* BFS dans la salle depuis chaque porte */
        for (int a = 0; a < 4; a++) {
            int dist[MAXK][MAXK], q[MAXK * MAXK], t = 0, n = 0, r0, c0;
            memset(dist, -1, sizeof dist);
            case_porte(s, a, &r0, &c0);
            dist[r0][c0] = 0;
            q[n++] = r0 * k + c0;
            while (t < n) {
                int r = q[t] / k, c = q[t] % k;
                t++;
                static const int DR[4] = {-1, 0, 1, 0}, DC[4] = {0, 1, 0, -1};
                for (int d = 0; d < 4; d++) {
                    int nr = r + DR[d], nc = c + DC[d];
                    if (nr >= 0 && nr < k && nc >= 0 && nc < k && plan[s][nr][nc] == '.' && dist[nr][nc] < 0) {
                        dist[nr][nc] = dist[r][c] + 1;
                        q[n++] = nr * k + nc;
                    }
                }
            }
            for (int b = 0; b < 4; b++) {
                int r, c;
                case_porte(s, b, &r, &c);
                intra[s][a][b] = dist[r][c];
            }
        }
    }
}

/* ---------- Méthode directe : Dijkstra sur les portes, carte implicite ----------
   Après E expansions, la carte compte k^(E+1) salles de côté. Le type de la
   salle (R, C) se retrouve en descendant les gabarits depuis T. */
static int E, racine;
static long long cote; /* salles par côté */
static long long puiss[32];

int salle(long long R, long long C) {
    int s = racine;
    for (int l = E; l >= 0; l--) s = gab[s][(R / puiss[l]) % k][(C / puiss[l]) % k];
    return s;
}

/* Table de hachage : clé = (R * cote + C) * 4 + porte -> distance */
static uint64_t *cle;
static uint32_t *val;
static size_t capa, taille;
#define VIDE UINT64_MAX
uint64_t h64(uint64_t x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
    return x ^ (x >> 33);
}
void grandir(void);
uint32_t *place(uint64_t x) {
    if (2 * (taille + 1) > capa) grandir();
    size_t i = h64(x) & (capa - 1);
    while (cle[i] != VIDE && cle[i] != x) i = (i + 1) & (capa - 1);
    if (cle[i] == VIDE) { cle[i] = x; val[i] = UINT32_MAX; taille++; }
    return &val[i];
}
void grandir(void) {
    uint64_t *oc = cle;
    uint32_t *ov = val;
    size_t on = capa;
    capa = capa ? 2 * capa : 1 << 20;
    cle = malloc(capa * sizeof *cle);
    val = malloc(capa * sizeof *val);
    memset(cle, 0xff, capa * sizeof *cle);
    taille = 0;
    for (size_t i = 0; i < on; i++)
        if (oc[i] != VIDE) *place(oc[i]) = ov[i];
    free(oc);
    free(ov);
}

/* File de priorité en seaux circulaires (poids des arêtes < NB) */
#define NB 1024
typedef struct { uint64_t *x; size_t n, cap; } Seau;
static Seau seau[NB];
void pousser(uint32_t d, uint64_t x) {
    Seau *s = &seau[d % NB];
    if (s->n == s->cap) s->x = realloc(s->x, (s->cap = s->cap ? 2 * s->cap : 256) * sizeof *s->x);
    s->x[s->n++] = x;
}
void relacher(uint64_t x, uint32_t d) {
    uint32_t *v = place(x);
    if (d < *v) { *v = d; pousser(d, x); }
}

long long direct(int expansions) {
    E = expansions;
    puiss[0] = 1;
    for (int l = 1; l <= E + 1; l++) puiss[l] = puiss[l - 1] * k;
    cote = puiss[E + 1];
    free(cle); free(val); cle = NULL; val = NULL; capa = taille = 0;
    grandir();
    for (int i = 0; i < NB; i++) seau[i].n = 0;
    /* départ : portes Ouest des salles de la première colonne */
    size_t en_file = 0;
    for (long long R = 0; R < cote; R++) {
        relacher((uint64_t)(R * cote) * 4 + OUEST, 0);
        en_file++;
    }
    for (uint32_t d = 0; en_file; d++) {
        Seau *s = &seau[d % NB];
        for (size_t j = 0; j < s->n; j++) {
            uint64_t x = s->x[j];
            en_file--;
            if (*place(x) != d) continue;
            int p = x % 4;
            long long R = (x / 4) / cote, C = (x / 4) % cote;
            int t = salle(R, C);
            if (p == EST && C == cote - 1) { s->n = 0; return d; }
            /* traverser la salle */
            for (int b = 0; b < 4; b++)
                if (b != p && intra[t][p][b] > 0) { relacher((x & ~3ULL) | b, d + intra[t][p][b]); en_file++; }
            /* passer dans la salle voisine (1 pas si les portes sont en face) */
            long long R2 = R + (p == SUD) - (p == NO), C2 = C + (p == EST) - (p == OUEST);
            if (R2 < 0 || R2 >= cote || C2 < 0 || C2 >= cote) continue;
            int q = (p + 2) % 4;
            if (porte[salle(R2, C2)][q] != porte[t][p]) continue;
            relacher((uint64_t)(R2 * cote + C2) * 4 + q, d + 1);
            en_file++;
        }
        s->n = 0;
    }
    return -1;
}

/* ---------- Méthode récursive : un bloc se comporte comme une salle ----------
   Un bloc de niveau 0 est une salle (plan). Un bloc de niveau L du type X est
   la grille k×k des blocs de niveau L-1 donnée par le gabarit de X.
   Observation sur l'input : le long de chaque côté d'un gabarit, seule la
   salle du milieu a une porte utile vers l'extérieur ; les autres portes de
   bord sont des culs-de-sac. Un bloc a donc, comme une salle, une seule
   ouverture utile par côté (au milieu), et se résume par la matrice 4×4 des
   distances entre ses 4 portes. On calcule ces matrices niveau par niveau.
   La propriété est vérifiée à chaque niveau (sinon le résumé serait faux). */
#define INFL (1LL << 60)
static long long Dm[2][MAXS][4][4]; /* niveau courant / précédent */

/* Graphe d'un bloc : k×k enfants × 4 portes. Nœud = (i*k + j)*4 + porte. */
static int nn;
static long long dn[MAXK * MAXK * 4];
static char fait[MAXK * MAXK * 4];

/* Dijkstra (tableau simple : 1444 nœuds au plus) dans le bloc X, depuis src.
   prec = matrices des enfants. */
void dijkstra_bloc(int X, int src, long long (*prec)[4][4]) {
    for (int v = 0; v < nn; v++) { dn[v] = INFL; fait[v] = 0; }
    dn[src] = 0;
    for (;;) {
        int u = -1;
        for (int v = 0; v < nn; v++)
            if (!fait[v] && dn[v] < INFL && (u < 0 || dn[v] < dn[u])) u = v;
        if (u < 0) break;
        fait[u] = 1;
        int c = u / 4, p = u % 4, i = c / k, j = c % k, t = gab[X][i][j];
        for (int b = 0; b < 4; b++) /* traverser l'enfant */
            if (b != p && prec[t][p][b] < INFL && dn[u] + prec[t][p][b] < dn[c * 4 + b])
                dn[c * 4 + b] = dn[u] + prec[t][p][b];
        int i2 = i + (p == SUD) - (p == NO), j2 = j + (p == EST) - (p == OUEST);
        if (i2 < 0 || i2 >= k || j2 < 0 || j2 >= k) continue;
        int v = (i2 * k + j2) * 4 + (p + 2) % 4; /* porte d'en face, 1 pas */
        if (dn[u] + 1 < dn[v]) dn[v] = dn[u] + 1;
    }
}

/* Porte de bord de l'enfant numéro m le long du côté d (nœud du graphe) */
int noeud_bord(int d, int m) {
    int i = d == NO ? 0 : d == SUD ? k - 1 : m;
    int j = d == OUEST ? 0 : d == EST ? k - 1 : m;
    return (i * k + j) * 4 + d;
}

long long recursif(int niveaux, int verifier) {
    /* niveau 0 : les salles elles-mêmes */
    for (int s = 0; s < ns; s++)
        for (int a = 0; a < 4; a++)
            for (int b = 0; b < 4; b++)
                Dm[0][s][a][b] = a == b ? 0 : intra[s][a][b] < 0 ? INFL : intra[s][a][b];
    for (int s = 0; s < ns; s++)
        if (porte[s][NO] != k / 2 || porte[s][EST] != k / 2 || porte[s][SUD] != k / 2 || porte[s][OUEST] != k / 2) {
            fprintf(stderr, "Salle %c : portes pas au milieu\n", nom[s]);
            exit(1);
        }
    nn = k * k * 4;
    int mil = k / 2, problemes = 0;
    for (int L = 1; L <= niveaux; L++) {
        long long (*prec)[4][4] = Dm[(L - 1) & 1], (*cur)[4][4] = Dm[L & 1];
        for (int X = 0; X < ns; X++) {
            for (int a = 0; a < 4; a++) {
                dijkstra_bloc(X, noeud_bord(a, mil), prec);
                for (int b = 0; b < 4; b++) cur[X][a][b] = dn[noeud_bord(b, mil)];
            }
            if (!verifier) continue;
            /* Vérification : depuis une porte de bord qui n'est pas au milieu, on
               ne doit atteindre aucune autre porte de bord du bloc. */
            for (int d = 0; d < 4; d++)
                for (int m = 0; m < k; m++) {
                    if (m == mil) continue;
                    dijkstra_bloc(X, noeud_bord(d, m), prec);
                    for (int d2 = 0; d2 < 4; d2++)
                        for (int m2 = 0; m2 < k; m2++)
                            if ((d2 != d || m2 != m) && dn[noeud_bord(d2, m2)] < INFL) {
                                if (problemes++ < 5)
                                    fprintf(stderr, "Niveau %d, bloc %c : bord %d/%d relié à %d/%d\n",
                                            L, nom[X], d, m, d2, m2);
                            }
                }
        }
    }
    if (problemes) fprintf(stderr, "ATTENTION : %d portes de bord utiles hors du milieu\n", problemes);
    return Dm[niveaux & 1][racine][OUEST][EST];
}

int main(int argc, char *argv[]) {
    if (argc < 2) { fprintf(stderr, "Usage : %s fichier [--direct N]\n", argv[0]); return 1; }
    lire(argv[1]);
    preparer_salles();
    racine = id['T'];
    if (argc > 3 && !strcmp(argv[2], "--direct")) { /* comparaison avec la méthode directe */
        for (int e = 0; e <= atoi(argv[3]); e++) {
            long long a = direct(e), b = recursif(e + 1, 1);
            printf("%d expansions : direct %lld, récursif %lld (%zu portes visitées)\n", e, a, b, taille);
            fflush(stdout);
        }
        return 0;
    }
    /* T déployée récursivement, 8 expansions, puis plans : bloc de niveau 9 */
    printf("Partie 1 : %lld\n", recursif(9, 1));
    return 0;
}
