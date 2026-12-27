import java.util.HashMap;

public class collatz {
    public static void main(String[] args) {
        long d = System.nanoTime();
        HashMap<Long, Long> memo = new HashMap<>();
        memo.put(1L, 1L);
        long maxLen = 0;
        long maxNum = 0;
        for (long i = 1; i <= 100000; i++) {
            long len = collatzLen(i, memo);
            if (len > maxLen) { maxLen = len; maxNum = i; }
        }
        long f = System.nanoTime();
        System.out.println("RESULT:" + maxNum);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
    static long collatzLen(long n, HashMap<Long, Long> memo) {
        if (memo.containsKey(n)) return memo.get(n);
        long len;
        if (n % 2 == 0) len = 1 + collatzLen(n / 2, memo);
        else len = 1 + collatzLen(3 * n + 1, memo);
        memo.put(n, len);
        return len;
    }
}