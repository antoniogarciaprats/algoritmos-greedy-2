"""Ejemplo 16. Árbol de Huffman y tabla de códigos a partir de frecuencias."""
import heapq
from dataclasses import dataclass, field
from math import ceil, log2


@dataclass(order=True)
class Nodo:
    frecuencia: int
    orden: int                              # desempate: orden de creación
    simbolo: str = field(default="", compare=False)
    izq: "Nodo | None" = field(default=None, compare=False)
    der: "Nodo | None" = field(default=None, compare=False)


def construir(frecuencias: dict[str, int]) -> Nodo:
    cola = [Nodo(f, i, s) for i, (s, f) in enumerate(frecuencias.items())]
    heapq.heapify(cola)
    orden = len(cola)
    while len(cola) > 1:                    # n - 1 fusiones
        a = heapq.heappop(cola)
        b = heapq.heappop(cola)
        suma = a.frecuencia + b.frecuencia
        print(f"Fusion: {a.frecuencia} + {b.frecuencia} = {suma}")
        heapq.heappush(cola, Nodo(suma, orden, izq=a, der=b))
        orden += 1
    return cola[0]


def codificar(nodo: Nodo, codigo: str = "") -> dict[str, str]:
    """Recorre el árbol: 0 al bajar a la izquierda y 1 a la derecha."""
    if nodo.izq is None:
        return {nodo.simbolo: codigo}
    return codificar(nodo.izq, codigo + "0") | codificar(nodo.der, codigo + "1")


def main() -> None:
    frecuencias = {"A": 40, "B": 20, "C": 15, "D": 12, "E": 8, "F": 5}
    tabla = codificar(construir(frecuencias))
    total = sum(frecuencias.values())
    for s, f in frecuencias.items():
        print(f"{s}  {f:2d}  {tabla[s]}")
    bits = sum(f / total * len(tabla[s]) for s, f in frecuencias.items())
    entropia = -sum(f / total * log2(f / total) for f in frecuencias.values())
    print(f"Longitud media: {bits:.4f} bits/simbolo")
    print(f"Entropia      : {entropia:.4f} bits/simbolo")
    print(f"Codigo fijo   : {ceil(log2(len(frecuencias))):.4f} bits/simbolo")


if __name__ == "__main__":
    main()
