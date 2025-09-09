#include "customshell.h"

#define MAX_INPUT_SIZE 1024
#define MAX_ARGS 64

// Function to parse input into arguments
char **parse_input(char *input) {
    char **args = malloc(MAX_ARGS * sizeof(char *));
    char *token;
    int i = 0;

    token = strtok(input, " \t\n");
    while (token != NULL) {
        if (strcmp(token, ">") == 0 || strcmp(token, "<") == 0 || strcmp(token, ">>") == 0) {
            args[i] = token; // Treat redirection operators as separate arguments
            i++;
            token = strtok(NULL, " \t\n"); // Get the file name
            args[i] = token;
            i++;
        } else {
            args[i] = token;
            i++;
        }
        token = strtok(NULL, " \t\n");
    }
    args[i] = NULL; // Null-terminate the argument list
    return args;
}

// Function to execute external commands with I/O redirection and background execution
void execute_external_command(char **args) {
    int background = 0;
    int input_fd = -1, output_fd = -1;
    char *input_file = NULL, *output_file = NULL;
    int i;

    // Check for background execution
    for (i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "&") == 0) {
            background = 1;
            args[i] = NULL; // Remove & from args
        }
    }

    // Parse arguments for redirection
    for (i = 0; args[i] != NULL; i++) {
        if (strcmp(args[i], "<") == 0) {
            input_file = args[i + 1];
            args[i] = NULL;
        } else if (strcmp(args[i], ">") == 0) {
            output_file = args[i + 1];
            args[i] = NULL;
        } else if (strcmp(args[i], ">>") == 0) {
            output_file = args[i + 1];
            args[i] = NULL;
        }
    }

    pid_t pid = fork();

    if (pid < 0) {
        perror("fork");
    } else if (pid == 0) {
        // Handle input redirection
        if (input_file) {
            input_fd = open(input_file, O_RDONLY);
            if (input_fd < 0) {
                perror("open input file");
                exit(EXIT_FAILURE);
            }
            dup2(input_fd, STDIN_FILENO);
            close(input_fd);
        }

        // Handle output redirection
        if (output_file) {
            if (strcmp(args[i - 1], ">") == 0) {
                output_fd = open(output_file, O_WRONLY | O_CREAT | O_TRUNC, 0644);
            } else if (strcmp(args[i - 1], ">>") == 0) {
                output_fd = open(output_file, O_WRONLY | O_CREAT | O_APPEND, 0644);
            }
            if (output_fd < 0) {
                perror("open output file");
                exit(EXIT_FAILURE);
            }
            dup2(output_fd, STDOUT_FILENO);
            close(output_fd);
        }

        // Execute the command
        if (execvp(args[0], args) == -1) {
            perror("execvp");
            exit(EXIT_FAILURE);
        }
    } else {
        // Parent process
        if (!background) {
            wait(NULL); // Wait for the child process to finish
        } else {
            printf("Background process started (PID: %d)\n", pid);
        }
    }
}

// Main shell loop
void shell_loop(FILE *input_stream) {
    char input[MAX_INPUT_SIZE];
    char **args;
    int status = 1;

    while (status) {
        if (input_stream == stdin) {
            printf("%s $ ", getcwd(NULL, 0)); // Display current directory as prompt
        }

        if (fgets(input, MAX_INPUT_SIZE, input_stream) == NULL) {
            break; // Exit on EOF (end of file)
        }

        args = parse_input(input);

        if (args[0] == NULL) {
            continue; // Empty command
        }

        // Execute internal commands
        if (strcmp(args[0], "cd") == 0) {
            change_directory(args);
        } else if (strcmp(args[0], "clr") == 0) {
            clear_screen();
        } else if (strcmp(args[0], "dir") == 0) {
            list_directory(args);
        } else if (strcmp(args[0], "environ") == 0) {
            list_environment();
        } else if (strcmp(args[0], "echo") == 0) {
            echo_message(args);
        } else if (strcmp(args[0], "help") == 0) {
            display_help();
        } else if (strcmp(args[0], "pause") == 0) {
            pause_shell();
        } else if (strcmp(args[0], "quit") == 0) {
            quit_shell();
            status = 0;
        } else {
            execute_external_command(args); // Execute external commands
        }

        free(args);
    }
}

int main(int argc, char **argv) {
    // Set the shell environment variable
    char *shell_path = realpath(argv[0], NULL);
    setenv("shell", shell_path, 1);
    free(shell_path);

    // Check for batch mode
    if (argc == 2) {
        FILE *batch_file = fopen(argv[1], "r");
        if (batch_file == NULL) {
            perror("Error opening batch file");
            return 1;
        }
        shell_loop(batch_file);
        fclose(batch_file);
    } else {
        shell_loop(stdin); // Interactive mode
    }

    return 0;
}
