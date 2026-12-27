public class tri {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 5000;
        long[][] t = new long[n][n];
        for (long i = 0; i < n; i++)
            for (long j = 0; j < n; j++)
                if (j >= i) t[i][j] = 1;
        long s = 0;
        for (long i = 0; i < n; i++)
            for (long j = 0; j < n; j++)
                s += t[i][j];
        long f = System.nanoTime();
        System.out.println("RESULT:" + s);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}