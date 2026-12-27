public class gcd {
    public static void main(String[] args) {
        long d = System.nanoTime();
        long a = 1989, b = 867;
        while (b != 0) {
            long t = b;
            b = a % b;
            a = t;
        }
        long f = System.nanoTime();
        System.out.println("RESULT:" + a);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}