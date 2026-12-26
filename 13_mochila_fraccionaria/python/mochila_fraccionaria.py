"""Ejemplo 13. Mochila fraccionaria: se admite tomar parte de un objeto."""
from fractions import Fraction


def main() -> None:
    objetos = [("Arroz", 20, 60), ("Cacao", 8, 96), ("Canela", 4, 64),
               ("Nueces", 10, 90), ("Harina", 15, 30), ("Vainilla", 5, 70)]
    # Fraction representa el cociente valor/peso de forma exacta.
    objetos.sort(key=lambda o: Fraction(o[2], o[1]), reverse=True)

    capacidad = libre = 35
    total = Fraction(0)
    for nombre, peso, valor in objetos:
        if libre == 0:
            break
        cantidad = min(peso, libre)
        parcial = Fraction(valor * cantidad, peso)
        libre -= cantidad
        total += parcial
        print(f"{nombre:8s} {cantidad:2d} de {peso:2d} kg "
              f"({valor / peso:5.2f} eur/kg) = {float(parcial):6.2f} eur")
    print(f"Peso cargado: {capacidad - libre} kg")
    print(f"Valor total: {float(total):.2f} eur")


if __name__ == "__main__":
    main()
