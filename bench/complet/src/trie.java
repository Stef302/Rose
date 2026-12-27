import java.util.HashMap;
import java.util.Map;

public class trie {
    public static void main(String[] args) {
        long d = System.nanoTime();
        String[] words = {"hello", "world", "algorithm", "sort", "benchmark", "julia", "languages", "testing", "example", "data"};
        Map<Character, Map<Character, Boolean>> trie = new HashMap<>();
        for (String word : words) {
            Map<Character, Map<Character, Boolean>> node = trie;
            for (char c : word.toCharArray()) {
                node = node.computeIfAbsent(c, k -> new HashMap<>());
            }
            node.put('#', true);
        }
        long f = System.nanoTime();
        System.out.println("RESULT:trie_built");
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}