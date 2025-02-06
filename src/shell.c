#define _POSIX_C_SOURCE 200809
#include "msgs.h"
#include <ctype.h>
#include <pwd.h>
#include <signal.h>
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
char previous_dir[1024] = "";

// Inspired from Lab 3 code - Manav Bansal mba208 code (my code)
void history_handle(char *arr[], int *front, int *back, int *size, char *str,
                    int *total_commands) {
  if (str[0] == '!')
    return;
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
  int history_number =
      *total_commands - 1; // Numbering starts from zero according to tests
  for (int i = *size - 1; i >= 0; i--) {
    int index = (*back + i) % 10;
    char num_string[20];
    snprintf(num_string, sizeof(num_string), "%d", history_number);
    const char *hist = arr[index];
    // char *hist = FORMAT_HISTORY(history_number, arr[index]);
    // printf("%d\t%s\n", history_number--, arr[index]);
    write(STDOUT_FILENO, num_string, strlen(num_string)); // Number
    write(STDOUT_FILENO, "\t", 1);                        // TAB
    write(STDOUT_FILENO, hist, strlen(hist));
    write(STDOUT_FILENO, "\n", 1);
    history_number--;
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
    write(STDERR_FILENO, error_message,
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
    write(STDERR_FILENO, msg, strlen(msg));
    return;
  }
  // perror("Fork() failed: Please try again later ");
  else if (pid == 0) // Child process
  {
    if (execvp(args[0], args) == -1) {
      const char *msg = FORMAT_MSG("shell", EXEC_ERROR_MSG);
      write(STDERR_FILENO, msg, strlen(msg));
      // perror(msg);
      exit(0);
      return;
    }
  } else // Parent Process
  {
    if (!background) {
      if (waitpid(pid, NULL, 0) == -1) {
        const char *msg = FORMAT_MSG("shell", WAIT_ERROR_MSG);
        write(STDERR_FILENO, msg, strlen(msg));
        return;

        // perror("shell: waitpid() failed");
      }
    } // else {
      // write(STDOUT_FILENO, "In bg\n", 6); // Remove fpr submissiopn
    //}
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
      write(STDERR_FILENO, msg, strlen(msg));
      return 1;
    }
    free_hist(arr, size);
    exit(0);
  }
  if (strcmp(args[0], "pwd") == 0) {
    if (argc > 1) {
      const char *msg = FORMAT_MSG("pwd", TMA_MSG);
      write(STDERR_FILENO, msg, strlen(msg));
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
        write(STDERR_FILENO, error_message,
              strlen(error_message)); // Replace with messages.h  message
      }
    }
    return 1;
  }
  if (strcmp(args[0], "cd") == 0) {
    if (argc > 2) {
      const char *msg = FORMAT_MSG("cd", TMA_MSG);
      write(STDERR_FILENO, msg, strlen(msg));
    } else {
      struct passwd *pw = getpwuid(getuid());

      char *next_dir;
      if (args[1] == NULL) {
        next_dir = pw->pw_dir;
      } else if (strcmp(args[1], "~") == 0) {
        next_dir = pw->pw_dir;
      } else if (args[1][0] == '~') {
        char temp[1024];
        if (strlen(args[1]) > 1) {
          snprintf(temp, sizeof(temp), "%s%s", pw->pw_dir, args[1] + 1);
          next_dir = temp;
        } else
          next_dir = pw->pw_dir;

      } else if (strcmp(args[1], "-") == 0) {
        if (previous_dir[0] == '\0') {
          return 1;
        } else {
          next_dir = previous_dir;
        }
      } else {
        next_dir = args[1];
      }
      char temp[1024];
      getcwd(temp, sizeof(temp));

      // Logic for chdir()
      if (chdir(next_dir) != 0) {
        const char *msg = FORMAT_MSG("cd", CHDIR_ERROR_MSG);
        write(STDERR_FILENO, msg, strlen(msg));
      } else {
        // getcwd(previous_dir, sizeof(previous_dir));
        strcpy(previous_dir, temp); // Only if cd successfull
      }
    }
    return 1;
  }
  if (strcmp(args[0], "help") == 0) {
    if (argc > 2) {
      const char *msg = FORMAT_MSG("help", TMA_MSG);
      write(STDERR_FILENO, msg, strlen(msg));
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
        write(STDOUT_FILENO, command_entered, strlen(command_entered));
        write(STDOUT_FILENO, ": ", strlen(": "));
        write(STDOUT_FILENO, EXTERN_HELP_MSG, strlen(EXTERN_HELP_MSG));
        write(STDOUT_FILENO, "\n", 1);
      }
    }

    return 1;
  }
  return 0;
}
int run_from_history(char cmdline[]) {
  int command_num = 0;
  // Cmp if command is run from history
  if (strcmp(cmdline, "!!") == 0) {
    if (size == 0) {
      const char *msg = FORMAT_MSG("history", HISTORY_NO_LAST_MSG);
      write(STDERR_FILENO, msg, strlen(msg));
      return 1;
    } else {
      command_num = num;
    }
  } else if (cmdline[0] == '!' && isdigit(cmdline[1])) {
    // Check if command number is in range
    int command1 = atoi(cmdline + 1);
    if (command1 < (num - size) || command1 >= num) {
      const char *msg = FORMAT_MSG("history", HISTORY_INVALID_MSG);
      write(STDERR_FILENO, msg, strlen(msg));
      return 1;
    } else {
      command_num = command1 + 1;
    }
  } else if (cmdline[0] == '!' && !isdigit(cmdline[1])) {
    const char *msg = FORMAT_MSG("history", HISTORY_INVALID_MSG);
    write(STDERR_FILENO, msg, strlen(msg));
    return 1;
  }
  if (command_num != 0) {
    command_num = (front - (num - command_num) - 1) % 10;
    strcpy(cmdline, arr[command_num]);
    write(STDOUT_FILENO, cmdline, strlen(cmdline));
    write(STDOUT_FILENO, "\n", 1);
  }
  return 0;
  // strcpy(cmdline, history[n])
}

void handle_sigint(int signum) {
  write(STDOUT_FILENO, "Hello from sign al handler\n",
        strlen("Hello from sign al handler\n"));
  const char *help_msg = FORMAT_MSG("help", HELP_HELP_MSG);
  const char *exit_msg = FORMAT_MSG("exit", EXIT_HELP_MSG);
  const char *pwd_msg = FORMAT_MSG("pwd", PWD_HELP_MSG);
  const char *cd_msg = FORMAT_MSG("cd", CD_HELP_MSG);
  const char *history_msg = FORMAT_MSG("history", HISTORY_HELP_MSG);
  write(STDOUT_FILENO, help_msg, strlen(help_msg));
  write(STDOUT_FILENO, exit_msg, strlen(exit_msg));
  write(STDOUT_FILENO, pwd_msg, strlen(pwd_msg));
  write(STDOUT_FILENO, cd_msg, strlen(cd_msg));
  write(STDOUT_FILENO, history_msg, strlen(history_msg));
}
int main() {
  char commandline[1024];
  struct sigaction act;
  act.sa_handler = handle_sigint;
  act.sa_flags = 0;
  sigemptyset(&act.sa_mask);

  int ret = sigaction(SIGINT, &act, NULL);
  if (ret == -1) {
    write(STDERR_FILENO, "Sigaction() failed\n",
          strlen("Sigaction() failed\n"));
  }
  while (1) {

    int background = 0;
    print_pwd();
    ssize_t len_chars;
    char *args[1024];
    int argc = 0;

    if ((len_chars = read(STDIN_FILENO, commandline, sizeof(commandline))) !=
        -1) {
      commandline[len_chars - 1] = '\0';
      if (commandline[0] == '\0')
        continue;
      if (run_from_history(commandline))
        continue;
      history_handle(arr, &front, &back, &size, commandline, &num);
      tokenize_command(commandline, args, &argc, &background);
      if (argc > 0 && !internal_command_handler(args, argc)) {
        exec_command(args, argc, background);
      }
    } else {
      const char *msg = FORMAT_MSG("shell", READ_ERROR_MSG);
      write(STDERR_FILENO, msg, strlen(msg));
    }
  }
  return 0;
}
