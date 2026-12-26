"""Ejemplo 10. Tareas unitarias con plazo y beneficio: huecos explícitos."""
from typing import NamedTuple


class Tarea(NamedTuple):
    id: int
    plazo: int
    beneficio: int


def main() -> None:
    tareas = [Tarea(1, 3, 45), Tarea(2, 1, 30), Tarea(3, 2, 55), Tarea(4, 3, 25),
              Tarea(5, 5, 15), Tarea(6, 2, 40), Tarea(7, 1, 35)]
    # Mayor beneficio primero; los empates se resuelven por identificador.
    tareas.sort(key=lambda t: (-t.beneficio, t.id))

    n = len(tareas)
    hueco: list[Tarea | None] = [None] * (n + 1)
    for t in tareas:
        # Con n tareas unitarias nunca hacen falta más de n huecos.
        h = min(t.plazo, n)
        while h > 0 and hueco[h] is not None:       # último hueco libre a tiempo
            h -= 1
        if h > 0:
            hueco[h] = t
        resultado = f"hueco {h}" if h > 0 else "rechazada"
        print(f"T{t.id} (plazo {t.plazo}, beneficio {t.beneficio}) -> {resultado}")

    plan = [(h, t) for h, t in enumerate(hueco) if t is not None]
    print("Plan:" + "".join(f" {h}:T{t.id}" for h, t in plan))
    print(f"Beneficio total: {sum(t.beneficio for _, t in plan)}")


if __name__ == "__main__":
    main()
