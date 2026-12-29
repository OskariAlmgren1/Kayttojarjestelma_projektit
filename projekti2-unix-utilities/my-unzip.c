
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    int count;
    char character;

    if (argc < 2) {
        printf("my-unzip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");

        if (file == NULL) {
            fprintf(stderr, "my-unzip: cannot open file\n");
            exit(1);
        }

        while (fread(&count, sizeof(int), 1, file) == 1 &&
               fread(&character, sizeof(char), 1, file) == 1) {
            for (int j = 0; j < count; j++) {
                printf("%c", character);
            }
        }
        fclose(file);
    }
    return 0;
}
