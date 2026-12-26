// Ejemplo 15. Montículo binario de mínimos sobre una lista.
import java.util.ArrayList;
import java.util.Collections;
import java.util.Comparator;
import java.util.List;
import java.util.NoSuchElementException;
import java.util.PriorityQueue;
import java.util.stream.Collectors;

class Monticulo<T> {
    private final List<T> dato;
    private final Comparator<? super T> orden;

    /** Construcción de Floyd en tiempo O(n): baja los nodos internos. */
    Monticulo(List<T> inicial, Comparator<? super T> orden) {
        this.dato = new ArrayList<>(inicial);
        this.orden = orden;
        for (int i = dato.size() / 2 - 1; i >= 0; i--) bajar(i);
    }

    private boolean antes(int i, int j) {
        return orden.compare(dato.get(i), dato.get(j)) < 0;
    }

    /** El elemento i asciende mientras deba ir antes que su padre. */
    private void subir(int i) {
        while (i > 0 && antes(i, (i - 1) / 2)) {
            Collections.swap(dato, i, (i - 1) / 2);
            i = (i - 1) / 2;
        }
    }

    /** El elemento i desciende mientras un hijo deba ir antes que él. */
    private void bajar(int i) {
        while (true) {
            int primero = i;
            for (int hijo = 2 * i + 1; hijo <= 2 * i + 2 && hijo < dato.size(); hijo++) {
                if (antes(hijo, primero)) primero = hijo;
            }
            if (primero == i) return;
            Collections.swap(dato, i, primero);
            i = primero;
        }
    }

    boolean estaVacio() { return dato.isEmpty(); }

    void insertar(T x) {
        dato.add(x);
        subir(dato.size() - 1);
    }

    T extraer() {
        if (dato.isEmpty()) throw new NoSuchElementException("monticulo vacio");
        T primero = dato.get(0);
        T ultimo = dato.remove(dato.size() - 1);
        if (!dato.isEmpty()) {
            dato.set(0, ultimo);
            bajar(0);
        }
        return primero;
    }

    @Override public String toString() {
        return dato.stream().map(String::valueOf).collect(Collectors.joining(" "));
    }
}

public class MonticuloBinario {
    public static void main(String[] args) {
        List<Integer> v = List.of(42, 17, 29, 8, 35, 3, 21, 14);
        Monticulo<Integer> m = new Monticulo<>(v, Comparator.naturalOrder());
        PriorityQueue<Integer> pq = new PriorityQueue<>(v);

        System.out.println("Construido : " + m);
        m.insertar(5);
        pq.add(5);
        System.out.println("Insertar 5 : " + m);
        System.out.println("Extraer    : " + m.extraer());
        pq.poll();
        System.out.println("Queda      : " + m);
        int x = m.extraer();
        System.out.println("Extraer    : " + x);
        m.insertar(x);

        // Vaciarlo produce los datos ordenados; se contrasta con PriorityQueue.
        List<Integer> salida = new ArrayList<>();
        List<Integer> esperado = new ArrayList<>();
        while (!m.estaVacio()) salida.add(m.extraer());
        while (!pq.isEmpty()) esperado.add(pq.poll());
        System.out.println("Vaciado    : " + salida.stream()
                .map(String::valueOf).collect(Collectors.joining(" ")));
        System.out.println("Contraste con la biblioteca: "
                + (salida.equals(esperado) ? "correcto" : "ERROR"));
    }
}
