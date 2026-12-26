"""Ejemplo 14. Mochila 0/1: el voraz deja de ser óptimo."""
from fractions import Fraction

Objeto = tuple[int, int]                    # (peso, valor)


def voraz(objetos: list[Objeto], capacidad: int) -> int:
    total = 0
    for peso, valor in sorted(objetos, key=lambda o: (-Fraction(o[1], o[0]), o[0])):
        if peso <= capacidad:               # entero o nada
            capacidad -= peso
            total += valor
    return total


def voraz_corregido(objetos: list[Objeto], capacidad: int) -> int:
    """Mejor entre la solución voraz y el objeto suelto más valioso que quepa."""
    suelto = max((v for p, v in objetos if p <= capacidad), default=0)
    return max(suelto, voraz(objetos, capacidad))


def optimo(objetos: list[Objeto], capacidad: int) -> int:
    """mejor[c]: valor máximo con capacidad c y los objetos ya tratados."""
    mejor = [0] * (capacidad + 1)
    for peso, valor in objetos:
        for c in range(capacidad, peso - 1, -1):
            mejor[c] = max(mejor[c], mejor[c - peso] + valor)
    return mejor[capacidad]


def main() -> None:
    casos = [
        ("Caso 1 (capacidad 10) ", [(6, 30), (5, 20), (5, 20)], 10),
        ("Caso 2 (capacidad 100)", [(1, 2), (100, 100)], 100),
        ("Caso 3 (capacidad 20) ",
         [(9, 50), (7, 35), (6, 27), (5, 24), (4, 14), (8, 38)], 20),
    ]
    for nombre, objetos, capacidad in casos:
        print(f"{nombre}: voraz {voraz(objetos, capacidad)}, "
              f"corregido {voraz_corregido(objetos, capacidad)}, "
              f"optimo {optimo(objetos, capacidad)}")


if __name__ == "__main__":
    main()
