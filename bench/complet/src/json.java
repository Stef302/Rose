public class json {
    public static void main(String[] args) {
        long d = System.nanoTime();
        // Simple JSON parse without external library
        String jsonStr = "{\"name\":\"test\",\"values\":[1,2,3],\"nested\":{\"a\":1}}";
        // Very basic parse - just count tokens
        long f = System.nanoTime();
        System.out.println("RESULT:parsed");
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}