"""Ejemplo 11. Tareas con plazos: búsqueda lineal frente a conjuntos disjuntos."""
from collections.abc import Iterator

Tarea = tuple[int, int, int]                # (id, plazo, beneficio)


def generador(semilla: int) -> Iterator[int]:
    """Generador congruencial lineal: misma secuencia en los cuatro lenguajes."""
    while True:
        semilla = (semilla * 1103515245 + 12345) % 2147483648
        yield semilla // 65536


def con_busqueda_lineal(tareas: list[Tarea]) -> tuple[int, int]:
    ocupado = [False] * (len(tareas) + 1)
    total = consultas = 0
    for _, plazo, beneficio in tareas:
        h = plazo
        while h > 0 and ocupado[h]:
            h -= 1
            consultas += 1
        consultas += 1
        if h > 0:
            ocupado[h] = True
            total += beneficio
    return total, consultas


def con_conjuntos(tareas: list[Tarea]) -> tuple[int, int]:
    # libre[h] lleva hacia el último hueco libre <= h; 0 significa "ninguno".
    libre = list(range(len(tareas) + 1))
    total = consultas = 0
    for _, plazo, beneficio in tareas:
        h = plazo
        while libre[h] != h:
            libre[h] = libre[libre[h]]      # compresión a la mitad
            h = libre[h]
            consultas += 1
        consultas += 1
        if h > 0:
            libre[h] = h - 1                # une el hueco con el anterior
            total += beneficio
    return total, consultas


def main() -> None:
    azar = generador(2024)
    print("     n  beneficio  lineal  conjuntos")
    for n in (100, 1000, 5000):
        tareas = []
        for i in range(1, n + 1):
            plazo = n // 2 + next(azar) % (n // 2) + 1
            tareas.append((i, plazo, next(azar) % 1000 + 1))
        tareas.sort(key=lambda t: (-t[2], t[0]))
        b1, c1 = con_busqueda_lineal(tareas)
        b2, c2 = con_conjuntos(tareas)
        aviso = "" if b1 == b2 else "  ERROR"
        print(f"{n:6d} {b1:10d} {c1:7d} {c2:10d}{aviso}")


if __name__ == "__main__":
    main()
