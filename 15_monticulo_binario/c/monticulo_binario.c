/* Ejemplo 15. Montículo binario de mínimos sobre un vector. */
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int *dato;
    size_t tam, cap;
} Monticulo;

static void intercambiar(int *a, int *b) { int aux = *a; *a = *b; *b = aux; }

/* El elemento i asciende mientras sea menor que su padre. */
static void subir(Monticulo *m, size_t i) {
    while (i > 0 && m->dato[i] < m->dato[(i - 1) / 2]) {
        intercambiar(&m->dato[i], &m->dato[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

/* El elemento i desciende mientras tenga un hijo menor que él. */
static void bajar(Monticulo *m, size_t i) {
    for (;;) {
        size_t menor = i, izq = 2 * i + 1, der = 2 * i + 2;
        if (izq < m->tam && m->dato[izq] < m->dato[menor]) menor = izq;
        if (der < m->tam && m->dato[der] < m->dato[menor]) menor = der;
        if (menor == i) return;
        intercambiar(&m->dato[i], &m->dato[menor]);
        i = menor;
    }
}

/* Construcción de Floyd en tiempo O(n): baja los nodos internos. */
static Monticulo crear(const int v[], size_t n) {
    Monticulo m = {malloc((n ? n : 1) * sizeof(int)), n, n ? n : 1};
    if (m.dato == NULL) exit(EXIT_FAILURE);
    if (n > 0) memcpy(m.dato, v, n * sizeof(int));
    for (size_t i = n / 2; i-- > 0;) bajar(&m, i);
    return m;
}

static void insertar(Monticulo *m, int x) {
    if (m->tam == m->cap) {
        int *nuevo = realloc(m->dato, 2 * m->cap * sizeof(int));
        if (nuevo == NULL) exit(EXIT_FAILURE);
        m->dato = nuevo;
        m->cap *= 2;
    }
    m->dato[m->tam] = x;
    subir(m, m->tam++);
}

/* Precondición: el montículo no está vacío. */
static int extraer(Monticulo *m) {
    int minimo = m->dato[0];
    m->dato[0] = m->dato[--m->tam];
    bajar(m, 0);
    return minimo;
}

static void mostrar(const char *texto, const Monticulo *m) {
    printf("%s", texto);
    for (size_t i = 0; i < m->tam; i++) printf(" %d", m->dato[i]);
    printf("\n");
}

static int cmp(const void *a, const void *b) {
    int x = *(const int *)a, y = *(const int *)b;
    return (x > y) - (x < y);
}

int main(void) {
    const int v[] = {42, 17, 29, 8, 35, 3, 21, 14};
    const size_t n = sizeof v / sizeof v[0];
    Monticulo m = crear(v, n);
    mostrar("Construido :", &m);
    insertar(&m, 5);
    mostrar("Insertar 5 :", &m);
    printf("Extraer    : %d\n", extraer(&m));
    mostrar("Queda      :", &m);
    int x = extraer(&m);
    printf("Extraer    : %d\n", x);
    insertar(&m, x);

    /* Vaciarlo produce los datos ordenados; se contrasta con qsort. */
    int esperado[8], salida[8];
    size_t k = 0;
    memcpy(esperado, v, sizeof v);
    esperado[5] = 5;                    /* el 3 salió y el 5 volvió a entrar */
    qsort(esperado, n, sizeof(int), cmp);
    printf("Vaciado    :");
    while (m.tam > 0) {
        salida[k] = extraer(&m);
        printf(" %d", salida[k++]);
    }
    printf("\n");
    bool igual = k == n && memcmp(salida, esperado, sizeof esperado) == 0;
    printf("Contraste con la biblioteca: %s\n", igual ? "correcto" : "ERROR");
    free(m.dato);
    return 0;
}
