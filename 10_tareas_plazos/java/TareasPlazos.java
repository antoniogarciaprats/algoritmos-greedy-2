// Ejemplo 10. Tareas unitarias con plazo y beneficio: huecos explícitos.
import java.util.Arrays;
import java.util.Comparator;

public class TareasPlazos {
    record Tarea(int id, int plazo, int beneficio) { }

    public static void main(String[] args) {
        Tarea[] tareas = {
            new Tarea(1, 3, 45), new Tarea(2, 1, 30), new Tarea(3, 2, 55),
            new Tarea(4, 3, 25), new Tarea(5, 5, 15), new Tarea(6, 2, 40),
            new Tarea(7, 1, 35)};
        // Mayor beneficio primero; los empates se resuelven por identificador.
        Arrays.sort(tareas, Comparator.comparingInt(Tarea::beneficio).reversed()
                .thenComparingInt(Tarea::id));

        int n = tareas.length;
        Tarea[] hueco = new Tarea[n + 1];           // null = hueco libre
        int total = 0;
        for (Tarea t : tareas) {
            // Con n tareas unitarias nunca hacen falta más de n huecos.
            int h = Math.min(t.plazo(), n);
            while (h > 0 && hueco[h] != null) h--;  // último hueco libre a tiempo
            String resultado = "rechazada";
            if (h > 0) {
                hueco[h] = t;
                total += t.beneficio();
                resultado = "hueco " + h;
            }
            System.out.printf("T%d (plazo %d, beneficio %d) -> %s%n",
                    t.id(), t.plazo(), t.beneficio(), resultado);
        }
        StringBuilder plan = new StringBuilder("Plan:");
        for (int h = 1; h <= n; h++) {
            if (hueco[h] != null) plan.append(" " + h + ":T" + hueco[h].id());
        }
        System.out.println(plan);
        System.out.println("Beneficio total: " + total);
    }
}
