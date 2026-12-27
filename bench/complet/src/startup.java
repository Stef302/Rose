public class startup {
    public static void main(String[] args) {
        long d = System.nanoTime();
        long f = System.nanoTime();
        System.out.println("RESULT:0");
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}