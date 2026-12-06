#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef unsigned long long u64;

enum { APPEND, MUL, DIV, REPL, OCT, BKSP };
typedef struct { int type; u64 a; char sa[32], sb[32]; } Bouton;

Bouton bt[64];
int nbt;

/* Analyse une liste de boutons du type "[*8] [8] [oct] [1->9] ..." */
void analyser(const char *s) {
    nbt = 0;
    while ((s = strchr(s, '['))) {
        char tok[64];
        int n = strcspn(s + 1, "]");
        memcpy(tok, s + 1, n);
        tok[n] = '\0';
        s += n + 1;
        Bouton *b = &bt[nbt++];
        char *fl = strstr(tok, "->");
        if (!strcmp(tok, "oct")) b->type = OCT;
        else if (!strcmp(tok, "bksp")) b->type = BKSP;
        else if (fl) {
            b->type = REPL;
            *fl = '\0';
            strcpy(b->sa, tok);
            strcpy(b->sb, fl + 2);
        } else if (tok[0] == '*') { b->type = MUL; b->a = strtoull(tok + 1, 0, 10); }
        else if (tok[0] == '/') { b->type = DIV; b->a = strtoull(tok + 1, 0, 10); }
        else { b->type = APPEND; strcpy(b->sa, tok); }
    }
}

u64 appuyer(const Bouton *b, u64 v) {
    char s[128], r[256];
    switch (b->type) {
    case MUL: return v * b->a;
    case DIV: return v / b->a;
    case BKSP: return v / 10;
    case APPEND:
        if (v == 0) return strtoull(b->sa, 0, 10);
        snprintf(s, sizeof s, "%llu%s", v, b->sa);
        return strtoull(s, 0, 10);
    case OCT:
        snprintf(s, sizeof s, "%llo", v);
        return strtoull(s, 0, 10);
    case REPL: {
        snprintf(s, sizeof s, "%llu", v);
        size_t la = strlen(b->sa), k = 0;
        for (const char *p = s; *p;) {
            if (!strncmp(p, b->sa, la)) { strcpy(r + k, b->sb); k += strlen(b->sb); p += la; }
            else r[k++] = *p++;
        }
        r[k] = '\0';
        return strtoull(r, 0, 10);
    }
    }
    return v;
}

int cmp(const void *x, const void *y) {
    u64 a = *(const u64 *)x, b = *(const u64 *)y;
    return (a > b) - (a < b);
}

/* Trie et supprime les doublons, renvoie la nouvelle taille */
int uniq(u64 *t, int n) {
    qsort(t, n, sizeof *t, cmp);
    int m = 0;
    for (int i = 0; i < n; i++)
        if (!m || t[i] != t[m - 1]) t[m++] = t[i];
    return m;
}

/* Somme des valeurs distinctes atteignables en au plus 'appuis' pressions */
u64 somme(int appuis, int *nb) {
    static u64 tous[1 << 22], niveau[1 << 20], suivant[1 << 22];
    int nt = 0, nn = 0;
    tous[nt++] = 0;
    niveau[nn++] = 0;
    for (int k = 0; k < appuis; k++) {
        int ns = 0;
        for (int i = 0; i < nn; i++)
            for (int j = 0; j < nbt; j++)
                suivant[ns++] = appuyer(&bt[j], niveau[i]);
        ns = uniq(suivant, ns);
        memcpy(niveau, suivant, ns * sizeof *suivant);
        nn = ns;
        memcpy(tous + nt, niveau, nn * sizeof *niveau);
        nt = uniq(tous, nt + nn);
    }
    u64 s = 0;
    for (int i = 0; i < nt; i++) s += tous[i];
    *nb = nt;
    return s;
}

/* Partie 2 : nombre quelconque de pressions, écran limité à 4 chiffres.
   Un bouton qui dépasserait 9999 ne fait rien : parcours en largeur sur 0..9999. */
#define LIMITE 9999
u64 somme_illimitee(int *nb) {
    static char vu[LIMITE + 1];
    static int file[LIMITE + 1];
    memset(vu, 0, sizeof vu);
    int deb = 0, fin = 0;
    vu[0] = 1;
    file[fin++] = 0;
    u64 s = 0;
    while (deb < fin) {
        int v = file[deb++];
        s += v;
        for (int j = 0; j < nbt; j++) {
            u64 w = appuyer(&bt[j], v);
            if (w <= LIMITE && !vu[w]) { vu[w] = 1; file[fin++] = (int)w; }
        }
    }
    *nb = fin;
    return s;
}

int main(int argc, char *argv[]) {
    int nb;
    analyser("[9] [*9] [/2] [1->9] [oct] [bksp]");
    u64 ex = somme(3, &nb);
    printf("Exemple : %llu (%d nombres, attendu 4268 / 22 nombres)\n", ex, nb);
    ex = somme_illimitee(&nb);
    printf("Exemple partie 2 : %llu (%d nombres, attendu 35332647)\n", ex, nb);

    FILE *f = argc > 1 ? fopen(argv[1], "r") : NULL;
    if (!f) { fprintf(stderr, "Usage : %s fichier\n", argv[0]); return 1; }
    char buf[4096];
    size_t n = fread(buf, 1, sizeof buf - 1, f);
    buf[n] = '\0';
    fclose(f);
    analyser(buf);
    u64 s = somme(3, &nb);
    printf("\nPartie 1 - %d boutons, %d nombres atteignables, somme : %llu\n", nbt, nb, s);
    s = somme_illimitee(&nb);
    printf("Partie 2 - %d nombres atteignables, somme : %llu\n", nb, s);
    return 0;
}
