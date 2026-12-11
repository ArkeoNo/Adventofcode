#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAXG 256
#define MAXR 32 /* robots / abris par région */
#define INF 1000000000

static char G[MAXG][MAXG + 2];
static int H, W;
static const int DR[4] = {-1, 1, 0, 0}, DC[4] = {0, 0, -1, 1};

int libre(int r, int c) { return r >= 0 && r < H && c >= 0 && c < W && G[r][c] != '#'; }

/* ---------- Partie 1 : chaque robot se déplace seul ----------
   Les robots bougent un par un : on peut toujours les envoyer l'un après
   l'autre, donc le coût est la somme des distances. Il reste à choisir quel
   robot va dans quel abri : c'est un problème d'affectation (algorithme
   hongrois) sur la matrice des distances (parcours en largeur depuis chaque robot). */
static int dist[MAXG][MAXG];

void bfs(int r0, int c0) {
    static int q[MAXG * MAXG];
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++) dist[r][c] = INF;
    int t = 0, n = 0;
    dist[r0][c0] = 0;
    q[n++] = r0 * W + c0;
    while (t < n) {
        int r = q[t] / W, c = q[t] % W;
        t++;
        for (int d = 0; d < 4; d++) {
            int nr = r + DR[d], nc = c + DC[d];
            if (libre(nr, nc) && dist[nr][nc] == INF) {
                dist[nr][nc] = dist[r][c] + 1;
                q[n++] = nr * W + nc;
            }
        }
    }
}

/* Algorithme hongrois : n lignes (robots) <= m colonnes (abris), cout[1..n][1..m].
   Renvoie le coût minimal en affectant chaque robot à un abri différent. */
long long hongrois(int n, int m, long long cout[MAXR + 1][MAXR + 1]) {
    long long u[MAXR + 1] = {0}, v[MAXR + 1] = {0}, minv[MAXR + 1];
    int p[MAXR + 1] = {0}, way[MAXR + 1] = {0};
    char vu[MAXR + 1];
    for (int i = 1; i <= n; i++) {
        p[0] = i;
        int j0 = 0;
        for (int j = 0; j <= m; j++) { minv[j] = (long long)INF * INF; vu[j] = 0; }
        do {
            vu[j0] = 1;
            int i0 = p[j0], j1 = 0;
            long long delta = (long long)INF * INF;
            for (int j = 1; j <= m; j++)
                if (!vu[j]) {
                    long long cur = cout[i0][j] - u[i0] - v[j];
                    if (cur < minv[j]) { minv[j] = cur; way[j] = j0; }
                    if (minv[j] < delta) { delta = minv[j]; j1 = j; }
                }
            for (int j = 0; j <= m; j++)
                if (vu[j]) { u[p[j]] += delta; v[j] -= delta; }
                else minv[j] -= delta;
            j0 = j1;
        } while (p[j0] != 0);
        do { int j1 = way[j0]; p[j0] = p[j1]; j0 = j1; } while (j0);
    }
    long long total = 0;
    for (int j = 1; j <= m; j++)
        if (p[j]) total += cout[p[j]][j];
    return total;
}

static int nrob, nabri, robot[MAXR], abri[MAXR]; /* positions r*W+c */

long long partie1(void) {
    static long long cout[MAXR + 1][MAXR + 1];
    for (int i = 0; i < nrob; i++) {
        bfs(robot[i] / W, robot[i] % W);
        for (int j = 0; j < nabri; j++) cout[i + 1][j + 1] = dist[abri[j] / W][abri[j] % W];
    }
    return hongrois(nrob, nabri, cout);
}

/* ---------- Partie 2 : mode diffusion ----------
   Tous les robots reçoivent le même ordre. L'état est le vecteur des positions
   de tous les robots ; on fait un parcours en largeur sur ces états jusqu'au
   premier où tous les robots sont sur un abri.
   Un état est codé sur 64 bits. Un robot ne quitte jamais sa zone (composante
   connexe de cases libres) : sa position est codée par son numéro DANS sa
   zone, sur juste assez de bits. Ex. 12 robots dans des zones de 17 cases :
   12 × 5 = 60 bits, alors qu'un numéro sur toute la région en prendrait 8. */
static int num[MAXG][MAXG], ncases;
static int caseR[MAXG * MAXG], caseC[MAXG * MAXG];
static int zone[MAXG * MAXG], rang[MAXG * MAXG]; /* zone d'une case, rang dans la zone */
static int *casesZone[MAXG * MAXG], tailleZone[MAXG * MAXG], nzones;
static int bitsRobot[MAXR], zoneRobot[MAXR];

/* Table de hachage (adressage ouvert) des états déjà vus. Pour A*, on garde
   aussi avec chaque état le meilleur nombre d'ordres trouvé pour l'atteindre. */
static uint64_t *table;
static uint16_t *gval;
static size_t capa, taille;
#define VIDE UINT64_MAX
#define GINF UINT16_MAX

uint64_t hash64(uint64_t x) {
    x ^= x >> 33; x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33; x *= 0xc4ceb9fe1a85ec53ULL;
    return x ^ (x >> 33);
}
void agrandir(void);
/* Case de l'état k dans la table (créée avec g = GINF si l'état est nouveau) */
size_t place(uint64_t k) {
    if (2 * (taille + 1) > capa) agrandir();
    size_t i = hash64(k) & (capa - 1);
    while (table[i] != VIDE) {
        if (table[i] == k) return i;
        i = (i + 1) & (capa - 1);
    }
    table[i] = k;
    gval[i] = GINF;
    taille++;
    return i;
}
int inserer(uint64_t k) { /* 1 si nouveau */
    size_t avant = taille;
    gval[place(k)] = 0;
    return taille > avant;
}
void agrandir(void) {
    uint64_t *old = table;
    uint16_t *oldg = gval;
    size_t oldc = capa;
    capa = capa ? capa * 2 : 1 << 16;
    table = malloc(capa * sizeof *table);
    gval = malloc(capa * sizeof *gval);
    memset(table, 0xff, capa * sizeof *table);
    taille = 0;
    for (size_t i = 0; i < oldc; i++)
        if (old[i] != VIDE) gval[place(old[i])] = oldg[i];
    free(old);
    free(oldg);
}

uint64_t coder(const int *pos) {
    uint64_t k = 0;
    for (int i = 0; i < nrob; i++) k = k << bitsRobot[i] | rang[pos[i]];
    return k;
}
void decoder(uint64_t k, int *pos) {
    for (int i = nrob - 1; i >= 0; i--) {
        pos[i] = casesZone[zoneRobot[i]][k & ((1ULL << bitsRobot[i]) - 1)];
        k >>= bitsRobot[i];
    }
}

/* Découpe les cases libres en zones (parcours en largeur) et numérote chaque
   case dans sa zone. */
void zones(void) {
    static int vu[MAXG * MAXG];
    for (int i = 0; i < nzones; i++) free(casesZone[i]);
    nzones = 0;
    memset(vu, 0, ncases * sizeof *vu);
    for (int s = 0; s < ncases; s++) {
        if (vu[s]) continue;
        int *q = malloc(ncases * sizeof *q), t = 0, n = 0;
        q[n++] = s;
        vu[s] = 1;
        while (t < n) {
            int x = q[t++];
            zone[x] = nzones;
            rang[x] = t - 1;
            for (int d = 0; d < 4; d++) {
                int r = caseR[x] + DR[d], c = caseC[x] + DC[d];
                if (libre(r, c) && !vu[num[r][c]]) { vu[num[r][c]] = 1; q[n++] = num[r][c]; }
            }
        }
        casesZone[nzones] = q; /* q[rang] = case */
        tailleZone[nzones++] = n;
    }
}

/* Applique un ordre à tous les robots. Un robot ne bouge pas s'il va dans un
   cristal, sur un robot qui ne bouge pas, ou sur la même case qu'un autre. */
void bouger(const int *pos, int d, int *res) {
    int cible[MAXR], bloque[MAXR];
    for (int i = 0; i < nrob; i++) {
        int r = caseR[pos[i]] + DR[d], c = caseC[pos[i]] + DC[d];
        bloque[i] = !libre(r, c);
        cible[i] = bloque[i] ? pos[i] : num[r][c];
    }
    for (int change = 1; change;) {
        change = 0;
        for (int i = 0; i < nrob; i++) {
            if (bloque[i]) continue;
            for (int j = 0; j < nrob; j++)
                if (j != i && (bloque[j] ? cible[i] == pos[j] : cible[i] == cible[j])) {
                    bloque[i] = change = 1;
                    cible[i] = pos[i];
                    break;
                }
        }
    }
    memcpy(res, cible, nrob * sizeof *res);
}

int tous_abrites(const int *pos) {
    for (int i = 0; i < nrob; i++)
        if (G[caseR[pos[i]]][caseC[pos[i]]] != 'S') return 0;
    return 1;
}

/* Prépare les cases (numéros, zones) et l'état de départ. */
void preparer(int *pos) {
    ncases = 0;
    for (int r = 0; r < H; r++)
        for (int c = 0; c < W; c++)
            if (G[r][c] != '#') { num[r][c] = ncases; caseR[ncases] = r; caseC[ncases] = c; ncases++; }
    zones();
    int total_bits = 0;
    for (int i = 0; i < nrob; i++) {
        pos[i] = num[robot[i] / W][robot[i] % W];
        zoneRobot[i] = zone[pos[i]];
        for (bitsRobot[i] = 1; (1 << bitsRobot[i]) < tailleZone[zoneRobot[i]]; bitsRobot[i]++);
        total_bits += bitsRobot[i];
    }
    if (total_bits > 63) { fprintf(stderr, "Trop d'états pour 64 bits (%d)\n", total_bits); exit(1); }
    free(table); free(gval); table = NULL; gval = NULL; capa = taille = 0;
    agrandir();
}

/* ---------- Partie 2 avec A* ----------
   Même graphe d'états, mais on explore d'abord les états qui semblent les plus
   proches du but. Pour un état, on estime le nombre d'ordres restants par
     h = max sur les robots de (distance du robot à l'abri le plus proche).
   Un ordre rapproche chaque robot d'au plus une case : h ne surestime jamais
   (heuristique admissible) et baisse d'au plus 1 par ordre (cohérente).
   A* trouve donc le minimum exact.
   Les coûts sont des entiers : la file de priorité est un tableau de « seaux »,
   un par valeur de f = g + h (g = ordres déjà donnés). */
static int distAbri[MAXG * MAXG];

int heuristique(const int *pos) {
    int h = 0;
    for (int i = 0; i < nrob; i++)
        if (distAbri[pos[i]] > h) h = distAbri[pos[i]];
    return h;
}

typedef struct { uint64_t *k; size_t n, cap; } Seau;

void pousser(Seau *s, uint64_t k) {
    if (s->n == s->cap) s->k = realloc(s->k, (s->cap = s->cap ? 2 * s->cap : 1024) * sizeof *s->k);
    s->k[s->n++] = k;
}

long long partie2_astar(void) {
    int pos[MAXR], suiv[MAXR];
    preparer(pos);

    /* distance de chaque case à l'abri le plus proche (BFS depuis tous les abris) */
    static int q[MAXG * MAXG];
    int t = 0, n = 0;
    for (int x = 0; x < ncases; x++) {
        distAbri[x] = INF;
        if (G[caseR[x]][caseC[x]] == 'S') { distAbri[x] = 0; q[n++] = x; }
    }
    while (t < n) {
        int x = q[t++];
        for (int d = 0; d < 4; d++) {
            int r = caseR[x] + DR[d], c = caseC[x] + DC[d];
            if (libre(r, c) && distAbri[num[r][c]] == INF) {
                distAbri[num[r][c]] = distAbri[x] + 1;
                q[n++] = num[r][c];
            }
        }
    }
    int h0 = heuristique(pos);
    if (h0 >= INF) { fprintf(stderr, "Un robot ne peut atteindre aucun abri\n"); return -1; }

    int nseaux = 4096; /* f < GINF */
    Seau *seaux = calloc(nseaux, sizeof *seaux);
    uint64_t k0 = coder(pos);
    gval[place(k0)] = 0;
    pousser(&seaux[h0], k0);
    long long res = -1;
    for (int f = h0; f < nseaux && res < 0; f++) {
        /* le seau f peut grandir pendant qu'on le parcourt (h baisse de 1) */
        for (size_t j = 0; j < seaux[f].n && res < 0; j++) {
            uint64_t k = seaux[f].k[j];
            decoder(k, pos);
            int h = heuristique(pos), g = gval[place(k)];
            if (g + h != f) continue; /* entrée périmée : meilleur chemin trouvé depuis */
            if (h == 0 && tous_abrites(pos)) { res = g; break; }
            for (int d = 0; d < 4; d++) {
                bouger(pos, d, suiv);
                uint64_t k2 = coder(suiv);
                size_t i2 = place(k2);
                if (gval[i2] <= g + 1) continue;
                gval[i2] = g + 1;
                int f2 = g + 1 + heuristique(suiv);
                if (f2 >= nseaux) { fprintf(stderr, "f trop grand\n"); exit(1); }
                pousser(&seaux[f2], k2);
            }
        }
    }
    for (int f = 0; f < nseaux; f++) free(seaux[f].k);
    free(seaux);
    if (res < 0) fprintf(stderr, "Pas de solution\n");
    return res;
}

/* Ancienne version : parcours en largeur simple (gardée pour comparaison) */
long long partie2_bfs(void) {
    int pos[MAXR], suiv[MAXR];
    preparer(pos);
    size_t qcap = 1 << 16, qt = 0, qn = 0;
    uint64_t *q = malloc(qcap * sizeof *q);
    q[qn++] = coder(pos);
    inserer(q[0]);
    for (long long niveau = 0; qt < qn; niveau++) {
        size_t fin = qn; /* les états de ce niveau sont q[qt..fin) */
        for (; qt < fin; qt++) {
            decoder(q[qt], pos);
            if (tous_abrites(pos)) { free(q); return niveau; }
            for (int d = 0; d < 4; d++) {
                bouger(pos, d, suiv);
                uint64_t k = coder(suiv);
                if (inserer(k)) {
                    if (qn == qcap) q = realloc(q, (qcap *= 2) * sizeof *q);
                    q[qn++] = k;
                }
            }
        }
    }
    free(q);
    fprintf(stderr, "Pas de solution\n");
    return -1;
}

/* Lit une région (lignes jusqu'à une ligne vide) puis repère robots et abris. */
void charger(char **lignes, int n) {
    H = n;
    W = 0;
    nrob = nabri = 0;
    for (int r = 0; r < H; r++) {
        strcpy(G[r], lignes[r]);
        int l = strlen(G[r]);
        if (l > W) W = l;
    }
    for (int r = 0; r < H; r++) {
        for (int c = strlen(G[r]); c < W; c++) G[r][c] = '#';
        for (int c = 0; c < W; c++) {
            if (G[r][c] == '@') { robot[nrob++] = r * W + c; G[r][c] = '.'; }
            if (G[r][c] == 'S') abri[nabri++] = r * W + c;
        }
    }
    if (nrob > nabri) { fprintf(stderr, "Plus de robots que d'abris\n"); exit(1); }
}

static int avec_bfs; /* option --bfs : ancienne méthode, pour comparer */

/* Résout un fichier : produit des résultats de chaque région. */
void fichier(const char *nom, long long *p1, long long *p2) {
    FILE *f = fopen(nom, "r");
    if (!f) { perror(nom); exit(1); }
    static char buf[MAXG][MAXG + 2];
    char *lignes[MAXG];
    int n = 0, region = 0;
    *p1 = *p2 = 1;
    for (int fini = 0; !fini;) {
        fini = !fgets(buf[n], sizeof buf[n], f);
        if (!fini) buf[n][strcspn(buf[n], "\r\n")] = '\0';
        if (fini || !buf[n][0]) {
            if (n) {
                charger(lignes, n);
                long long a = partie1(), b = avec_bfs ? partie2_bfs() : partie2_astar();
                printf("  région %d (%dx%d, %d robots) : %lld / %lld (%zu états)\n",
                       ++region, H, W, nrob, a, b, taille);
                *p1 *= a;
                *p2 *= b;
            }
            n = 0;
        } else {
            lignes[n] = buf[n];
            n++;
        }
    }
    fclose(f);
}

int main(int argc, char *argv[]) {
    long long p1, p2;
    if (argc > 2 && !strcmp(argv[2], "--bfs")) avec_bfs = 1;
    FILE *ex = fopen("exemple.txt", "r"); /* test facultatif sur l'exemple */
    if (ex) {
        fclose(ex);
        puts("Exemple (attendu 28*36*48 = 48384, puis 21*16*34 = 11424) :");
        fichier("exemple.txt", &p1, &p2);
        printf("  partie 1 : %lld, partie 2 : %lld\n", p1, p2);
    }
    if (argc < 2) { fprintf(stderr, "Usage : %s fichier [--bfs]\n", argv[0]); return 1; }
    fichier(argv[1], &p1, &p2);
    printf("Partie 1 : %lld\nPartie 2 : %lld\n", p1, p2);
    return 0;
}
