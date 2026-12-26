/* Ejemplo 18. Códigos de Huffman canónicos: bastan las longitudes. */
#include <stdio.h>
#include <string.h>

#define N 6
#define MAX_LONG 4

typedef struct {
    int cuenta[MAX_LONG + 1];       /* cuántos códigos hay de cada longitud */
    int primero[MAX_LONG + 1];      /* primer código de cada longitud */
    int inicio[MAX_LONG + 1];       /* posición de ese código en orden[] */
    char orden[N];                  /* símbolos por (longitud, símbolo) */
} Canonico;

static Canonico crear(const char simbolos[], const int longitud[]) {
    Canonico k = {{0}, {0}, {0}, {0}};
    for (int i = 0; i < N; i++) k.cuenta[longitud[i]]++;
    for (int l = 1; l <= MAX_LONG; l++) {
        k.primero[l] = (k.primero[l - 1] + k.cuenta[l - 1]) << 1;
        k.inicio[l] = k.inicio[l - 1] + k.cuenta[l - 1];
    }
    int pos = 0;
    for (int l = 1; l <= MAX_LONG; l++) {
        for (int i = 0; i < N; i++) {
            if (longitud[i] == l) k.orden[pos++] = simbolos[i];
        }
    }
    return k;
}

/* Escribe en bits[] el código de un símbolo como texto de ceros y unos. */
static void codigo_de(const Canonico *k, char simbolo, char bits[]) {
    int pos = (int)((const char *)memchr(k->orden, simbolo, N) - k->orden);
    int l = 1;
    while (pos >= k->inicio[l] + k->cuenta[l]) l++;
    int codigo = k->primero[l] + pos - k->inicio[l];
    for (int i = 0; i < l; i++) bits[i] = (char)('0' + (codigo >> (l - 1 - i) & 1));
    bits[l] = '\0';
}

/* Decodifica sin árbol: solo compara el valor leído con primero[l]. */
static void decodificar(const Canonico *k, const char *bits, char salida[]) {
    int codigo = 0, l = 0, n = 0;
    for (; *bits; bits++) {
        codigo = codigo << 1 | (*bits - '0');
        l++;
        int desplazamiento = codigo - k->primero[l];
        if (desplazamiento < k->cuenta[l]) {
            salida[n++] = k->orden[k->inicio[l] + desplazamiento];
            codigo = l = 0;
        }
    }
    salida[n] = '\0';
}

int main(void) {
    const char simbolos[N + 1] = "ABCDEF";
    const int longitud[N] = {1, 3, 3, 3, 4, 4};
    const Canonico k = crear(simbolos, longitud);

    int kraft = 0;
    for (int l = 1; l <= MAX_LONG; l++) kraft += k.cuenta[l] << (MAX_LONG - l);
    printf("Suma de Kraft: %d/%d\n", kraft, 1 << MAX_LONG);
    char bits[MAX_LONG + 1];
    for (int i = 0; i < N; i++) {
        codigo_de(&k, simbolos[i], bits);
        printf("%c  %d  %s\n", simbolos[i], longitud[i], bits);
    }

    const char *mensaje = "DECADA";
    char codificado[64] = "", salida[16];
    for (const char *p = mensaje; *p; p++) {
        codigo_de(&k, *p, bits);
        strcat(codificado, bits);
    }
    decodificar(&k, codificado, salida);
    printf("%s -> %s -> %s\n", mensaje, codificado, salida);
    return 0;
}
