/* Ejemplo 12. Minimizar el mayor retraso: comparación de cuatro órdenes. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define N 6

typedef struct { int id, duracion, plazo; } Trabajo;

static int cmp(int a, int b) { return (a > b) - (a < b); }

static int por_id(const void *a, const void *b) {
    return cmp(((const Trabajo *)a)->id, ((const Trabajo *)b)->id);
}
static int por_duracion(const void *a, const void *b) {
    int r = cmp(((const Trabajo *)a)->duracion, ((const Trabajo *)b)->duracion);
    return r != 0 ? r : por_id(a, b);
}
static int por_holgura(const void *a, const void *b) {
    const Trabajo *x = a, *y = b;
    int r = cmp(x->plazo - x->duracion, y->plazo - y->duracion);
    return r != 0 ? r : por_id(a, b);
}
static int por_plazo(const void *a, const void *b) {
    int r = cmp(((const Trabajo *)a)->plazo, ((const Trabajo *)b)->plazo);
    return r != 0 ? r : por_id(a, b);
}

static void evaluar(const char *nombre, const Trabajo datos[],
                    int (*orden)(const void *, const void *)) {
    Trabajo t[N];
    memcpy(t, datos, sizeof t);
    qsort(t, N, sizeof t[0], orden);
    int reloj = 0, maximo = 0;
    printf("%s:", nombre);
    for (int i = 0; i < N; i++) {
        reloj += t[i].duracion;
        int retraso = reloj > t[i].plazo ? reloj - t[i].plazo : 0;
        if (retraso > maximo) maximo = retraso;
        printf(" P%d(%d)", t[i].id, retraso);
    }
    printf(" -> maximo %d\n", maximo);
}

int main(void) {
    const Trabajo datos[N] = {{1, 4, 9},  {2, 2, 5},  {3, 5, 16},
                              {4, 3, 7},  {5, 1, 12}, {6, 3, 14}};
    evaluar("Orden de llegada", datos, por_id);
    evaluar("Menor duracion  ", datos, por_duracion);
    evaluar("Menor holgura   ", datos, por_holgura);
    evaluar("Menor plazo     ", datos, por_plazo);
    return 0;
}
