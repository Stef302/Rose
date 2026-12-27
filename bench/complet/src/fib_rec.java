public class fib_rec {
    public static void main(String[] args) {
        long d = System.nanoTime();
        long n = 35;
        long result = fib(n);
        long f = System.nanoTime();
        System.out.println("RESULT:" + result);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
    static long fib(long n) {
        if (n <= 2) return 1;
        return fib(n - 1) + fib(n - 2);
    }
}