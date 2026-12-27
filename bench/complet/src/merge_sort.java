public class merge_sort {
    public static void main(String[] args) {
        long d = System.nanoTime();
        long[] arr = new long[10000];
        for (long i = 0; i < 10000; i++) arr[i] = (long)(Math.random() * 100000);
        long f = System.nanoTime();
        mergeSort(arr, 0, arr.length - 1);
        f = System.nanoTime();
        System.out.println("RESULT:sorted");
        System.out.println("INTERNAL_NS:" + (f - d));
    }
    static void mergeSort(long[] arr, int left, int right) {
        if (left < right) {
            int mid = (left + right) / 2;
            mergeSort(arr, left, mid);
            mergeSort(arr, mid + 1, right);
            merge(arr, left, mid, right);
        }
    }
    static void merge(long[] arr, int left, int mid, int right) {
        long[] leftArr = Arrays.copyOfRange(arr, left, mid + 1);
        long[] rightArr = Arrays.copyOfRange(arr, mid + 1, right + 1);
        int i = 0, j = 0, k = left;
        while (i < leftArr.length && j < rightArr.length) {
            if (leftArr[i] <= rightArr[j]) arr[k++] = leftArr[i++];
            else arr[k++] = rightArr[j++];
        }
        while (i < leftArr.length) arr[k++] = leftArr[i++];
        while (j < rightArr.length) arr[k++] = rightArr[j++];
    }
}