#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("my-unzip: file1 [file2 ...]\n");
        return 1;
    }

    for (int i = 1; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL) {
            printf("my-unzip: cannot open file\n");
            return 1;
        }

        int count;
        char character;

        while (fread(&count, sizeof(int), 1, fp) == 1) {
            if (fread(&character, sizeof(char), 1, fp) != 1) {
                break;
            }

            for (int j = 0; j < count; j++) {
                printf("%c", character);
            }
        }

        fclose(fp);
    }

    return 0;
}