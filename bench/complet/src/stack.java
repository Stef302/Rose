import java.util.Stack;

public class stack {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 10000;
        Stack<Long> s = new Stack<>();
        for (long i = 0; i < n; i++) s.push(i);
        for (long i = 0; i < n; i++) s.pop();
        long f = System.nanoTime();
        System.out.println("RESULT:done");
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}