public class binary_search {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 100000;
        long[] arr = new long[(int)n];
        for (long i = 0; i < n; i++) arr[(int)i] = i;
        long target = n / 2;
        long f = System.nanoTime();
        int result = -1;
        long lo = 0, hi = n - 1;
        while (lo <= hi) {
            long mid = (lo + hi) / 2;
            if (arr[(int)mid] == target) { result = (int)mid; break; }
            else if (arr[(int)mid] < target) lo = mid + 1;
            else hi = mid - 1;
        }
        f = System.nanoTime();
        System.out.println("RESULT:" + result);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}