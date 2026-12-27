public class nqueens {
    public static void main(String[] args) {
        long d = System.nanoTime();
        int n = 8;
        int[] board = new int[n];
        long f = System.nanoTime();
        if (solve(n, board, 0)) {
            System.out.println("RESULT:1");
        } else {
            System.out.println("RESULT:0");
        }
        f = System.nanoTime();
        System.out.println("INTERNAL_NS:" + (f - d));
    }
    static boolean solve(int n, int[] board, int row) {
        if (row >= n) return true;
        for (int col = 0; col < n; col++) {
            if (isSafe(board, row, col)) {
                board[row] = col;
                if (solve(n, board, row + 1)) return true;
                board[row] = -1;
            }
        }
        return false;
    }
    static boolean isSafe(int[] board, int row, int col) {
        for (int r = 0; r < row; r++) {
            int c = board[r];
            if (c == col || Math.abs(c - col) == row - r) return false;
        }
        return true;
    }
}