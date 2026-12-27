public class fib_iter {
    public static void main(String[] args) {
        long d = System.nanoTime();
        long n = 40000;
        long a = 0, b = 1, temp;
        for (long i = 0; i < n; i++) {
            temp = a + b;
            a = b;
            b = temp;
        }
        long f = System.nanoTime();
        System.out.println("RESULT:" + a);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}