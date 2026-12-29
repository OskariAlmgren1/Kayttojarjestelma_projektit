
#include <fcntl.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/wait.h>
#include <unistd.h>

#define WHITESPACE " \t\r\n"

char **search_path = NULL;
int path_count = 0;

void print_error(char *reason) {
    fprintf(stderr, "An error has occurred: %s\n", reason);
}

void *allocate(size_t size) {
    void *memory = malloc(size);

    if (memory == NULL) {
        print_error("malloc failed");
        exit(1);
    }
    return memory;
}

char **split_words(char *text, int *count) {
    char **words = allocate((strlen(text) / 2 + 2) * sizeof(char *));
    char *word = strtok(text, WHITESPACE);
    int n = 0;

    while (word != NULL) {
        words[n] = word;
        n++;
        word = strtok(NULL, WHITESPACE);
    }
    words[n] = NULL;
    *count = n;
    return words;
}

void set_path(char **directories, int count) {
    for (int i = 0; i < path_count; i++) {
        free(search_path[i]);
    }
    free(search_path);

    search_path = allocate((count + 1) * sizeof(char *));
    for (int i = 0; i < count; i++) {
        search_path[i] = allocate(strlen(directories[i]) + 1);
        strcpy(search_path[i], directories[i]);
    }
    path_count = count;
}

char *find_program(char *name) {
    for (int i = 0; i < path_count; i++) {
        char *full_name = allocate(strlen(search_path[i]) + strlen(name) + 2);

        sprintf(full_name, "%s/%s", search_path[i], name);
        if (access(full_name, X_OK) == 0) {
            return full_name;
        }
        free(full_name);
    }
    return NULL;
}

void redirect_output(char *name) {
    int file = open(name, O_WRONLY | O_CREAT | O_TRUNC, 0644);

    if (file < 0) {
        print_error("cannot open output file");
        _exit(1);
    }
    if (dup2(file, STDOUT_FILENO) < 0 || dup2(file, STDERR_FILENO) < 0) {
        print_error("cannot redirect output");
        _exit(1);
    }
    close(file);
}

int start_program(char **words, char *output_file) {
    char *program = find_program(words[0]);
    pid_t pid;

    if (program == NULL) {
        print_error("command not found");
        return 0;
    }

    pid = fork();
    if (pid == 0) {
        if (output_file != NULL) {
            redirect_output(output_file);
        }
        execv(program, words);

        print_error("cannot run program");
        _exit(1);
    }

    free(program);
    if (pid < 0) {
        print_error("cannot create process");
        return 0;
    }
    return 1;
}

int run_builtin(char **words, int count) {
    if (strcmp(words[0], "exit") == 0) {
        if (count == 1) {
            exit(0);
        }
        print_error("exit does not take arguments");
    } else if (strcmp(words[0], "cd") == 0) {
        if (count != 2) {
            print_error("cd takes exactly one argument");
        } else if (chdir(words[1]) != 0) {
            print_error("cannot change directory");
        }
    } else if (strcmp(words[0], "path") == 0) {
        set_path(&words[1], count - 1);
    } else {
        return 0;
    }
    return 1;
}

int run_command(char *text) {
    char *command = strsep(&text, ">");
    char *output_file = NULL;
    int started = 0;
    int count;
    char **words = split_words(command, &count);

    if (text != NULL) {
        output_file = strtok(text, WHITESPACE);
        if (count == 0 || output_file == NULL ||
            strchr(output_file, '>') != NULL ||
            strtok(NULL, WHITESPACE) != NULL) {
            print_error("invalid redirection");
            free(words);
            return 0;
        }
    }

    if (count > 0 && !run_builtin(words, count)) {
        started = start_program(words, output_file);
    }
    free(words);
    return started;
}

void run_line(char *line) {
    int running = 0;
    char *command;

    while ((command = strsep(&line, "&")) != NULL) {
        running += run_command(command);
    }

    for (int i = 0; i < running; i++) {
        wait(NULL);
    }
}

int main(int argc, char *argv[]) {
    char *default_path[] = {"/bin"};
    FILE *input = stdin;
    char *line = NULL;
    size_t size = 0;

    if (argc > 2) {
        print_error("too many arguments, usage: wish [batch file]");
        exit(1);
    }
    if (argc == 2) {
        input = fopen(argv[1], "r");
        if (input == NULL) {
            print_error("cannot open batch file");
            exit(1);
        }
    }
    set_path(default_path, 1);

    while (1) {
        if (input == stdin) {
            printf("wish> ");
            fflush(stdout);
        }

        if (getline(&line, &size, input) == -1) {
            if (ferror(input)) {
                print_error("cannot read commands");
                exit(1);
            }
            exit(0);   
        }
        run_line(line);
    }
}
