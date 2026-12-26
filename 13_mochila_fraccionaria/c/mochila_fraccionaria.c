/* Ejemplo 13. Mochila fraccionaria: se admite tomar parte de un objeto. */
#include <stdio.h>
#include <stdlib.h>

typedef struct { const char *nombre; int peso, valor; } Objeto;

/* Compara valor/peso sin dividir: va/pa > vb/pb  <=>  va*pb > vb*pa. */
static int por_densidad(const void *a, const void *b) {
    const Objeto *x = a, *y = b;
    long long izq = (long long)x->valor * y->peso;
    long long der = (long long)y->valor * x->peso;
    return (izq < der) - (izq > der);
}

int main(void) {
    Objeto v[] = {{"Arroz", 20, 60},  {"Cacao", 8, 96}, {"Canela", 4, 64},
                  {"Nueces", 10, 90}, {"Harina", 15, 30}, {"Vainilla", 5, 70}};
    const size_t n = sizeof v / sizeof v[0];
    const int capacidad = 35;
    int libre = capacidad;
    double total = 0.0;

    qsort(v, n, sizeof v[0], por_densidad);
    for (size_t i = 0; i < n && libre > 0; i++) {
        int cantidad = v[i].peso < libre ? v[i].peso : libre;
        double valor = (double)v[i].valor * cantidad / v[i].peso;
        libre -= cantidad;
        total += valor;
        printf("%-8s %2d de %2d kg (%5.2f eur/kg) = %6.2f eur\n", v[i].nombre,
               cantidad, v[i].peso, (double)v[i].valor / v[i].peso, valor);
    }
    printf("Peso cargado: %d kg\n", capacidad - libre);
    printf("Valor total: %.2f eur\n", total);
    return 0;
}
