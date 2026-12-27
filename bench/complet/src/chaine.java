public class chaine {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 10000;
        String s = "";
        for (long i = 0; i < n; i++) {
            s = s + Long.toString(i);
        }
        long f = System.nanoTime();
        System.out.println("RESULT:" + s.length());
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}