#include <stdlib.h>
#include <stdio.h>
#include "shell_array.h"
#include "sequence.h"

long *Array_Load_From_File(char *filename, int *size){
    FILE *file = fopen(filename, "rb");
    if (file == NULL) {
        *size = 0;
        return NULL;
    }
    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        *size = 0;
        return NULL;
    }
    long file_size = ftell(file);
    if (file_size < 0) {
        fclose(file);
        *size = 0;
        return NULL;
    }
    int num = (int)(file_size / (long)sizeof(long));
    *size = num;
    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        *size = 0;
        return NULL;
    }

    long *array = (long *)malloc((size_t)num * sizeof(long));
    if (array == NULL && num > 0) {
        fclose(file);
        *size = 0;
        return NULL;
    }
    if (num > 0) {
        size_t nread = fread(array, sizeof(long), (size_t)num, file);
        if (nread != (size_t)num) {
            free(array);
            fclose(file);
            *size = 0;
            return NULL;
        }
    }
    fclose(file);
    return array;
}

int Array_Save_To_File(char *filename, long *array, int size){
    if (size > 0 && array == NULL) {
        return -1;
    }
    FILE *file = fopen(filename, "wb");
    if (file == NULL) {
        return -1;
    }
    if (size == 0) {
        fclose(file);
        return 0;
    }
    int num_written = (int)fwrite(array, sizeof(long), (size_t)size, file);
    fclose(file);
    return num_written;
}

static void insertion_sort(long *array, int size, long gap, long *n_comp) {
    for (int i = gap; i < size; i++) {
        long temp = array[i];
        int j = i;
        while (j >= gap) {
            (*n_comp)++;
            if (array[j - gap] > temp) {
                array[j] = array[j - gap];
                j -= gap;
            } else {
                break;
            }
        }
        array[j] = temp;
    }
}

void Array_Shellsort(long *array, int size, long *n_comp){
    *n_comp = 0;
    if (array == NULL || size <= 0) {
        return;
    }
    int seq_size = 0;
    long *seq = Generate_2p3q_Seq(size, &seq_size);
    
    if (seq == NULL) {
    insertion_sort(array, size, 1, n_comp);
    return;
    }
    
    for (int i = seq_size - 1; i >= 0; i--) {
        long gap = seq[i];
        insertion_sort(array, size, gap, n_comp);
    }
    free(seq);
}
