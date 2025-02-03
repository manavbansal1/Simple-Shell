#include "msgs.h"
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>

int num = 0; // total commands
int size = 0;
int front = 0;
int back = 0;
char *arr[10];

// Inspired from Lab 3 code - Manav Bansal mba208 code (my code)
void history_handle(char *arr[], int *front, int *back, int *size, char *str,
                    int *total_commands) {
  if (*size == 10) {
    free(arr[*back]);
    (*back) = (*back + 1) % 10; // Circilar nature

  } else {
    (*size)++;
  }

  arr[*front] = strdup(str);
  (*front) = (*front + 1) % 10;
  (*total_commands)++;
}

void display_history(char *arr[], int *front, int *back, int *size,
                     int *total_commands) {
  int history_number = *total_commands;
  for (int i = *size - 1; i >= 0; i--) {
    int index = (*back + i) % 10;
    // char *hist = FORMAT_HISTORY(history_number, arr[index]);
    printf("%d  %s\n", history_number--, arr[index]);
    // write(STDOUT_FILENO, hist, strlen(hist));
  }
}

void free_hist(char *arr[], int size) {
  for (int i = 0; i < size; i++)
    free(arr[i]);
}
void print_pwd() {
  char *current_directory = NULL;
  size_t size = 0;
  // Calling getcwd() to get present working directory
  if ((current_directory = getcwd(NULL, size)) != NULL) {
    // printf("%s$ ", current_directory);
    write(STDOUT_FILENO, current_directory, strlen(current_directory));
    write(STDOUT_FILENO, "$ ", 2); // Hard coded
    free(current_directory);
  } else {
    char *error_message = FORMAT_MSG("shell", GETCWD_ERROR_MSG);
    write(STDOUT_FILENO, error_message,
          strlen(error_message)); // Replace with messages.h  message
  }
}

void tokenize_command(char *commandline, char *args[], int *argc,
                      int *background) {
  // char *null_for_token = NULL;
  char *saveptr = NULL;
  char *delim = " ";
  *argc = 0;

  char *tokenized_command = strtok_r(commandline, delim, &saveptr);
  while (tokenized_command != NULL) {

    // printf("%s\n", tokenized_command);

    args[*argc] = tokenized_command;
    (*argc)++;
    tokenized_command = strtok_r(NULL, delim, &saveptr);
  }
  args[*argc] = NULL; // End of array NULL

  if (*argc > 0 && strcmp(args[*argc - 1], "&") == 0) {
    *background = 1;        // Setting the value of background variable to true
    args[*argc - 1] = NULL; // Removing the & at the end
  }
}

void exec_command(char *args[], int argc, int background) {
  pid_t pid = fork();
  if (pid == -1) {
    const char *msg = FORMAT_MSG("shell", FORK_ERROR_MSG);
    write(STDOUT_FILENO, msg, strlen(msg));
    return;
  }
  // perror("Fork() failed: Please try again later ");
  else if (pid == 0) // Child process
  {
    if (execvp(args[0], args) == -1) {
      const char *msg = FORMAT_MSG("shell", EXEC_ERROR_MSG);
      write(STDOUT_FILENO, msg, strlen(msg));

      return;
    }
  } else // Parent Process
  {
    if (!background) {
      if (waitpid(pid, NULL, 0) == -1) {
        const char *msg = FORMAT_MSG("shell", WAIT_ERROR_MSG);
        write(STDOUT_FILENO, msg, strlen(msg));
        return;

        // perror("shell: waitpid() failed");
      }
    } else {
      write(STDOUT_FILENO, "In bg\n", 6); // Remove fpr submissiopn
    }
  }
  while (waitpid(-1, NULL, WNOHANG) > 0)
    ;
}

int internal_command_handler(char *args[], int argc) {
  if (strcmp(args[0], "history") == 0) {
    display_history(arr, &front, &back, &size, &num);
    return 1;
  }

  if (strcmp(args[0], "exit") == 0) { // Jsut to avoid using CTRL C
    if (argc > 1) {
      const char *msg = FORMAT_MSG("exit", TMA_MSG);
      write(STDOUT_FILENO, msg, strlen(msg));
      return 1;
    }
    free_hist(arr, size);
    exit(0);
  }
  if (strcmp(args[0], "pwd") == 0) {
    if (argc > 1) {
      const char *msg = FORMAT_MSG("pwd", TMA_MSG);
      write(STDOUT_FILENO, msg, strlen(msg));
    } else {
      char *current_directory = NULL;
      size_t size = 0;
      // Calling getcwd() to get present working directory
      if ((current_directory = getcwd(NULL, size)) != NULL) {
        // printf("%s$ ", current_directory);
        write(STDOUT_FILENO, current_directory, strlen(current_directory));
        write(STDOUT_FILENO, "\n", strlen("\n"));
        free(current_directory);
      } else {
        char *error_message = FORMAT_MSG("pwd", GETCWD_ERROR_MSG);
        write(STDOUT_FILENO, error_message,
              strlen(error_message)); // Replace with messages.h  message
      }
    }
    return 1;
  }
  if (strcmp(args[0], "cd") == 0) {
    if (argc > 2) {
      const char *msg = FORMAT_MSG("cd", TMA_MSG);
      write(STDOUT_FILENO, msg, strlen(msg));
    } else {
      char *next_dir = NULL;
      if (args[1] == NULL) {
        next_dir = "/home";
      } else if (strcmp(args[1], "~") == 0) {
        next_dir = "/home";
      } else if (strcmp(args[1], "-") == 0) {
        // Previous directory logic
      } else {
        next_dir = args[1];
      }
      // Logic for chdir()
    }
    return 1;
  }
  if (strcmp(args[0], "help") == 0) {
    if (argc > 2) {
      const char *msg = FORMAT_MSG("help", TMA_MSG);
      write(STDOUT_FILENO, msg, strlen(msg));
    } else {

      const char *help_msg = FORMAT_MSG("help", HELP_HELP_MSG);
      const char *exit_msg = FORMAT_MSG("exit", EXIT_HELP_MSG);
      const char *pwd_msg = FORMAT_MSG("pwd", PWD_HELP_MSG);
      const char *cd_msg = FORMAT_MSG("cd", CD_HELP_MSG);
      const char *history_msg = FORMAT_MSG("history", HISTORY_HELP_MSG);
      if (argc == 1) {
        write(STDOUT_FILENO, help_msg, strlen(help_msg));
        write(STDOUT_FILENO, exit_msg, strlen(exit_msg));
        write(STDOUT_FILENO, pwd_msg, strlen(pwd_msg));
        write(STDOUT_FILENO, cd_msg, strlen(cd_msg));
        write(STDOUT_FILENO, history_msg, strlen(history_msg));

      } else if (strcmp(args[1], "help") == 0)
        write(STDOUT_FILENO, help_msg, strlen(help_msg));
      else if (strcmp(args[1], "exit") == 0)
        write(STDOUT_FILENO, exit_msg, strlen(exit_msg));
      else if (strcmp(args[1], "pwd") == 0)
        write(STDOUT_FILENO, pwd_msg, strlen(pwd_msg));
      else if (strcmp(args[1], "cd") == 0)
        write(STDOUT_FILENO, cd_msg, strlen(cd_msg));
      else if (strcmp(args[1], "history") == 0)
        write(STDOUT_FILENO, history_msg, strlen(history_msg));
      else {
        const char *command_entered = args[1];
        // const char * other_message = FORMAT_MSG(command_entered,
        // EXTERN_HELP_MSG);
      }
    }

    return 1;
  }
  return 0;
}

int main() {

  while (1) {

    int background = 0;
    // char *current_directory = NULL;
    // size_t size_of_pwd = 0;
    char *null_for_token = NULL;
    print_pwd();
    //    printf("%s$ ", getcwd(current_directory, size_of_pwd));
    //    if (current_directory != NULL) {
    //      free(current_directory);
    //    }
    char *commandline = NULL;
    size_t len = 0;
    ssize_t len_chars;
    char *args[1024];
    int argc = 0;

    if ((len_chars = getline(&commandline, &len, stdin)) != -1) {
      commandline[len_chars - 1] = '\0';
      history_handle(arr, &front, &back, &size, commandline, &num);

      // printf("\n\n%s", commandline);

      // Tokenize the command to be put into the exec command
      tokenize_command(commandline, args, &argc, &background);
      if (argc > 0 && !internal_command_handler(args, argc)) {
        exec_command(args, argc, background);
      }
      free(commandline);
    } else {
      printf("Handle error to failing to get string input");
    }
  }
  return 0;
}
