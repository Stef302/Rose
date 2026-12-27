public class rationnel {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 1000;
        double s = 0.0;
        for (long i = 1; i <= n; i++) s += 1.0 / i;
        long f = System.nanoTime();
        System.out.println("RESULT:" + s);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}