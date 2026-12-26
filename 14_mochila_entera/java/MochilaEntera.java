// Ejemplo 14. Mochila 0/1: el voraz deja de ser óptimo. Se compara con una
// variante corregida y con la programación dinámica.
import java.util.ArrayList;
import java.util.List;

public class MochilaEntera {
    record Objeto(int peso, int valor) { }

    static int porDensidad(Objeto a, Objeto b) {
        int r = Long.compare((long) b.valor * a.peso, (long) a.valor * b.peso);
        return r != 0 ? r : Integer.compare(a.peso, b.peso);
    }

    static int voraz(List<Objeto> v, int capacidad) {
        List<Objeto> orden = new ArrayList<>(v);
        orden.sort(MochilaEntera::porDensidad);
        int total = 0;
        for (Objeto o : orden) {
            if (o.peso() <= capacidad) {        // entero o nada
                capacidad -= o.peso();
                total += o.valor();
            }
        }
        return total;
    }

    /** Mejor entre la solución voraz y el objeto suelto más valioso que quepa. */
    static int vorazCorregido(List<Objeto> v, int capacidad) {
        int suelto = v.stream().filter(o -> o.peso() <= capacidad)
                .mapToInt(Objeto::valor).max().orElse(0);
        return Math.max(suelto, voraz(v, capacidad));
    }

    /** mejor[c]: valor máximo con capacidad c y los objetos ya tratados. */
    static int optimo(List<Objeto> v, int capacidad) {
        int[] mejor = new int[capacidad + 1];
        for (Objeto o : v) {
            for (int c = capacidad; c >= o.peso(); c--) {
                mejor[c] = Math.max(mejor[c], mejor[c - o.peso()] + o.valor());
            }
        }
        return mejor[capacidad];
    }

    static void probar(String nombre, int capacidad, int... pesoValor) {
        List<Objeto> v = new ArrayList<>();
        for (int i = 0; i < pesoValor.length; i += 2) {
            v.add(new Objeto(pesoValor[i], pesoValor[i + 1]));
        }
        System.out.printf("%s: voraz %d, corregido %d, optimo %d%n", nombre,
                voraz(v, capacidad), vorazCorregido(v, capacidad), optimo(v, capacidad));
    }

    public static void main(String[] args) {
        probar("Caso 1 (capacidad 10) ", 10, 6, 30, 5, 20, 5, 20);
        probar("Caso 2 (capacidad 100)", 100, 1, 2, 100, 100);
        probar("Caso 3 (capacidad 20) ", 20, 9, 50, 7, 35, 6, 27, 5, 24, 4, 14, 8, 38);
    }
}
