// Ejemplo 13. Mochila fraccionaria: se admite tomar parte de un objeto.
#include <algorithm>
#include <cstdio>
#include <string>
#include <vector>

struct Objeto { std::string nombre; int peso, valor; };

int main() {
    std::vector<Objeto> v{{"Arroz", 20, 60},  {"Cacao", 8, 96},   {"Canela", 4, 64},
                          {"Nueces", 10, 90}, {"Harina", 15, 30}, {"Vainilla", 5, 70}};
    // Compara valor/peso sin dividir: va/pa > vb/pb  <=>  va*pb > vb*pa.
    std::sort(v.begin(), v.end(), [](const Objeto& a, const Objeto& b) {
        return 1LL * a.valor * b.peso > 1LL * b.valor * a.peso;
    });

    const int capacidad = 35;
    int libre = capacidad;
    double total = 0.0;
    for (const auto& [nombre, peso, valor] : v) {
        if (libre == 0) break;
        const int cantidad = std::min(peso, libre);
        const double parcial = static_cast<double>(valor) * cantidad / peso;
        libre -= cantidad;
        total += parcial;
        std::printf("%-8s %2d de %2d kg (%5.2f eur/kg) = %6.2f eur\n", nombre.c_str(),
                    cantidad, peso, static_cast<double>(valor) / peso, parcial);
    }
    std::printf("Peso cargado: %d kg\n", capacidad - libre);
    std::printf("Valor total: %.2f eur\n", total);
}
