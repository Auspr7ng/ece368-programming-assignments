#include "shell_array.h"
#include "shell_list.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void Free_List(Node *head) {
  Node *current = head;
  while (current != NULL) {
    Node *temp = current;
    current = current->next;
    free(temp);
  }
}

static int File_Size_Bytes(char *filename, long *bytes) {
  FILE *file = fopen(filename, "rb");
  if (file == NULL) {
    return -1;
  }
  if (fseek(file, 0, SEEK_END) != 0) {
    fclose(file);
    return -1;
  }
  long size = ftell(file);
  fclose(file);
  if (size < 0) {
    return -1;
  }
  *bytes = size;
  return 0;
}

int main(int argc, char *argv[]) {
  if (argc != 4) {
    return EXIT_FAILURE;
  }

  char *mode = argv[1];
  char *input_file = argv[2];
  char *output_file = argv[3];

  if (strcmp(mode, "-a") == 0) {
    long input_bytes = 0;
    if (File_Size_Bytes(input_file, &input_bytes) != 0) {
      return EXIT_FAILURE;
    }
    int size = 0;
    long *arr = Array_Load_From_File(input_file, &size);
    if (arr == NULL && !(size == 0 && input_bytes == 0)) {
      return EXIT_FAILURE;
    }
    long n_comp = 0;
    Array_Shellsort(arr, size, &n_comp);
    printf("%ld\n", n_comp);
    int saved = Array_Save_To_File(output_file, arr, size);
    free(arr);
    if (saved != size) {
      return EXIT_FAILURE;
    }
  } else if (strcmp(mode, "-l") == 0) {
    int status;
    Node *list = List_Load_From_File(input_file, &status);
    if (status != 0) {
      return EXIT_FAILURE;
    }
    long n_comp = 0;
    list = List_Shellsort(list, &n_comp);
    printf("%ld\n", n_comp);
    int saved = List_Save_To_File(output_file, list);
    Free_List(list);
    if (saved < 0) {
      return EXIT_FAILURE;
    }
  } else {
    return EXIT_FAILURE;
  }
  return 0;
}
