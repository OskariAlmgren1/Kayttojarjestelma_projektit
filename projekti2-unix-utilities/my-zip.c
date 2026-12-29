
#include <stdio.h>
#include <stdlib.h>

void write_run(int count, char character) {
    fwrite(&count, sizeof(int), 1, stdout);
    fwrite(&character, sizeof(char), 1, stdout);
}

int main(int argc, char *argv[]) {
    int count = 0;      
    int previous = 0;   
    int current;        

    if (argc < 2) {
        printf("my-zip: file1 [file2 ...]\n");
        exit(1);
    }

    for (int i = 1; i < argc; i++) {
        FILE *file = fopen(argv[i], "r");

        if (file == NULL) {
            fprintf(stderr, "my-zip: cannot open file\n");
            exit(1);
        }

        while ((current = fgetc(file)) != EOF) {
            if (count > 0 && current != previous) {
                write_run(count, previous);
                count = 0;
            }
            previous = current;
            count++;
        }
        fclose(file);
    }

    if (count > 0) {
        write_run(count, previous);
    }
    return 0;
}
