/* Ejemplo 17. Compresor y descompresor de Huffman con empaquetado de bits. */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define SIMBOLOS 256
#define MAX_NODOS (2 * SIMBOLOS - 1)

/* El árbol se guarda en un vector; los hijos son índices (-1 = no tiene). */
typedef struct { long frecuencia; int izq, der; } Nodo;
typedef struct { Nodo nodo[MAX_NODOS]; int raiz; } Arbol;

static int menor(const Arbol *a, int x, int y) {
    if (a->nodo[x].frecuencia != a->nodo[y].frecuencia)
        return a->nodo[x].frecuencia < a->nodo[y].frecuencia;
    return x < y;                       /* el índice resuelve los empates */
}

static void insertar(const Arbol *a, int h[], int *tam, int x) {
    int i = (*tam)++;
    for (; i > 0 && menor(a, x, h[(i - 1) / 2]); i = (i - 1) / 2) h[i] = h[(i - 1) / 2];
    h[i] = x;
}

static int extraer(const Arbol *a, int h[], int *tam) {
    int minimo = h[0], x = h[--(*tam)], i = 0;
    for (int c = 1; c < *tam; c = 2 * i + 1) {
        if (c + 1 < *tam && menor(a, h[c + 1], h[c])) c++;
        if (!menor(a, h[c], x)) break;
        h[i] = h[c];
        i = c;
    }
    h[i] = x;
    return minimo;
}

/* Las hojas ocupan los índices 0..255: el índice es el propio símbolo. */
static void construir(Arbol *a, const unsigned char *texto, size_t n) {
    int h[SIMBOLOS], tam = 0, siguiente = SIMBOLOS;
    for (int i = 0; i < MAX_NODOS; i++) a->nodo[i] = (Nodo){0, -1, -1};
    for (size_t i = 0; i < n; i++) a->nodo[texto[i]].frecuencia++;
    for (int s = 0; s < SIMBOLOS; s++) {
        if (a->nodo[s].frecuencia > 0) insertar(a, h, &tam, s);
    }
    while (tam > 1) {
        int x = extraer(a, h, &tam), y = extraer(a, h, &tam);
        a->nodo[siguiente] = (Nodo){a->nodo[x].frecuencia + a->nodo[y].frecuencia, x, y};
        insertar(a, h, &tam, siguiente++);
    }
    a->raiz = h[0];
}

static void tabla_codigos(const Arbol *a, int n, char *codigo, int nivel,
                          char tabla[][SIMBOLOS]) {
    if (a->nodo[n].izq < 0) {
        if (nivel == 0) codigo[nivel++] = '0';      /* texto de un solo símbolo */
        codigo[nivel] = '\0';
        strcpy(tabla[n], codigo);
        return;
    }
    codigo[nivel] = '0';
    tabla_codigos(a, a->nodo[n].izq, codigo, nivel + 1, tabla);
    codigo[nivel] = '1';
    tabla_codigos(a, a->nodo[n].der, codigo, nivel + 1, tabla);
}

int main(void) {
    const char *texto = "los algoritmos voraces deciden sin mirar atras";
    const size_t n = strlen(texto);
    static Arbol arbol;
    static char tabla[SIMBOLOS][SIMBOLOS];
    char codigo[SIMBOLOS];
    construir(&arbol, (const unsigned char *)texto, n);
    tabla_codigos(&arbol, arbol.raiz, codigo, 0, tabla);

    /* Compresión: los bits se colocan de más a menos significativo. */
    size_t bits = 0;
    for (size_t i = 0; i < n; i++) bits += strlen(tabla[(unsigned char)texto[i]]);
    size_t bytes = (bits + 7) / 8;
    unsigned char *salida = calloc(bytes, 1);
    char *copia = malloc(n + 1);
    if (salida == NULL || copia == NULL) return EXIT_FAILURE;
    size_t pos = 0;
    for (size_t i = 0; i < n; i++) {
        for (const char *c = tabla[(unsigned char)texto[i]]; *c; c++, pos++) {
            if (*c == '1') salida[pos / 8] |= (unsigned char)(0x80u >> (pos % 8));
        }
    }

    /* Descompresión: cada bit baja un nivel; en una hoja se emite el símbolo. */
    pos = 0;
    for (size_t i = 0; i < n; i++) {
        int nodo = arbol.raiz;
        do {
            int bit = salida[pos / 8] >> (7 - pos % 8) & 1;
            pos++;
            if (arbol.nodo[nodo].izq >= 0)
                nodo = bit ? arbol.nodo[nodo].der : arbol.nodo[nodo].izq;
        } while (arbol.nodo[nodo].izq >= 0);
        copia[i] = (char)nodo;
    }
    copia[n] = '\0';

    printf("Original   : %zu bytes\n", n);
    printf("Comprimido : %zu bits -> %zu bytes\n", bits, bytes);
    printf("Hexadecimal: ");
    for (size_t i = 0; i < bytes; i++) printf("%02x", salida[i]);
    printf("\nRecuperado : %s\n", copia);
    printf("Resultado  : %s\n", strcmp(texto, copia) == 0 ? "identico" : "DISTINTO");
    free(salida);
    free(copia);
    return 0;
}
