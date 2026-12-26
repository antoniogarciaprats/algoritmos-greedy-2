/* Ejemplo 10. Tareas unitarias con plazo y beneficio: huecos explícitos. */
#include <stdio.h>
#include <stdlib.h>

#define N 7

typedef struct { int id, plazo, beneficio; } Tarea;

/* Mayor beneficio primero; los empates se resuelven por identificador. */
static int por_beneficio(const void *a, const void *b) {
    const Tarea *x = a, *y = b;
    if (x->beneficio != y->beneficio) return x->beneficio > y->beneficio ? -1 : 1;
    return (x->id > y->id) - (x->id < y->id);
}

int main(void) {
    Tarea t[N] = {{1, 3, 45}, {2, 1, 30}, {3, 2, 55}, {4, 3, 25},
                  {5, 5, 15}, {6, 2, 40}, {7, 1, 35}};
    int hueco[N + 1] = {0};             /* hueco[h] = tarea asignada; 0 = libre */
    int total = 0;

    qsort(t, N, sizeof t[0], por_beneficio);
    for (int i = 0; i < N; i++) {
        /* Con n tareas unitarias nunca hacen falta más de n huecos. */
        int h = t[i].plazo < N ? t[i].plazo : N;
        while (h > 0 && hueco[h] != 0) h--;      /* último hueco libre a tiempo */
        if (h > 0) {
            hueco[h] = t[i].id;
            total += t[i].beneficio;
            printf("T%d (plazo %d, beneficio %d) -> hueco %d\n",
                   t[i].id, t[i].plazo, t[i].beneficio, h);
        } else {
            printf("T%d (plazo %d, beneficio %d) -> rechazada\n",
                   t[i].id, t[i].plazo, t[i].beneficio);
        }
    }
    printf("Plan:");
    for (int h = 1; h <= N; h++) {
        if (hueco[h] != 0) printf(" %d:T%d", h, hueco[h]);
    }
    printf("\nBeneficio total: %d\n", total);
    return 0;
}
