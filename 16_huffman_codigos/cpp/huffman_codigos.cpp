// Ejemplo 16. Árbol de Huffman y tabla de códigos a partir de frecuencias.
#include <cmath>
#include <cstdio>
#include <map>
#include <memory>
#include <queue>
#include <string>
#include <utility>
#include <vector>

struct Nodo {
    int frecuencia;
    int orden;                          // desempate: orden de creación
    char simbolo;                       // solo significativo en las hojas
    std::shared_ptr<Nodo> izq, der;
};
using Arbol = std::shared_ptr<Nodo>;

// priority_queue es de máximos: "a va después que b" la convierte en mínimos.
struct VaDespues {
    bool operator()(const Arbol& a, const Arbol& b) const {
        if (a->frecuencia != b->frecuencia) return a->frecuencia > b->frecuencia;
        return a->orden > b->orden;
    }
};

Arbol construir(const std::map<char, int>& frecuencias) {
    std::priority_queue<Arbol, std::vector<Arbol>, VaDespues> cola;
    int orden = 0;
    for (const auto& [simbolo, f] : frecuencias)
        cola.push(std::make_shared<Nodo>(Nodo{f, orden++, simbolo, nullptr, nullptr}));
    auto extraer = [&cola] {
        Arbol x = cola.top();
        cola.pop();
        return x;
    };
    while (cola.size() > 1) {           // n - 1 fusiones
        Arbol a = extraer(), b = extraer();
        const int suma = a->frecuencia + b->frecuencia;
        std::printf("Fusion: %d + %d = %d\n", a->frecuencia, b->frecuencia, suma);
        cola.push(std::make_shared<Nodo>(Nodo{suma, orden++, 0, a, b}));
    }
    return extraer();
}

// Recorre el árbol: 0 al bajar a la izquierda y 1 al bajar a la derecha.
void codificar(const Arbol& n, const std::string& codigo, std::map<char, std::string>& tabla) {
    if (!n->izq) {
        tabla[n->simbolo] = codigo;
        return;
    }
    codificar(n->izq, codigo + '0', tabla);
    codificar(n->der, codigo + '1', tabla);
}

int main() {
    const std::map<char, int> frecuencias{{'A', 40}, {'B', 20}, {'C', 15},
                                          {'D', 12}, {'E', 8},  {'F', 5}};
    std::map<char, std::string> tabla;
    codificar(construir(frecuencias), "", tabla);

    int total = 0;
    for (const auto& [s, f] : frecuencias) total += f;
    double bits = 0.0, entropia = 0.0;
    for (const auto& [s, f] : frecuencias) {
        const double p = static_cast<double>(f) / total;
        std::printf("%c  %2d  %s\n", s, f, tabla[s].c_str());
        bits += p * static_cast<double>(tabla[s].size());
        entropia -= p * std::log2(p);
    }
    std::printf("Longitud media: %.4f bits/simbolo\n", bits);
    std::printf("Entropia      : %.4f bits/simbolo\n", entropia);
    std::printf("Codigo fijo   : %.4f bits/simbolo\n",
                std::ceil(std::log2(static_cast<double>(frecuencias.size()))));
}
