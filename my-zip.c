#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("my-zip: file1 [file2 ...]\n");
        return 1;
    }

    int count = 0;
    int current;
    int previous = EOF;

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL) {
            printf("my-zip: cannot open file\n");
            return 1;
        }

        while ((current = fgetc(fp)) != EOF) {
            if (previous == EOF) {
                previous = current;
                count = 1;
            } else if (current == previous) {
                count++;
            } else {
                fwrite(&count, sizeof(int), 1, stdout);
                fputc(previous, stdout);

                previous = current;
                count = 1;
            }
        }

        fclose(fp);
    }

    if (previous != EOF) {
        fwrite(&count, sizeof(int), 1, stdout);
        fputc(previous, stdout);
    }

    return 0;
}