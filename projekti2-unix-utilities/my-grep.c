
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void search_file(char *term, FILE *file) {
    char *line = NULL;
    size_t size = 0;

    while (getline(&line, &size, file) != -1) {
        if (strstr(line, term) != NULL) {
            printf("%s", line);
        }
    }
    free(line);
}

int main(int argc, char *argv[]) {
    if (argc < 2) {
        printf("my-grep: searchterm [file ...]\n");
        exit(1);
    }

    if (argc == 2) {
        search_file(argv[1], stdin);
        return 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");

        if (file == NULL) {
            printf("my-grep: cannot open file\n");
            exit(1);
        }
        search_file(argv[1], file);
        fclose(file);
    }
    return 0;
}
