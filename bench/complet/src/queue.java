import java.util.LinkedList;
import java.util.Queue;

public class queue {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 10000;
        Queue<Long> q = new LinkedList<>();
        for (long i = 0; i < n; i++) q.add(i);
        for (long i = 0; i < n; i++) q.poll();
        long f = System.nanoTime();
        System.out.println("RESULT:done");
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}