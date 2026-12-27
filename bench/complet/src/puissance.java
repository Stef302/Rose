public class puissance {
    public static void main(String[] args) {
        long d = System.nanoTime();
        long base = 2, exp = 30, result = 1;
        for (long i = 0; i < exp; i++) result *= base;
        long f = System.nanoTime();
        System.out.println("RESULT:" + result);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}