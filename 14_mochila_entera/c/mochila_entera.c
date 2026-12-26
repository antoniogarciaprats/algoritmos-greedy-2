/* Ejemplo 14. Mochila 0/1: el voraz deja de ser óptimo. Se compara con una
 * variante corregida y con la programación dinámica. */
#include <stdio.h>
#include <stdlib.h>

typedef struct { int peso, valor; } Objeto;

static int maximo(int a, int b) { return a > b ? a : b; }

static int por_densidad(const void *a, const void *b) {
    const Objeto *x = a, *y = b;
    long long izq = (long long)x->valor * y->peso;
    long long der = (long long)y->valor * x->peso;
    if (izq != der) return izq > der ? -1 : 1;
    return (x->peso > y->peso) - (x->peso < y->peso);
}

static int voraz(Objeto v[], int n, int capacidad) {
    int total = 0;
    qsort(v, (size_t)n, sizeof v[0], por_densidad);
    for (int i = 0; i < n; i++) {
        if (v[i].peso <= capacidad) {        /* entero o nada */
            capacidad -= v[i].peso;
            total += v[i].valor;
        }
    }
    return total;
}

/* Mejor entre la solución voraz y el objeto suelto más valioso que quepa. */
static int voraz_corregido(Objeto v[], int n, int capacidad) {
    int suelto = 0;
    for (int i = 0; i < n; i++) {
        if (v[i].peso <= capacidad) suelto = maximo(suelto, v[i].valor);
    }
    return maximo(suelto, voraz(v, n, capacidad));
}

/* mejor[c]: valor máximo con capacidad c y los objetos ya tratados. */
static int optimo(const Objeto v[], int n, int capacidad) {
    int *mejor = calloc((size_t)capacidad + 1, sizeof *mejor);
    if (mejor == NULL) exit(EXIT_FAILURE);
    for (int i = 0; i < n; i++) {
        for (int c = capacidad; c >= v[i].peso; c--) {
            mejor[c] = maximo(mejor[c], mejor[c - v[i].peso] + v[i].valor);
        }
    }
    int resultado = mejor[capacidad];
    free(mejor);
    return resultado;
}

static void probar(const char *nombre, Objeto v[], int n, int capacidad) {
    printf("%s: voraz %d, corregido %d, optimo %d\n", nombre,
           voraz(v, n, capacidad), voraz_corregido(v, n, capacidad),
           optimo(v, n, capacidad));
}

int main(void) {
    Objeto a[] = {{6, 30}, {5, 20}, {5, 20}};
    Objeto b[] = {{1, 2}, {100, 100}};
    Objeto c[] = {{9, 50}, {7, 35}, {6, 27}, {5, 24}, {4, 14}, {8, 38}};
    probar("Caso 1 (capacidad 10) ", a, 3, 10);
    probar("Caso 2 (capacidad 100)", b, 2, 100);
    probar("Caso 3 (capacidad 20) ", c, 6, 20);
    return 0;
}
