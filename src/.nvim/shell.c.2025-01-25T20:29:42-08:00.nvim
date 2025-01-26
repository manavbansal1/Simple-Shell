#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int main() {
  while (1) {
    char *current_directory = NULL;
    size_t size_of_pwd = 0;
    // char *delim = " ";
    char *null_for_token = NULL;

    printf("%s$ ", getcwd(current_directory, size_of_pwd));
    // if (current_directory!=NULL) {
    // free(current_directory);
    //}
    char *commandline = NULL;
    size_t len = 0;
    ssize_t len_chars;
    if ((len_chars = getline(&commandline, &len, stdin)) != -1) {
      commandline[len_chars - 1] = '\0';
      printf("\n\n%s", commandline);

      // Tokenize the command to be put into the exec command

      char *tokenized_command = NULL;
      char *saveptr = NULL;
      char *delim = " ";

      tokenized_command = strtok_r(commandline, delim, &saveptr);
      while (tokenized_command != NULL) {
        printf("%s\n", tokenized_command);
        tokenized_command = strtok_r(null_for_token, delim, &saveptr);
      }
      free(commandline);
    } else {
      printf("Handle error to failing to get string input");
    }
  }
  return 0;
}
