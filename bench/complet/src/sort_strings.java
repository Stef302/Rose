import java.util.Arrays;

public class sort_strings {
    public static void main(String[] args) {
        long d = System.nanoTime();
        String[] words = {"hello", "world", "algorithm", "sort", "benchmark", "julia", "languages", "testing", "example", "data"};
        long f = System.nanoTime();
        Arrays.sort(words);
        f = System.nanoTime();
        System.out.println("RESULT:" + words.length);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}