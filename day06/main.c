#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAXN 100000

int adj[MAXN][4], deg[MAXN], present[MAXN];
int maxid, nlum;

void lien(int a, int b) {
    for (int i = 0; i < deg[a]; i++)
        if (adj[a][i] == b) return; /* déjà connu */
    if (deg[a] >= 4) { fprintf(stderr, "Plus de 4 voisins pour %d\n", a); exit(1); }
    adj[a][deg[a]++] = b;
}

/* Lit "7-8\n6-9,8\n..." */
void charger(const char *s) {
    memset(deg, 0, sizeof deg);
    memset(present, 0, sizeof present);
    maxid = 0;
    while (*s) {
        char *fin;
        int a = strtol(s, &fin, 10);
        if (fin == s) { s++; continue; }
        s = fin;
        present[a] = 1;
        if (a > maxid) maxid = a;
        if (*s != '-') continue;
        s++;
        for (;;) {
            int b = strtol(s, &fin, 10);
            s = fin;
            present[b] = 1;
            if (b > maxid) maxid = b;
            lien(a, b);
            lien(b, a);
            if (*s != ',') break;
            s++;
        }
    }
}

void bfs(int src, int *dist) {
    static int file[MAXN];
    for (int i = 0; i <= maxid; i++) dist[i] = -1;
    int deb = 0, fin = 0;
    dist[src] = 0;
    file[fin++] = src;
    while (deb < fin) {
        int u = file[deb++];
        for (int i = 0; i < deg[u]; i++)
            if (dist[adj[u][i]] < 0) {
                dist[adj[u][i]] = dist[u] + 1;
                file[fin++] = adj[u][i];
            }
    }
}

/* Le centre est le seul nœud à égale distance des 4 coins (degré 2) */
int centre(void) {
    static int dist[4][MAXN];
    int coins[4], nc = 0, n = 0;
    for (int i = 0; i <= maxid; i++) {
        if (!present[i]) continue;
        n++;
        if (deg[i] == 2 && nc < 4) coins[nc++] = i;
    }
    if (nc != 4) { fprintf(stderr, "%d coins trouvés au lieu de 4\n", nc); return -1; }
    for (int k = 0; k < 4; k++) bfs(coins[k], dist[k]);
    int res = -1;
    for (int i = 0; i <= maxid; i++)
        if (present[i] && dist[0][i] == dist[1][i] && dist[0][i] == dist[2][i] &&
            dist[0][i] == dist[3][i]) {
            if (res >= 0) { fprintf(stderr, "Plusieurs centres ?\n"); return -1; }
            res = i;
        }
    nlum = n;
    return res;
}

/* Partie 2 : coordonnées locales (x, y) de chaque lumière, puis on cherche
   parmi les 8 rotations/symétries celle qui place 1, 2 et 3 aux positions données. */
int px[MAXN], py[MAXN];

int coordonnees(void) {
    static int d0[MAXN], d1[MAXN];
    int c0 = -1, nb = 0;
    for (int i = 0; i <= maxid; i++)
        if (present[i]) { nb++; if (deg[i] == 2 && c0 < 0) c0 = i; }
    int n = (int)lround(sqrt(nb));
    if (n * n != nb || c0 < 0) { fprintf(stderr, "Grille non carrée\n"); return 0; }
    bfs(c0, d0);
    int c1 = -1; /* coin voisin : degré 2 à distance n-1 */
    for (int i = 0; i <= maxid; i++)
        if (present[i] && deg[i] == 2 && d0[i] == n - 1) { c1 = i; break; }
    if (c1 < 0) { if (n == 1) { px[c0] = py[c0] = 0; return 1; } return 0; }
    bfs(c1, d1);
    /* d0 = x + y, d1 = (n-1-x) + y */
    for (int i = 0; i <= maxid; i++)
        if (present[i]) {
            px[i] = (d0[i] - d1[i] + n - 1) / 2;
            py[i] = (d0[i] + d1[i] - (n - 1)) / 2;
        }
    return 1;
}

/* Place la lumière 'cible' sachant les positions voulues de 1, 2, 3 */
int placer(const int pos[3][2], int cible, int *rx, int *ry) {
    if (!coordonnees()) return 0;
    for (int perm = 0; perm < 2; perm++)
        for (int sx = -1; sx <= 1; sx += 2)
            for (int sy = -1; sy <= 1; sy += 2) {
                /* transformation : (x, y) -> (sx*u, sy*v) + t, (u, v) = (x, y) ou (y, x) */
                #define TX(i) (sx * (perm ? py[i] : px[i]))
                #define TY(i) (sy * (perm ? px[i] : py[i]))
                int tx = pos[0][0] - TX(1), ty = pos[0][1] - TY(1), ok = 1;
                for (int k = 1; k < 3; k++)
                    if (TX(k + 1) + tx != pos[k][0] || TY(k + 1) + ty != pos[k][1]) ok = 0;
                if (ok) { *rx = TX(cible) + tx; *ry = TY(cible) + ty; return 1; }
                #undef TX
                #undef TY
            }
    return 0;
}

int main(int argc, char *argv[]) {
    charger("7-8\n6-9,8\n1-4,6\n5-7,6,2\n9-2,4\n3-1\n8-3\n");
    int c = centre();
    printf("Exemple : %d (attendu 6), %d lumières\n", c, nlum);
    int rx, ry;
    const int pex[3][2] = {{11, 20}, {10, 22}, {12, 20}};
    if (placer(pex, 7, &rx, &ry))
        printf("Exemple partie 2 : lumière 7 en %d,%d (attendu 12,22)\n", rx, ry);
    else
        printf("Exemple partie 2 : aucune orientation trouvée\n");

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    static char buf[1 << 22];
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    buf[n] = '\0';
    fclose(f);
    charger(buf);
    c = centre();
    printf("\nPartie 1 - grille de %d lumières, centre : %d\n", nlum, c);
    const int pin[3][2] = {{47, 30}, {29, 59}, {56, 35}};
    if (placer(pin, 2026, &rx, &ry))
        printf("Partie 2 - lumière 2026 en %d,%d\n", rx, ry);
    else
        printf("Partie 2 - aucune orientation trouvée\n");
    return 0;
}
