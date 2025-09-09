// Adeolu Adeogun
// 23367453
// I acknowledge DCU's Academic Integrity Policy

#include "customshell.h"

// Change directory
void change_directory(char **args) {
    if (args[1] == NULL) {
        fprintf(stderr, "cd: missing argument\n");
    } else {
        if (chdir(args[1]) != 0) {
            perror("cd");
        }
    }
}

// Clear the screen
void clear_screen() {
    system("clear");
}

// List directory contents
void list_directory(char **args) {
    DIR *dir;
    struct dirent *entry;
    char *path = args[1] ? args[1] : ".";

    dir = opendir(path);
    if (dir == NULL) {
        perror("dir");
        return;
    }

    while ((entry = readdir(dir)) != NULL) {
        printf("%s\n", entry->d_name);
    }
    closedir(dir);
}

// List environment variables
void list_environment() {
    extern char **environ;
    for (char **env = environ; *env != NULL; env++) {
        printf("%s\n", *env);
    }
}

// Echo a message
void echo_message(char **args) {
    for (int i = 1; args[i] != NULL; i++) {
        printf("%s ", args[i]);
    }
    printf("\n");
}

// Display help
void display_help() {
    system("more readme.txt");
}

// Pause the shell
void pause_shell() {
    printf("Press Enter to continue...\n");
    while (getchar() != '\n'); // Wait for Enter key
}

// Quit the shell
void quit_shell() {
    printf("Exiting shell...\n");
    exit(0);
}
