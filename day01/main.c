#include <stdio.h>
#include <string.h>
 
int c[1001]; /* c[id] = nombre d'occurrences */
 
void calc(int plus) { /* plus=1 : les plus fréquents, plus=0 : les moins fréquents */
    int t[1001];
    long long p = 1;
    memcpy(t, c, sizeof t);
    for (int k = 0; k < 3; k++) {
        int b = -1;
        for (int i = 0; i <= 1000; i++)
            if (t[i] && (b < 0 || (plus ? t[i] > t[b] : t[i] < t[b])))
                b = i;
        printf("id %d (%d fois)\n", b, t[b]);
        p *= b;
        t[b] = 0;
    }
    printf("Produit : %lld\n\n", p);
}
 
int main(int argc, char *argv[]) {
    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    int x;
    while (fscanf(f, "%d", &x) == 1)
        c[x]++;
    fclose(f);
    calc(1);
    calc(0);
    return 0;
}