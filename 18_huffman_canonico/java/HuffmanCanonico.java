// Ejemplo 18. Códigos de Huffman canónicos: bastan las longitudes.
import java.util.Comparator;
import java.util.List;
import java.util.Map;
import java.util.TreeMap;

public class HuffmanCanonico {
    private static final int MAX_LONG = 4;

    private final int[] cuenta = new int[MAX_LONG + 1];    // códigos por longitud
    private final int[] primero = new int[MAX_LONG + 1];   // primer código de cada una
    private final int[] inicio = new int[MAX_LONG + 1];    // su posición en orden
    private final List<Character> orden;                   // por (longitud, símbolo)

    HuffmanCanonico(Map<Character, Integer> longitudes) {
        longitudes.values().forEach(l -> cuenta[l]++);
        orden = longitudes.keySet().stream()
                .sorted(Comparator.comparing((Character c) -> longitudes.get(c))
                        .thenComparing(Comparator.naturalOrder()))
                .toList();
        for (int l = 1; l <= MAX_LONG; l++) {
            primero[l] = (primero[l - 1] + cuenta[l - 1]) << 1;
            inicio[l] = inicio[l - 1] + cuenta[l - 1];
        }
    }

    int kraft() {
        int suma = 0;
        for (int l = 1; l <= MAX_LONG; l++) suma += cuenta[l] << (MAX_LONG - l);
        return suma;
    }

    String codigo(char simbolo) {
        int pos = orden.indexOf(simbolo);
        int l = 1;
        while (pos >= inicio[l] + cuenta[l]) l++;
        int valor = primero[l] + pos - inicio[l];
        StringBuilder bits = new StringBuilder();
        for (int i = l - 1; i >= 0; i--) bits.append(valor >> i & 1);
        return bits.toString();
    }

    /** Decodifica sin árbol: solo compara el valor leído con primero[l]. */
    String decodificar(String bits) {
        StringBuilder salida = new StringBuilder();
        int valor = 0;
        int l = 0;
        for (char b : bits.toCharArray()) {
            valor = valor << 1 | (b - '0');
            l++;
            int d = valor - primero[l];
            if (d < cuenta[l]) {
                salida.append(orden.get(inicio[l] + d));
                valor = 0;
                l = 0;
            }
        }
        return salida.toString();
    }

    public static void main(String[] args) {
        Map<Character, Integer> longitudes = new TreeMap<>(
                Map.of('A', 1, 'B', 3, 'C', 3, 'D', 3, 'E', 4, 'F', 4));
        HuffmanCanonico k = new HuffmanCanonico(longitudes);
        System.out.printf("Suma de Kraft: %d/%d%n", k.kraft(), 1 << MAX_LONG);
        longitudes.forEach((s, l) ->
                System.out.printf("%c  %d  %s%n", s, l, k.codigo(s)));

        String mensaje = "DECADA";
        StringBuilder bits = new StringBuilder();
        for (char c : mensaje.toCharArray()) bits.append(k.codigo(c));
        System.out.println(mensaje + " -> " + bits + " -> " + k.decodificar(bits.toString()));
    }
}
