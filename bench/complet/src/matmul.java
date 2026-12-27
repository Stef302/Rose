public class matmul {
    public static void main(String[] args) {
        long d = System.nanoTime();
        final long n = 500;
        double[][] A = new double[(int)n][(int)n];
        double[][] B = new double[(int)n][(int)n];
        double[][] C = new double[(int)n][(int)n];
        for (long i = 0; i < n; i++)
            for (long j = 0; j < n; j++) {
                A[(int)i][(int)j] = Math.random();
                B[(int)i][(int)j] = Math.random();
            }
        for (long i = 0; i < n; i++)
            for (long k = 0; k < n; k++)
                for (long j = 0; j < n; j++)
                    C[i][j] += A[i][k] * B[k][j];
        long f = System.nanoTime();
        System.out.println("RESULT:done");
        System.out.println("INTERNAL_NS:" + (f - d));
    }
}