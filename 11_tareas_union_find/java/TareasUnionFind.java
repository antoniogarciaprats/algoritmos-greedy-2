// Ejemplo 11. Tareas con plazos: búsqueda lineal de hueco frente a conjuntos
// disjuntos. Se cuentan las posiciones consultadas en cada versión.
import java.util.Arrays;
import java.util.Comparator;

public class TareasUnionFind {
    record Tarea(int id, int plazo, int beneficio) { }
    record Resultado(long beneficio, long consultas) { }

    private static long semilla = 2024;

    /** Generador congruencial lineal: misma secuencia en los cuatro lenguajes. */
    static int aleatorio(int limite) {
        semilla = (semilla * 1103515245L + 12345L) % 2147483648L;
        return (int) (semilla / 65536 % limite);
    }

    static Resultado conBusquedaLineal(Tarea[] tareas) {
        boolean[] ocupado = new boolean[tareas.length + 1];
        long total = 0;
        long consultas = 0;
        for (Tarea t : tareas) {
            int h = t.plazo();
            while (h > 0 && ocupado[h]) { h--; consultas++; }
            consultas++;
            if (h > 0) { ocupado[h] = true; total += t.beneficio(); }
        }
        return new Resultado(total, consultas);
    }

    static Resultado conConjuntos(Tarea[] tareas) {
        // libre[h] lleva hacia el último hueco libre <= h; 0 significa "ninguno".
        int[] libre = new int[tareas.length + 1];
        Arrays.setAll(libre, h -> h);
        long total = 0;
        long consultas = 0;
        for (Tarea t : tareas) {
            int h = t.plazo();
            while (libre[h] != h) {
                libre[h] = libre[libre[h]];     // compresión a la mitad
                h = libre[h];
                consultas++;
            }
            consultas++;
            if (h > 0) {
                libre[h] = h - 1;               // une el hueco con el anterior
                total += t.beneficio();
            }
        }
        return new Resultado(total, consultas);
    }

    public static void main(String[] args) {
        System.out.println("     n  beneficio  lineal  conjuntos");
        for (int n : new int[] {100, 1000, 5000}) {
            Tarea[] tareas = new Tarea[n];
            for (int i = 0; i < n; i++) {
                int plazo = n / 2 + aleatorio(n / 2) + 1;
                int beneficio = aleatorio(1000) + 1;
                tareas[i] = new Tarea(i + 1, plazo, beneficio);
            }
            Arrays.sort(tareas, Comparator.comparingInt(Tarea::beneficio).reversed()
                    .thenComparingInt(Tarea::id));
            Resultado a = conBusquedaLineal(tareas);
            Resultado b = conConjuntos(tareas);
            System.out.printf("%6d %10d %7d %10d%s%n", n, a.beneficio(), a.consultas(),
                    b.consultas(), a.beneficio() == b.beneficio() ? "" : "  ERROR");
        }
    }
}
