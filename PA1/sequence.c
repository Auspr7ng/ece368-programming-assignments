#include <stdlib.h>

static int get_2p3q_count(int n) {
    int count = 0;
    for (long val = 1; val < n; val *= 2) {
        for (long val2 = val; val2 < n; val2 *= 3) {
            count++;
        }
    }
    return count;
}

static long get_2p3q_value(int p, int q) {
    long val = 1;
    for (int i = 0; i < p; i++) {
        val *= 2;
    }
    for (int j = 0; j < q; j++) {
        val *= 3;
    }
    return val;
}

static void sort(long *arr, int size) {
    for (int i = 0; i < size - 1; i++) {
        for (int j = 0; j < size - i - 1; j++) {
            if (arr[j] > arr[j + 1]) {
                long temp = arr[j];
                arr[j] = arr[j + 1];
                arr[j + 1] = temp;
            }
        }
    }
}

long *Generate_2p3q_Seq(int n, int *seq_size) {
    int count = get_2p3q_count(n);
    *seq_size = count;

    long *seq = (long *)malloc(sizeof(long) * count);
    if (seq == NULL && count > 0) {
        *seq_size = 0;
        return NULL;
    }

    int index = 0;
    int k = 0;

    while (index < count) {
        for (int p = 0; p <= k; p++) {
            int q = k - p;
            long val = get_2p3q_value(p, q);
            if (val < n) {
                seq[index++] = val;
            }
        }
        k++;
    }

    sort(seq, count);
    return seq;
}
