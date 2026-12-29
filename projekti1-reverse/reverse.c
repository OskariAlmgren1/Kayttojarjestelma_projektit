
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

typedef struct node {
    char *line;
    struct node *next;
} Node;

void *allocate(size_t size) {
    void *memory = malloc(size);

    if (memory == NULL) {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }
    return memory;
}

FILE *open_file(char *name, char *mode) {
    FILE *file = fopen(name, mode);

    if (file == NULL) {
        fprintf(stderr, "error: cannot open file '%s'\n", name);
        exit(1);
    }
    return file;
}


int same_file(char *name1, char *name2) {
    struct stat info1, info2;

    if (strcmp(name1, name2) == 0) {
        return 1;
    }
    if (stat(name1, &info1) != 0 || stat(name2, &info2) != 0) {
        return 0;   
    }
    return info1.st_dev == info2.st_dev && info1.st_ino == info2.st_ino;
}

Node *read_lines(FILE *input) {
    Node *first = NULL;
    char *line = NULL;
    size_t size = 0;

    while (getline(&line, &size, input) != -1) {
        Node *node = allocate(sizeof(Node));

        line[strcspn(line, "\n")] = '\0';  
        node->line = allocate(strlen(line) + 1);
        strcpy(node->line, line);
        node->next = first;
        first = node;
    }

    if (!feof(input)) {
        fprintf(stderr, "error: cannot read input\n");
        exit(1);
    }

    free(line);
    return first;
}

void print_lines(Node *node, FILE *output) {
    while (node != NULL) {
        fprintf(output, "%s\n", node->line);
        node = node->next;
    }
}

void free_lines(Node *node) {
    while (node != NULL) {
        Node *next = node->next;

        free(node->line);
        free(node);
        node = next;
    }
}

int main(int argc, char *argv[]) {
    FILE *input = stdin;
    FILE *output = stdout;
    Node *lines;

    if (argc > 3) {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        exit(1);
    }

    if (argc == 3 && same_file(argv[1], argv[2])) {
        fprintf(stderr, "Input and output file must differ\n");
        exit(1);
    }

    if (argc >= 2) {
        input = open_file(argv[1], "r");
    }
    if (argc == 3) {
        output = open_file(argv[2], "w");
    }

    lines = read_lines(input);
    print_lines(lines, output);
    free_lines(lines);

    fclose(input);
    fclose(output);
    return 0;
}
