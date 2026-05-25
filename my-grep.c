#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void grep_file(FILE *fp, char *searchterm) {
    char *line = NULL;
    size_t len = 0;

    while (getline(&line, &len, fp) != -1) {
        if (strstr(line, searchterm) != NULL) {
            printf("%s", line);
        }
    }

    free(line);
}

int main(int argc, char *argv[]) {
    if (argc == 1) {
        printf("my-grep: searchterm [file ...]\n");
        return 1;
    }

    char *searchterm = argv[1];

    if (argc == 2) {
        grep_file(stdin, searchterm);
        return 0;
    }

    for (int i = 2; i < argc; i++) {
        FILE *fp = fopen(argv[i], "r");

        if (fp == NULL) {
            printf("my-grep: cannot open file\n");
            return 1;
        }

        grep_file(fp, searchterm);
        fclose(fp);
    }

    return 0;
}