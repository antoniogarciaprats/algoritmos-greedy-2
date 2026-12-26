// Ejemplo 18. Códigos de Huffman canónicos: bastan las longitudes.
#include <algorithm>
#include <array>
#include <iostream>
#include <map>
#include <string>

constexpr int MAX_LONG = 4;

class Canonico {
    std::array<int, MAX_LONG + 1> cuenta{};    // cuántos códigos de cada longitud
    std::array<int, MAX_LONG + 1> primero{};   // primer código de cada longitud
    std::array<int, MAX_LONG + 1> inicio{};    // su posición en orden
    std::string orden;                         // símbolos por (longitud, símbolo)

public:
    explicit Canonico(const std::map<char, int>& longitudes) {
        for (const auto& [s, l] : longitudes) {
            ++cuenta[l];
            orden += s;
        }
        // El orden estable conserva el alfabético dentro de cada longitud.
        std::stable_sort(orden.begin(), orden.end(), [&](char a, char b) {
            return longitudes.at(a) < longitudes.at(b);
        });
        for (int l = 1; l <= MAX_LONG; ++l) {
            primero[l] = (primero[l - 1] + cuenta[l - 1]) << 1;
            inicio[l] = inicio[l - 1] + cuenta[l - 1];
        }
    }
    int kraft() const {
        int suma = 0;
        for (int l = 1; l <= MAX_LONG; ++l) suma += cuenta[l] << (MAX_LONG - l);
        return suma;
    }
    std::string codigo(char simbolo) const {
        const int pos = static_cast<int>(orden.find(simbolo));
        int l = 1;
        while (pos >= inicio[l] + cuenta[l]) ++l;
        const int valor = primero[l] + pos - inicio[l];
        std::string bits;
        for (int i = l - 1; i >= 0; --i) bits += (valor >> i & 1) ? '1' : '0';
        return bits;
    }
    // Decodifica sin árbol: solo compara el valor leído con primero[l].
    std::string decodificar(const std::string& bits) const {
        std::string salida;
        int valor = 0, l = 0;
        for (char b : bits) {
            valor = valor << 1 | (b - '0');
            ++l;
            if (const int d = valor - primero[l]; d < cuenta[l]) {
                salida += orden[inicio[l] + d];
                valor = l = 0;
            }
        }
        return salida;
    }
};

int main() {
    const std::map<char, int> longitudes{{'A', 1}, {'B', 3}, {'C', 3},
                                         {'D', 3}, {'E', 4}, {'F', 4}};
    const Canonico k(longitudes);
    std::cout << "Suma de Kraft: " << k.kraft() << '/' << (1 << MAX_LONG) << '\n';
    for (const auto& [s, l] : longitudes)
        std::cout << s << "  " << l << "  " << k.codigo(s) << '\n';

    const std::string mensaje = "DECADA";
    std::string bits;
    for (char c : mensaje) bits += k.codigo(c);
    std::cout << mensaje << " -> " << bits << " -> " << k.decodificar(bits) << '\n';
}
