// Ejemplo 17. Compresor y descompresor de Huffman con empaquetado de bits.
#include <array>
#include <cstdint>
#include <functional>
#include <iomanip>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

class Huffman {
    static constexpr int SIMBOLOS = 256;
    // El árbol se guarda en un vector; los hijos son índices (-1 = no tiene).
    struct Nodo { long frecuencia = 0; int izq = -1, der = -1; };
    std::vector<Nodo> nodo;
    std::array<std::string, SIMBOLOS> tabla;
    int raiz = -1;

    bool es_hoja(int n) const { return nodo[n].izq < 0; }

    void generar(int n, const std::string& codigo) {
        if (es_hoja(n)) {
            tabla[n] = codigo.empty() ? "0" : codigo;   // texto de un solo símbolo
            return;
        }
        generar(nodo[n].izq, codigo + '0');
        generar(nodo[n].der, codigo + '1');
    }

public:
    // Las hojas ocupan los índices 0..255: el índice es el propio símbolo.
    explicit Huffman(const std::string& texto) : nodo(SIMBOLOS) {
        for (unsigned char c : texto) ++nodo[c].frecuencia;
        using Entrada = std::pair<long, int>;           // (frecuencia, índice)
        std::priority_queue<Entrada, std::vector<Entrada>, std::greater<>> cola;
        for (int s = 0; s < SIMBOLOS; ++s)
            if (nodo[s].frecuencia > 0) cola.emplace(nodo[s].frecuencia, s);
        while (cola.size() > 1) {
            const auto [fx, x] = cola.top(); cola.pop();
            const auto [fy, y] = cola.top(); cola.pop();
            nodo.push_back({fx + fy, x, y});
            cola.emplace(fx + fy, static_cast<int>(nodo.size()) - 1);
        }
        if (!cola.empty()) {
            raiz = cola.top().second;
            generar(raiz, "");
        }
    }

    // Los bits se colocan de más a menos significativo dentro de cada byte.
    std::pair<std::vector<std::uint8_t>, size_t> comprimir(const std::string& texto) const {
        std::vector<std::uint8_t> salida;
        size_t bits = 0;
        for (unsigned char c : texto) {
            for (char b : tabla[c]) {
                if (bits % 8 == 0) salida.push_back(0);
                const unsigned mascara = 0x80u >> bits % 8;
                if (b == '1') salida.back() = static_cast<std::uint8_t>(salida.back() | mascara);
                ++bits;
            }
        }
        return {salida, bits};
    }

    // Cada bit baja un nivel; al llegar a una hoja se emite el símbolo.
    std::string descomprimir(const std::vector<std::uint8_t>& datos, size_t bits) const {
        std::string texto;
        int n = raiz;
        for (size_t i = 0; i < bits; ++i) {
            const bool bit = datos[i / 8] >> (7 - i % 8) & 1;
            if (!es_hoja(n)) n = bit ? nodo[n].der : nodo[n].izq;
            if (es_hoja(n)) {
                texto += static_cast<char>(n);
                n = raiz;
            }
        }
        return texto;
    }
};

int main() {
    const std::string texto = "los algoritmos voraces deciden sin mirar atras";
    const Huffman h(texto);
    const auto [datos, bits] = h.comprimir(texto);
    const std::string copia = h.descomprimir(datos, bits);

    std::cout << "Original   : " << texto.size() << " bytes\n";
    std::cout << "Comprimido : " << bits << " bits -> " << datos.size() << " bytes\n";
    std::cout << "Hexadecimal: " << std::hex << std::setfill('0');
    for (auto b : datos) std::cout << std::setw(2) << static_cast<int>(b);
    std::cout << std::dec << "\nRecuperado : " << copia << '\n';
    std::cout << "Resultado  : " << (texto == copia ? "identico" : "DISTINTO") << '\n';
}
