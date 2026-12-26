"""Ejemplo 18. Códigos de Huffman canónicos: bastan las longitudes."""


class Canonico:
    def __init__(self, longitudes: dict[str, int]):
        self.maximo = max(longitudes.values())
        # Símbolos ordenados por (longitud, símbolo).
        self.orden = sorted(longitudes, key=lambda s: (longitudes[s], s))
        self.cuenta = [0] * (self.maximo + 1)       # códigos por longitud
        for longitud in longitudes.values():
            self.cuenta[longitud] += 1
        self.primero = [0] * (self.maximo + 1)      # primer código de cada una
        self.inicio = [0] * (self.maximo + 1)       # su posición en orden
        for l in range(1, self.maximo + 1):
            self.primero[l] = (self.primero[l - 1] + self.cuenta[l - 1]) << 1
            self.inicio[l] = self.inicio[l - 1] + self.cuenta[l - 1]

    def kraft(self) -> int:
        return sum(c << (self.maximo - l) for l, c in enumerate(self.cuenta) if l > 0)

    def codigo(self, simbolo: str) -> str:
        pos = self.orden.index(simbolo)
        l = 1
        while pos >= self.inicio[l] + self.cuenta[l]:
            l += 1
        return format(self.primero[l] + pos - self.inicio[l], f"0{l}b")

    def decodificar(self, bits: str) -> str:
        """Decodifica sin árbol: solo compara el valor leído con primero[l]."""
        salida = []
        valor = l = 0
        for b in bits:
            valor = valor << 1 | int(b)
            l += 1
            d = valor - self.primero[l]
            if d < self.cuenta[l]:
                salida.append(self.orden[self.inicio[l] + d])
                valor = l = 0
        return "".join(salida)


def main() -> None:
    longitudes = {"A": 1, "B": 3, "C": 3, "D": 3, "E": 4, "F": 4}
    k = Canonico(longitudes)
    print(f"Suma de Kraft: {k.kraft()}/{1 << k.maximo}")
    for s, l in longitudes.items():
        print(f"{s}  {l}  {k.codigo(s)}")

    mensaje = "DECADA"
    bits = "".join(k.codigo(c) for c in mensaje)
    print(f"{mensaje} -> {bits} -> {k.decodificar(bits)}")


if __name__ == "__main__":
    main()
