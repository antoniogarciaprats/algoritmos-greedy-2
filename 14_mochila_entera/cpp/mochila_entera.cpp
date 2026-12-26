// Ejemplo 14. Mochila 0/1: el voraz deja de ser óptimo. Se compara con una
// variante corregida y con la programación dinámica.
#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

struct Objeto { int peso, valor; };

int voraz(std::vector<Objeto> v, int capacidad) {      // copia: se va a ordenar
    std::sort(v.begin(), v.end(), [](const Objeto& a, const Objeto& b) {
        const long long izq = 1LL * a.valor * b.peso, der = 1LL * b.valor * a.peso;
        return izq != der ? izq > der : a.peso < b.peso;
    });
    int total = 0;
    for (const auto& [peso, valor] : v) {
        if (peso <= capacidad) {                       // entero o nada
            capacidad -= peso;
            total += valor;
        }
    }
    return total;
}

// Mejor entre la solución voraz y el objeto suelto más valioso que quepa.
int voraz_corregido(const std::vector<Objeto>& v, int capacidad) {
    int suelto = 0;
    for (const auto& o : v)
        if (o.peso <= capacidad) suelto = std::max(suelto, o.valor);
    return std::max(suelto, voraz(v, capacidad));
}

// mejor[c]: valor máximo con capacidad c y los objetos ya tratados.
int optimo(const std::vector<Objeto>& v, int capacidad) {
    std::vector<int> mejor(capacidad + 1, 0);
    for (const auto& [peso, valor] : v)
        for (int c = capacidad; c >= peso; --c)
            mejor[c] = std::max(mejor[c], mejor[c - peso] + valor);
    return mejor[capacidad];
}

void probar(const std::string& nombre, const std::vector<Objeto>& v, int capacidad) {
    std::cout << nombre << ": voraz " << voraz(v, capacidad) << ", corregido "
              << voraz_corregido(v, capacidad) << ", optimo "
              << optimo(v, capacidad) << '\n';
}

int main() {
    probar("Caso 1 (capacidad 10) ", {{6, 30}, {5, 20}, {5, 20}}, 10);
    probar("Caso 2 (capacidad 100)", {{1, 2}, {100, 100}}, 100);
    probar("Caso 3 (capacidad 20) ",
           {{9, 50}, {7, 35}, {6, 27}, {5, 24}, {4, 14}, {8, 38}}, 20);
}
