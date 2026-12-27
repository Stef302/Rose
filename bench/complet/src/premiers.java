public class premiers {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 100000;
        boolean[] sieve = new boolean[n + 1];
        for (int i = 2; i <= n; i++) sieve[i] = true;
        sieve[1] = false;
        for (int i = 2; (long)i * i <= n; i++) {
            if (sieve[i]) {
                for (int j = i * i; j <= n; j += i) sieve[j] = false;
            }
        }
        long count = 0;
        for (int i = 2; i <= n; i++) if (sieve[i]) count++;
        long f = System.nanoTime();
        System.out.println("RESULT:" + count);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}