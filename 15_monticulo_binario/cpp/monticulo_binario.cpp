// Ejemplo 15. Montículo binario de mínimos sobre un vector.
#include <functional>
#include <iostream>
#include <queue>
#include <string>
#include <utility>
#include <vector>

template <class T, class Compara = std::less<T>>
class Monticulo {
    std::vector<T> dato;
    Compara antes;

    // El elemento i asciende mientras deba ir antes que su padre.
    void subir(size_t i) {
        while (i > 0 && antes(dato[i], dato[(i - 1) / 2])) {
            std::swap(dato[i], dato[(i - 1) / 2]);
            i = (i - 1) / 2;
        }
    }
    // El elemento i desciende mientras un hijo deba ir antes que él.
    void bajar(size_t i) {
        for (;;) {
            size_t primero = i;
            for (size_t hijo : {2 * i + 1, 2 * i + 2})
                if (hijo < dato.size() && antes(dato[hijo], dato[primero])) primero = hijo;
            if (primero == i) return;
            std::swap(dato[i], dato[primero]);
            i = primero;
        }
    }

public:
    // Construcción de Floyd en tiempo O(n): baja los nodos internos.
    explicit Monticulo(std::vector<T> v) : dato(std::move(v)) {
        for (size_t i = dato.size() / 2; i-- > 0;) bajar(i);
    }
    bool vacio() const { return dato.empty(); }
    const std::vector<T>& contenido() const { return dato; }
    void insertar(T x) {
        dato.push_back(std::move(x));
        subir(dato.size() - 1);
    }
    T extraer() {                       // precondición: no está vacío
        T primero = std::move(dato.front());
        T ultimo = std::move(dato.back());
        dato.pop_back();
        if (!dato.empty()) {
            dato.front() = std::move(ultimo);
            bajar(0);
        }
        return primero;
    }
};

void mostrar(const std::string& texto, const std::vector<int>& v) {
    std::cout << texto;
    for (int x : v) std::cout << ' ' << x;
    std::cout << '\n';
}

int main() {
    const std::vector<int> v{42, 17, 29, 8, 35, 3, 21, 14};
    Monticulo<int> m(v);
    std::priority_queue<int, std::vector<int>, std::greater<int>> pq(v.begin(), v.end());

    mostrar("Construido :", m.contenido());
    m.insertar(5);
    pq.push(5);
    mostrar("Insertar 5 :", m.contenido());
    std::cout << "Extraer    : " << m.extraer() << '\n';
    pq.pop();
    mostrar("Queda      :", m.contenido());
    const int x = m.extraer();
    std::cout << "Extraer    : " << x << '\n';
    m.insertar(x);

    // Vaciarlo produce los datos ordenados; se contrasta con priority_queue.
    std::vector<int> salida, esperado;
    while (!m.vacio()) salida.push_back(m.extraer());
    for (; !pq.empty(); pq.pop()) esperado.push_back(pq.top());
    mostrar("Vaciado    :", salida);
    std::cout << "Contraste con la biblioteca: "
              << (salida == esperado ? "correcto" : "ERROR") << '\n';
}
