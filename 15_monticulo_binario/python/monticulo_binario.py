"""Ejemplo 15. Montículo binario de mínimos sobre una lista."""
import heapq


class Monticulo:
    def __init__(self, inicial=()):
        """Construcción de Floyd en tiempo O(n): baja los nodos internos."""
        self.dato = list(inicial)
        for i in reversed(range(len(self.dato) // 2)):
            self._bajar(i)

    def __len__(self) -> int:
        return len(self.dato)

    def __str__(self) -> str:
        return " ".join(map(str, self.dato))

    def _subir(self, i: int) -> None:
        """El elemento i asciende mientras sea menor que su padre."""
        d = self.dato
        while i > 0 and d[i] < d[(i - 1) // 2]:
            padre = (i - 1) // 2
            d[i], d[padre] = d[padre], d[i]
            i = padre

    def _bajar(self, i: int) -> None:
        """El elemento i desciende mientras tenga un hijo menor que él."""
        d = self.dato
        while True:
            menor = i
            for hijo in (2 * i + 1, 2 * i + 2):
                if hijo < len(d) and d[hijo] < d[menor]:
                    menor = hijo
            if menor == i:
                return
            d[i], d[menor] = d[menor], d[i]
            i = menor

    def insertar(self, x) -> None:
        self.dato.append(x)
        self._subir(len(self.dato) - 1)

    def extraer(self):
        if not self.dato:
            raise IndexError("monticulo vacio")
        minimo = self.dato[0]
        ultimo = self.dato.pop()
        if self.dato:
            self.dato[0] = ultimo
            self._bajar(0)
        return minimo


def main() -> None:
    v = [42, 17, 29, 8, 35, 3, 21, 14]
    m = Monticulo(v)
    pq = list(v)
    heapq.heapify(pq)

    print("Construido :", m)
    m.insertar(5)
    heapq.heappush(pq, 5)
    print("Insertar 5 :", m)
    print("Extraer    :", m.extraer())
    heapq.heappop(pq)
    print("Queda      :", m)
    x = m.extraer()
    print("Extraer    :", x)
    m.insertar(x)

    # Vaciarlo produce los datos ordenados; se contrasta con heapq.
    salida = [m.extraer() for _ in range(len(m))]
    esperado = [heapq.heappop(pq) for _ in range(len(pq))]
    print("Vaciado    :", *salida)
    print("Contraste con la biblioteca:", "correcto" if salida == esperado else "ERROR")


if __name__ == "__main__":
    main()
