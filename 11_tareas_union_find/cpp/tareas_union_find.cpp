// Ejemplo 11. Tareas con plazos: búsqueda lineal de hueco frente a conjuntos
// disjuntos. Se cuentan las posiciones consultadas en cada versión.
#include <algorithm>
#include <cstdint>
#include <cstdio>
#include <numeric>
#include <utility>
#include <vector>

struct Tarea { int id, plazo, beneficio; };
using Resultado = std::pair<long long, long long>;      // (beneficio, consultas)

// Generador congruencial lineal: misma secuencia en los cuatro lenguajes.
class Generador {
    std::uint64_t semilla;
public:
    explicit Generador(std::uint64_t s) : semilla(s) {}
    int operator()(int limite) {
        semilla = (semilla * 1103515245u + 12345u) % 2147483648u;
        return static_cast<int>(semilla / 65536u % static_cast<std::uint64_t>(limite));
    }
};

Resultado con_busqueda_lineal(const std::vector<Tarea>& tareas) {
    std::vector<char> ocupado(tareas.size() + 1, 0);
    long long total = 0, consultas = 0;
    for (const auto& t : tareas) {
        int h = t.plazo;
        while (h > 0 && ocupado[h]) { --h; ++consultas; }
        ++consultas;
        if (h > 0) { ocupado[h] = 1; total += t.beneficio; }
    }
    return {total, consultas};
}

Resultado con_conjuntos(const std::vector<Tarea>& tareas) {
    // libre[h] lleva hacia el último hueco libre <= h; 0 significa "ninguno".
    std::vector<int> libre(tareas.size() + 1);
    std::iota(libre.begin(), libre.end(), 0);
    long long total = 0, consultas = 0;
    auto buscar = [&](int h) {
        while (libre[h] != h) {
            h = libre[h] = libre[libre[h]];     // compresión a la mitad
            ++consultas;
        }
        ++consultas;
        return h;
    };
    for (const auto& t : tareas) {
        if (const int h = buscar(t.plazo); h > 0) {
            libre[h] = h - 1;                   // une el hueco con el anterior
            total += t.beneficio;
        }
    }
    return {total, consultas};
}

int main() {
    Generador aleatorio(2024);
    std::printf("     n  beneficio  lineal  conjuntos\n");
    for (int n : {100, 1000, 5000}) {
        std::vector<Tarea> tareas;
        for (int i = 1; i <= n; ++i) {
            const int plazo = n / 2 + aleatorio(n / 2) + 1;
            const int beneficio = aleatorio(1000) + 1;
            tareas.push_back({i, plazo, beneficio});
        }
        std::sort(tareas.begin(), tareas.end(), [](const Tarea& a, const Tarea& b) {
            return a.beneficio != b.beneficio ? a.beneficio > b.beneficio : a.id < b.id;
        });
        const auto [b1, c1] = con_busqueda_lineal(tareas);
        const auto [b2, c2] = con_conjuntos(tareas);
        std::printf("%6d %10lld %7lld %10lld%s\n", n, b1, c1, c2, b1 == b2 ? "" : "  ERROR");
    }
}
