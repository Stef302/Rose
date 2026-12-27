public class factorial {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 20000;
        long f = 1;
        for (long i = 2; i <= n; i++) f *= i;
        long f2 = System.nanoTime();
        System.out.println("RESULT:" + f);
        System.out.println("INTERNAL_NS:" + (f2 - d));
    }
}