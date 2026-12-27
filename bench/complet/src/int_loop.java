public class int_loop {
    public static void main(String[] args) {
        long d = System.nanoTime();
        long s = 0;
        final long n = 1_000_000;
        for (long i = 0; i < n; i++) {
            s += i;
        }
        long f = System.nanoTime();
        long result = s;
        System.out.println("RESULT:" + result);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}