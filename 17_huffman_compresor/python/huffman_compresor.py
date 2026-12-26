"""Ejemplo 17. Compresor y descompresor de Huffman con empaquetado de bits."""
import heapq
from collections import Counter

# Un árbol es un entero (hoja con el código del símbolo) o una tupla (izq, der).
Arbol = int | tuple


def construir(datos: bytes) -> Arbol:
    # Entradas (frecuencia, orden, árbol): el orden evita comparar árboles.
    cola = [(f, s, s) for s, f in Counter(datos).items()]
    heapq.heapify(cola)
    orden = 256
    while len(cola) > 1:
        fx, _, x = heapq.heappop(cola)
        fy, _, y = heapq.heappop(cola)
        heapq.heappush(cola, (fx + fy, orden, (x, y)))
        orden += 1
    return cola[0][2]


def tabla_codigos(arbol: Arbol, codigo: str = "") -> dict[int, str]:
    if isinstance(arbol, int):
        return {arbol: codigo or "0"}       # "0" si solo hay un símbolo
    izq, der = arbol
    return tabla_codigos(izq, codigo + "0") | tabla_codigos(der, codigo + "1")


def comprimir(datos: bytes, tabla: dict[int, str]) -> tuple[bytes, int]:
    """Los bits se colocan de más a menos significativo en cada byte."""
    bits = "".join(tabla[b] for b in datos)
    relleno = bits.ljust((len(bits) + 7) // 8 * 8, "0")
    salida = bytes(int(relleno[i:i + 8], 2) for i in range(0, len(relleno), 8))
    return salida, len(bits)


def descomprimir(datos: bytes, num_bits: int, arbol: Arbol) -> bytes:
    """Cada bit baja un nivel; al llegar a una hoja se emite el símbolo."""
    salida = bytearray()
    nodo = arbol
    for i in range(num_bits):
        bit = datos[i // 8] >> (7 - i % 8) & 1
        if not isinstance(nodo, int):
            nodo = nodo[bit]
        if isinstance(nodo, int):
            salida.append(nodo)
            nodo = arbol
    return bytes(salida)


def main() -> None:
    texto = "los algoritmos voraces deciden sin mirar atras"
    original = texto.encode("latin-1")
    arbol = construir(original)
    datos, bits = comprimir(original, tabla_codigos(arbol))
    copia = descomprimir(datos, bits, arbol).decode("latin-1")

    print(f"Original   : {len(original)} bytes")
    print(f"Comprimido : {bits} bits -> {len(datos)} bytes")
    print(f"Hexadecimal: {datos.hex()}")
    print(f"Recuperado : {copia}")
    print(f"Resultado  : {'identico' if texto == copia else 'DISTINTO'}")


if __name__ == "__main__":
    main()
