public class lzw {
    public static void main(String[] args) {
        long d = System.nanoTime();
        String data = "TOBEORNOTTOBEORTOBEORNOT";
        // LZW compression
        int[] dictionary = new int[256];
        for (int i = 0; i < 256; i++) dictionary[i] = i;
        String w = Character.toString(data.charAt(0));
        int k = 256;
        StringBuilder result = new StringBuilder();
        for (int i = 1; i < data.length(); i++) {
            char c = data.charAt(i);
            String wc = w + c;
            boolean found = false;
            for (int j = 0; j < 256; j++) {
                if (dictionary[j] != 0 && Character.forDigit(j / 256, 36) + "" + Character.forDigit(j % 256, 36) == wc) { found = true; break; }
            }
            if (!found) {
                result.append(dictionary[w.charAt(0)]);
                // add wc to dictionary
                dictionary[k] = dictionary[w.charAt(0)]; // simplified
                k++;
                w = Character.toString(c);
            } else {
                w = wc;
            }
        }
        if (w.length() > 0) result.append(dictionary[w.charAt(0)]);
        long f = System.nanoTime();
        System.out.println("RESULT:" + result.toString());
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}