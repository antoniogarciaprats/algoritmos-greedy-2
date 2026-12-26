"""Ejemplo 12. Minimizar el mayor retraso: comparación de cuatro órdenes."""
from typing import NamedTuple


class Trabajo(NamedTuple):
    id: int
    duracion: int
    plazo: int


def evaluar(nombre: str, datos: list[Trabajo], clave) -> None:
    reloj = 0
    retrasos = []
    for t in sorted(datos, key=clave):              # orden estable
        reloj += t.duracion
        retrasos.append((t.id, max(0, reloj - t.plazo)))
    detalle = "".join(f" P{i}({r})" for i, r in retrasos)
    print(f"{nombre}:{detalle} -> maximo {max(r for _, r in retrasos)}")


def main() -> None:
    datos = [Trabajo(1, 4, 9), Trabajo(2, 2, 5), Trabajo(3, 5, 16),
             Trabajo(4, 3, 7), Trabajo(5, 1, 12), Trabajo(6, 3, 14)]
    evaluar("Orden de llegada", datos, lambda t: t.id)
    evaluar("Menor duracion  ", datos, lambda t: t.duracion)
    evaluar("Menor holgura   ", datos, lambda t: t.plazo - t.duracion)
    evaluar("Menor plazo     ", datos, lambda t: t.plazo)


if __name__ == "__main__":
    main()
