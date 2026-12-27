import java.util.ArrayList;

public class liste {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 100000;
        ArrayList<Long> l = new ArrayList<>();
        for (long i = 0; i < n; i++) l.add(i);
        long f = System.nanoTime();
        System.out.println("RESULT:" + l.size());
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}