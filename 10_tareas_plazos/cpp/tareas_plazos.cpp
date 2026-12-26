// Ejemplo 10. Tareas unitarias con plazo y beneficio: huecos explícitos.
#include <algorithm>
#include <iostream>
#include <optional>
#include <vector>

struct Tarea { int id, plazo, beneficio; };

int main() {
    std::vector<Tarea> tareas{{1, 3, 45}, {2, 1, 30}, {3, 2, 55}, {4, 3, 25},
                              {5, 5, 15}, {6, 2, 40}, {7, 1, 35}};
    // Mayor beneficio primero; los empates se resuelven por identificador.
    std::sort(tareas.begin(), tareas.end(), [](const Tarea& a, const Tarea& b) {
        return a.beneficio != b.beneficio ? a.beneficio > b.beneficio : a.id < b.id;
    });

    const int n = static_cast<int>(tareas.size());
    std::vector<std::optional<int>> hueco(n + 1);   // vacío = hueco libre
    int total = 0;
    for (const auto& [id, plazo, beneficio] : tareas) {
        std::cout << 'T' << id << " (plazo " << plazo << ", beneficio "
                  << beneficio << ") -> ";
        // Con n tareas unitarias nunca hacen falta más de n huecos.
        int h = std::min(plazo, n);
        while (h > 0 && hueco[h]) --h;              // último hueco libre a tiempo
        if (h > 0) {
            hueco[h] = id;
            total += beneficio;
            std::cout << "hueco " << h << '\n';
        } else {
            std::cout << "rechazada\n";
        }
    }
    std::cout << "Plan:";
    for (int h = 1; h <= n; ++h)
        if (hueco[h]) std::cout << ' ' << h << ":T" << *hueco[h];
    std::cout << "\nBeneficio total: " << total << '\n';
}
