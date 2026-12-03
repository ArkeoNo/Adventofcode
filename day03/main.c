#include <stdio.h>
#include <string.h>

#define MAX 512

char g[MAX][MAX];
int h, w;

/* Charge une grille depuis une chaîne (lignes séparées par '\n') */
void charger(const char *s) {
    h = w = 0;
    while (*s) {
        int n = strcspn(s, "\n");
        if (n > 0) {
            memcpy(g[h], s, n);
            g[h][n] = '\0';
            if (n > w) w = n;
            h++;
        }
        s += n;
        if (*s) s++;
    }
}

int arbre(int i, int j) { return i >= 0 && j >= 0 && i < h && j < w && g[i][j] == '#'; }

/* Partie 2 : carrés à n'importe quelle rotation.
   Chaque carré a exactement un côté de vecteur (a, b) avec a > 0 et b >= 0
   (les 4 côtés sont ce vecteur tourné de 0/90/180/270°) : on part du coin
   d'où part ce côté, donc chaque carré est compté une seule fois.
   Coins : p, p+v, p+v+r, p+r avec v = (a, b) et r = v tourné de 90° = (-b, a). */
long long carres2(void) {
    long long n = 0;
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++) {
            if (!arbre(i, j)) continue;
            for (int a = 1; a < w; a++)       /* déplacement en colonne */
                for (int b = 0; b < h; b++) { /* déplacement en ligne */
                    if (arbre(i + b, j + a) && arbre(i + b + a, j + a - b) &&
                        arbre(i + a, j - b))
                        n++;
                }
        }
    return n;
}

/* Compte les carrés alignés sur la grille dont les 4 coins sont des arbres */
long long carres(void) {
    long long n = 0;
    for (int i = 0; i < h; i++)
        for (int j = 0; j < w; j++) {
            if (!arbre(i, j)) continue;
            for (int k = 1; i + k < h && j + k < w; k++)
                if (arbre(i, j + k) && arbre(i + k, j) && arbre(i + k, j + k))
                    n++;
        }
    return n;
}

int main(int argc, char *argv[]) {
    /* Exemples de l'énoncé */
    const char *ex[] = {
        "#...#\n.....\n.....\n.....\n#...#",
        ".#..#\n.....\n.....\n.#..#\n.....",
        ".....\n.....\n.##..\n.##..\n.....",
        "#.###\n.##.#\n##.##\n.#.#.\n.##.#",
        "#..#\n.##.\n.##.\n#..#",
        "#...#\n.....\n..#.#\n.....\n#.#.#",
        "#...#..\n.......\n..#...#\n.......\n#...#..\n.......\n..#...#",
        ".##..\n.##.#\n.....\n#.##.\n..##.",
        "#.#.#\n.....\n#.#.#\n.....\n#.#.#",
        "#####\n#####\n#####\n#####\n#####",
    };
    long long attendu[] = {1, 1, 1, 1, 2, 2, 2, 2, 5, 30};
    for (int i = 0; i < 10; i++) {
        charger(ex[i]);
        printf("Exemple %d : %lld (attendu %lld)\n", i + 1, carres(), attendu[i]);
    }

    const char *ex2[] = {
        "#...#\n.....\n.....\n.....\n#...#",
        ".#...\n....#\n.....\n#....\n...#.",
        "..#..\n.....\n#...#\n.....\n..#..",
        "....#..\n.......\n#......\n.......\n......#\n.......\n..#....",
        "#..#..#\n.......\n.......\n#..#..#\n.......\n.......\n#..#..#",
        "..#....\n....#..\n.#....#\n...#...\n#....#.\n..#....\n....#..",
        "#.###\n.##.#\n##.##\n.#.#.\n.##.#",
        "#######\n#######\n#######\n#######\n#######\n#######\n#######",
    };
    long long attendu2[] = {1, 1, 1, 1, 6, 6, 5, 196};
    for (int i = 0; i < 8; i++) {
        charger(ex2[i]);
        printf("Exemple 2.%d : %lld (attendu %lld)\n", i + 1, carres2(), attendu2[i]);
    }

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    static char buf[MAX * MAX + MAX];
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    buf[n] = '\0';
    fclose(f);
    charger(buf);
    printf("\nGrille %dx%d\n", h, w);
    printf("Partie 1 - carrés alignés : %lld\n", carres());
    printf("Partie 2 - carrés toutes rotations : %lld\n", carres2());
    return 0;
}
