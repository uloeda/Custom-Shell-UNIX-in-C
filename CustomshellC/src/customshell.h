#ifndef CUSTOMSHELL_H
#define CUSTOMSHELL_H

// Includes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <dirent.h>
#include <errno.h>
#include <fcntl.h>

// Function prototypes
void execute_external_command(char **args);
void change_directory(char **args);
void clear_screen();
void list_directory(char **args);
void list_environment();
void echo_message(char **args);
void display_help();
void pause_shell();
void quit_shell();

#endif
