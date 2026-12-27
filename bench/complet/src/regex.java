import java.util.regex.Pattern;

public class regex {
    public static void main(String[] args) {
        long d = System.nanoTime();
        String text = "hello world hello julia";
        long f = System.nanoTime();
        int count = 0;
        java.util.regex.Matcher matcher = Pattern.compile("hello").matcher(text);
        while (matcher.find()) count++;
        System.out.println("RESULT:" + count);
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}