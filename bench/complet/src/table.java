import java.util.HashMap;

public class table {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 10000;
        HashMap<Long, Long> t = new HashMap<>();
        for (long i = 0; i < n; i++) t.put(i, i * i);
        long f = System.nanoTime();
        System.out.println("RESULT:keys:" + t.size());
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}