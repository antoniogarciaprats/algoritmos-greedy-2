// Ejemplo 12. Minimizar el mayor retraso: comparación de cuatro órdenes.
#include <algorithm>
#include <functional>
#include <iostream>
#include <string>
#include <vector>

struct Trabajo { int id, duracion, plazo; };

// Recibe el vector por valor: cada llamada ordena su propia copia.
void evaluar(const std::string& nombre, std::vector<Trabajo> t,
             const std::function<int(const Trabajo&)>& clave) {
    std::stable_sort(t.begin(), t.end(), [&](const Trabajo& a, const Trabajo& b) {
        return clave(a) < clave(b);
    });
    int reloj = 0, maximo = 0;
    std::cout << nombre << ':';
    for (const auto& [id, duracion, plazo] : t) {
        reloj += duracion;
        const int retraso = std::max(0, reloj - plazo);
        maximo = std::max(maximo, retraso);
        std::cout << " P" << id << '(' << retraso << ')';
    }
    std::cout << " -> maximo " << maximo << '\n';
}

int main() {
    const std::vector<Trabajo> datos{{1, 4, 9}, {2, 2, 5},  {3, 5, 16},
                                     {4, 3, 7}, {5, 1, 12}, {6, 3, 14}};
    evaluar("Orden de llegada", datos, [](const Trabajo& t) { return t.id; });
    evaluar("Menor duracion  ", datos, [](const Trabajo& t) { return t.duracion; });
    evaluar("Menor holgura   ", datos,
            [](const Trabajo& t) { return t.plazo - t.duracion; });
    evaluar("Menor plazo     ", datos, [](const Trabajo& t) { return t.plazo; });
}
