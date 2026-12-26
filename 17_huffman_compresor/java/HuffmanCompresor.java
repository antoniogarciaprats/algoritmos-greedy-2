// Ejemplo 17. Compresor y descompresor de Huffman con empaquetado de bits.
import java.nio.charset.StandardCharsets;
import java.util.ArrayList;
import java.util.BitSet;
import java.util.Comparator;
import java.util.HexFormat;
import java.util.List;
import java.util.PriorityQueue;

public class HuffmanCompresor {
    private static final int SIMBOLOS = 256;

    /** Los hijos son índices de la lista de nodos (-1 = no tiene). */
    record Nodo(long frecuencia, int izq, int der) {
        boolean esHoja() { return izq < 0; }
    }

    private final List<Nodo> nodos = new ArrayList<>();
    private final String[] tabla = new String[SIMBOLOS];
    private int raiz = -1;

    /** Las hojas ocupan los índices 0..255: el índice es el propio símbolo. */
    HuffmanCompresor(byte[] texto) {
        long[] frecuencia = new long[SIMBOLOS];
        for (byte b : texto) frecuencia[b & 0xFF]++;        // byte sin signo
        for (long f : frecuencia) nodos.add(new Nodo(f, -1, -1));
        PriorityQueue<Integer> cola = new PriorityQueue<>(
                Comparator.comparingLong((Integer i) -> nodos.get(i).frecuencia())
                        .thenComparing(Comparator.naturalOrder()));
        for (int s = 0; s < SIMBOLOS; s++) {
            if (frecuencia[s] > 0) cola.add(s);
        }
        while (cola.size() > 1) {
            int x = cola.poll();
            int y = cola.poll();
            nodos.add(new Nodo(nodos.get(x).frecuencia() + nodos.get(y).frecuencia(), x, y));
            cola.add(nodos.size() - 1);
        }
        if (!cola.isEmpty()) {
            raiz = cola.poll();
            generar(raiz, "");
        }
    }

    private void generar(int n, String codigo) {
        Nodo nodo = nodos.get(n);
        if (nodo.esHoja()) {
            tabla[n] = codigo.isEmpty() ? "0" : codigo;     // un solo símbolo
            return;
        }
        generar(nodo.izq(), codigo + '0');
        generar(nodo.der(), codigo + '1');
    }

    int contarBits(byte[] texto) {
        int bits = 0;
        for (byte b : texto) bits += tabla[b & 0xFF].length();
        return bits;
    }

    /** Los bits se colocan de más a menos significativo en cada byte. */
    byte[] comprimir(byte[] texto) {
        BitSet conjunto = new BitSet();
        int pos = 0;
        for (byte b : texto) {
            for (char c : tabla[b & 0xFF].toCharArray()) conjunto.set(pos++, c == '1');
        }
        byte[] salida = new byte[(pos + 7) / 8];
        for (int i = conjunto.nextSetBit(0); i >= 0; i = conjunto.nextSetBit(i + 1)) {
            salida[i / 8] |= (byte) (0x80 >> i % 8);
        }
        return salida;
    }

    /** Cada bit baja un nivel; al llegar a una hoja se emite el símbolo. */
    String descomprimir(byte[] datos, int bits) {
        StringBuilder texto = new StringBuilder();
        int n = raiz;
        for (int i = 0; i < bits; i++) {
            int bit = datos[i / 8] >> (7 - i % 8) & 1;
            if (!nodos.get(n).esHoja()) n = bit == 1 ? nodos.get(n).der() : nodos.get(n).izq();
            if (nodos.get(n).esHoja()) {
                texto.append((char) n);
                n = raiz;
            }
        }
        return texto.toString();
    }

    public static void main(String[] args) {
        String texto = "los algoritmos voraces deciden sin mirar atras";
        byte[] original = texto.getBytes(StandardCharsets.ISO_8859_1);
        HuffmanCompresor h = new HuffmanCompresor(original);
        int bits = h.contarBits(original);
        byte[] datos = h.comprimir(original);
        String copia = h.descomprimir(datos, bits);

        System.out.println("Original   : " + original.length + " bytes");
        System.out.println("Comprimido : " + bits + " bits -> " + datos.length + " bytes");
        System.out.println("Hexadecimal: " + HexFormat.of().formatHex(datos));
        System.out.println("Recuperado : " + copia);
        System.out.println("Resultado  : " + (texto.equals(copia) ? "identico" : "DISTINTO"));
    }
}
