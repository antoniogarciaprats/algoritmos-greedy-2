/* Ejemplo 16. Árbol de Huffman y tabla de códigos a partir de frecuencias.
 * Compilar con -lm (biblioteca matemática). */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define N 6

typedef struct Nodo {
    int frecuencia;
    int orden;                          /* desempate: orden de creación */
    char simbolo;                       /* solo significativo en las hojas */
    struct Nodo *izq, *der;
} Nodo;

typedef struct { Nodo *dato[N]; int tam; } Monticulo;

static int menor(const Nodo *a, const Nodo *b) {
    if (a->frecuencia != b->frecuencia) return a->frecuencia < b->frecuencia;
    return a->orden < b->orden;
}

static void insertar(Monticulo *m, Nodo *x) {
    int i = m->tam++;
    while (i > 0 && menor(x, m->dato[(i - 1) / 2])) {
        m->dato[i] = m->dato[(i - 1) / 2];
        i = (i - 1) / 2;
    }
    m->dato[i] = x;
}

static Nodo *extraer(Monticulo *m) {
    Nodo *minimo = m->dato[0], *x = m->dato[--m->tam];
    int i = 0;
    for (int h = 1; h < m->tam; h = 2 * i + 1) {
        if (h + 1 < m->tam && menor(m->dato[h + 1], m->dato[h])) h++;
        if (!menor(m->dato[h], x)) break;
        m->dato[i] = m->dato[h];
        i = h;
    }
    m->dato[i] = x;
    return minimo;
}

static Nodo *nuevo(int frecuencia, int orden, char simbolo, Nodo *izq, Nodo *der) {
    Nodo *n = malloc(sizeof *n);
    if (n == NULL) exit(EXIT_FAILURE);
    *n = (Nodo){frecuencia, orden, simbolo, izq, der};
    return n;
}

/* Recorre el árbol: 0 al bajar a la izquierda y 1 al bajar a la derecha. */
static void codificar(const Nodo *n, char codigo[], int nivel, char tabla[][N + 1]) {
    if (n->izq == NULL) {
        codigo[nivel] = '\0';
        snprintf(tabla[n->simbolo - 'A'], N + 1, "%s", codigo);
        return;
    }
    codigo[nivel] = '0';
    codificar(n->izq, codigo, nivel + 1, tabla);
    codigo[nivel] = '1';
    codificar(n->der, codigo, nivel + 1, tabla);
}

static void liberar(Nodo *n) {
    if (n == NULL) return;
    liberar(n->izq);
    liberar(n->der);
    free(n);
}

int main(void) {
    const int frecuencia[N] = {40, 20, 15, 12, 8, 5};       /* A, B, C, D, E, F */
    Monticulo m = {.tam = 0};
    int orden = 0;
    for (int i = 0; i < N; i++) {
        insertar(&m, nuevo(frecuencia[i], orden++, (char)('A' + i), NULL, NULL));
    }
    while (m.tam > 1) {                 /* n - 1 fusiones */
        Nodo *a = extraer(&m), *b = extraer(&m);
        printf("Fusion: %d + %d = %d\n", a->frecuencia, b->frecuencia,
               a->frecuencia + b->frecuencia);
        insertar(&m, nuevo(a->frecuencia + b->frecuencia, orden++, 0, a, b));
    }
    Nodo *raiz = extraer(&m);
    char codigo[N + 1], tabla[N][N + 1];
    codificar(raiz, codigo, 0, tabla);

    int total = 0;
    double bits = 0.0, entropia = 0.0;
    for (int i = 0; i < N; i++) total += frecuencia[i];
    for (int i = 0; i < N; i++) {
        double p = (double)frecuencia[i] / total;
        int longitud = snprintf(NULL, 0, "%s", tabla[i]);
        printf("%c  %2d  %s\n", 'A' + i, frecuencia[i], tabla[i]);
        bits += p * longitud;
        entropia -= p * log2(p);
    }
    printf("Longitud media: %.4f bits/simbolo\n", bits);
    printf("Entropia      : %.4f bits/simbolo\n", entropia);
    printf("Codigo fijo   : %.4f bits/simbolo\n", ceil(log2(N)));
    liberar(raiz);
    return 0;
}
