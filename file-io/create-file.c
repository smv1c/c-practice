#include <stdio.h>

#define MAX_FILENAME_LEN 32

int main(void) {

    FILE *file;
    char filename[MAX_FILENAME_LEN];
    printf("Enter filename to create file: ");
    scanf("%s", filename);

    file = fopen(filename, "w");
    if (file == NULL) {
        perror("Error occured while creating file");
        return 1;
    }

    fclose(file);
    printf("File %s successfully created\n", filename);

    return 0;
}