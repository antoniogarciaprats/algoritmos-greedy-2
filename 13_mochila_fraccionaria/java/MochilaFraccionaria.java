// Ejemplo 13. Mochila fraccionaria: se admite tomar parte de un objeto.
import java.util.Arrays;
import java.util.Locale;

public class MochilaFraccionaria {
    record Objeto(String nombre, int peso, int valor) {
        /** Mayor densidad primero: va/pa > vb/pb equivale a va*pb > vb*pa. */
        static int porDensidad(Objeto a, Objeto b) {
            return Long.compare((long) b.valor * a.peso, (long) a.valor * b.peso);
        }
    }

    public static void main(String[] args) {
        Objeto[] v = {
            new Objeto("Arroz", 20, 60), new Objeto("Cacao", 8, 96),
            new Objeto("Canela", 4, 64), new Objeto("Nueces", 10, 90),
            new Objeto("Harina", 15, 30), new Objeto("Vainilla", 5, 70)};
        Arrays.sort(v, Objeto::porDensidad);

        final int capacidad = 35;
        int libre = capacidad;
        double total = 0.0;
        for (Objeto o : v) {
            if (libre == 0) break;
            int cantidad = Math.min(o.peso(), libre);
            double parcial = (double) o.valor() * cantidad / o.peso();
            libre -= cantidad;
            total += parcial;
            System.out.printf(Locale.ROOT, "%-8s %2d de %2d kg (%5.2f eur/kg) = %6.2f eur%n",
                    o.nombre(), cantidad, o.peso(), (double) o.valor() / o.peso(), parcial);
        }
        System.out.printf("Peso cargado: %d kg%n", capacidad - libre);
        System.out.printf(Locale.ROOT, "Valor total: %.2f eur%n", total);
    }
}
