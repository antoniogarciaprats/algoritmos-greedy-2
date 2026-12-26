// Ejemplo 12. Minimizar el mayor retraso: comparación de cuatro órdenes.
import java.util.ArrayList;
import java.util.Comparator;
import java.util.List;
import java.util.function.ToIntFunction;

public class RetrasoMaximo {
    record Trabajo(int id, int duracion, int plazo) { }

    static void evaluar(String nombre, List<Trabajo> datos, ToIntFunction<Trabajo> clave) {
        List<Trabajo> t = new ArrayList<>(datos);
        t.sort(Comparator.comparingInt(clave));     // orden estable
        int reloj = 0;
        int maximo = 0;
        StringBuilder sb = new StringBuilder(nombre).append(':');
        for (Trabajo x : t) {
            reloj += x.duracion();
            int retraso = Math.max(0, reloj - x.plazo());
            maximo = Math.max(maximo, retraso);
            sb.append(" P").append(x.id()).append('(').append(retraso).append(')');
        }
        System.out.println(sb + " -> maximo " + maximo);
    }

    public static void main(String[] args) {
        List<Trabajo> datos = List.of(
                new Trabajo(1, 4, 9), new Trabajo(2, 2, 5), new Trabajo(3, 5, 16),
                new Trabajo(4, 3, 7), new Trabajo(5, 1, 12), new Trabajo(6, 3, 14));
        evaluar("Orden de llegada", datos, Trabajo::id);
        evaluar("Menor duracion  ", datos, Trabajo::duracion);
        evaluar("Menor holgura   ", datos, t -> t.plazo() - t.duracion());
        evaluar("Menor plazo     ", datos, Trabajo::plazo);
    }
}
