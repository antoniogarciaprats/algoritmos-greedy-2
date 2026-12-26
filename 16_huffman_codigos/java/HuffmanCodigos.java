// Ejemplo 16. Árbol de Huffman y tabla de códigos a partir de frecuencias.
import java.util.Comparator;
import java.util.Locale;
import java.util.Map;
import java.util.PriorityQueue;
import java.util.TreeMap;

public class HuffmanCodigos {

    /** Árbol binario: una hoja lleva símbolo; un nodo interno, dos hijos. */
    record Nodo(int frecuencia, int orden, char simbolo, Nodo izq, Nodo der) {
        boolean esHoja() { return izq == null; }
    }

    static Nodo construir(Map<Character, Integer> frecuencias) {
        PriorityQueue<Nodo> cola = new PriorityQueue<>(
                Comparator.comparingInt(Nodo::frecuencia).thenComparingInt(Nodo::orden));
        int orden = 0;
        for (Map.Entry<Character, Integer> e : frecuencias.entrySet()) {
            cola.add(new Nodo(e.getValue(), orden++, e.getKey(), null, null));
        }
        while (cola.size() > 1) {               // n - 1 fusiones
            Nodo a = cola.poll();
            Nodo b = cola.poll();
            int suma = a.frecuencia() + b.frecuencia();
            System.out.printf("Fusion: %d + %d = %d%n",
                    a.frecuencia(), b.frecuencia(), suma);
            cola.add(new Nodo(suma, orden++, '\0', a, b));
        }
        return cola.poll();
    }

    /** Recorre el árbol: 0 al bajar a la izquierda y 1 a la derecha. */
    static void codificar(Nodo n, String codigo, Map<Character, String> tabla) {
        if (n.esHoja()) {
            tabla.put(n.simbolo(), codigo);
            return;
        }
        codificar(n.izq(), codigo + '0', tabla);
        codificar(n.der(), codigo + '1', tabla);
    }

    static double log2(double x) { return Math.log(x) / Math.log(2); }

    public static void main(String[] args) {
        Map<Character, Integer> frecuencias = new TreeMap<>(
                Map.of('A', 40, 'B', 20, 'C', 15, 'D', 12, 'E', 8, 'F', 5));
        Map<Character, String> tabla = new TreeMap<>();
        codificar(construir(frecuencias), "", tabla);

        int total = frecuencias.values().stream().mapToInt(Integer::intValue).sum();
        double bits = 0.0;
        double entropia = 0.0;
        for (Map.Entry<Character, String> e : tabla.entrySet()) {
            int f = frecuencias.get(e.getKey());
            double p = (double) f / total;
            System.out.printf("%c  %2d  %s%n", e.getKey(), f, e.getValue());
            bits += p * e.getValue().length();
            entropia -= p * log2(p);
        }
        System.out.printf(Locale.ROOT, "Longitud media: %.4f bits/simbolo%n", bits);
        System.out.printf(Locale.ROOT, "Entropia      : %.4f bits/simbolo%n", entropia);
        System.out.printf(Locale.ROOT, "Codigo fijo   : %.4f bits/simbolo%n",
                Math.ceil(log2(frecuencias.size())));
    }
}
