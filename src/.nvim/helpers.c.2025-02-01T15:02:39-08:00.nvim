#include "helpers.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

void print_pwd() {
  char *current_directory = NULL;
  size_t size = 0;
  // Calling getcwd() to get present working directory
  if ((current_directory = getcwd(NULL, size)) != NULL) {
    printf("%s$ ", current_directory);
    free(current_directory);
  } else
    printf("shell: unable to get current directory\n");
}
void history_handle(char *arr[], int *front, int *back, int *size, char *str,
                    int *total_commands) {
  if (*size == 10) {
    free(arr[*back]);
    (*back) = (*back) + 1;
    (*back) %= 10;
  } else {
    (*size)++;
  }
  arr[*front] = str;
  (*front)++;
  (*front) %= 10;
  if (strcmp(str, "history") == 0 || strcmp(str, "history &")) {
    for (int i = 0; i < (*size); i++)
      printf("%d  %s\n", ((*total_commands - *size + 1 + i)),
             arr[((*back) + i) % 10]);
  }
  return;
}
