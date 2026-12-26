/* Ejemplo 11. Tareas con plazos: búsqueda lineal de hueco frente a conjuntos
 * disjuntos. Se cuentan las posiciones consultadas en cada versión. */
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

typedef struct { int id, plazo, beneficio; } Tarea;

static uint64_t semilla = 2024;

/* Generador congruencial lineal: misma secuencia en los cuatro lenguajes. */
static int aleatorio(int limite) {
    semilla = (semilla * 1103515245u + 12345u) % 2147483648u;
    return (int)(semilla / 65536u % (uint64_t)limite);
}

static int por_beneficio(const void *a, const void *b) {
    const Tarea *x = a, *y = b;
    if (x->beneficio != y->beneficio) return x->beneficio > y->beneficio ? -1 : 1;
    return (x->id > y->id) - (x->id < y->id);
}

static long long con_busqueda_lineal(const Tarea t[], int n, long long *consultas) {
    char *ocupado = calloc((size_t)n + 1, 1);
    if (ocupado == NULL) exit(EXIT_FAILURE);
    long long total = 0;
    for (int i = 0; i < n; i++) {
        int h = t[i].plazo;
        while (h > 0 && ocupado[h]) { h--; (*consultas)++; }
        (*consultas)++;
        if (h > 0) { ocupado[h] = 1; total += t[i].beneficio; }
    }
    free(ocupado);
    return total;
}

/* libre[h] lleva hacia el último hueco libre <= h; 0 significa "ninguno". */
static int buscar(int libre[], int h, long long *consultas) {
    while (libre[h] != h) {
        libre[h] = libre[libre[h]];         /* compresión a la mitad */
        h = libre[h];
        (*consultas)++;
    }
    (*consultas)++;
    return h;
}

static long long con_conjuntos(const Tarea t[], int n, long long *consultas) {
    int *libre = malloc(((size_t)n + 1) * sizeof *libre);
    if (libre == NULL) exit(EXIT_FAILURE);
    for (int h = 0; h <= n; h++) libre[h] = h;
    long long total = 0;
    for (int i = 0; i < n; i++) {
        int h = buscar(libre, t[i].plazo, consultas);
        if (h > 0) {
            libre[h] = h - 1;               /* une el hueco con el anterior */
            total += t[i].beneficio;
        }
    }
    free(libre);
    return total;
}

int main(void) {
    const int tamanos[] = {100, 1000, 5000};
    printf("     n  beneficio  lineal  conjuntos\n");
    for (int k = 0; k < 3; k++) {
        int n = tamanos[k];
        Tarea *t = malloc((size_t)n * sizeof *t);
        if (t == NULL) return EXIT_FAILURE;
        for (int i = 0; i < n; i++) {
            t[i].id = i + 1;
            t[i].plazo = n / 2 + aleatorio(n / 2) + 1;
            t[i].beneficio = aleatorio(1000) + 1;
        }
        qsort(t, (size_t)n, sizeof *t, por_beneficio);
        long long c1 = 0, c2 = 0;
        long long b1 = con_busqueda_lineal(t, n, &c1);
        long long b2 = con_conjuntos(t, n, &c2);
        printf("%6d %10lld %7lld %10lld%s\n", n, b1, c1, c2, b1 == b2 ? "" : "  ERROR");
        free(t);
    }
    return 0;
}
