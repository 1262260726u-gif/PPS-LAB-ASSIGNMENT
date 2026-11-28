#include <stdio.h>
#include <stdlib.h>

int main() {
    FILE *sourceFile, *destFile;
    char sourceName[100], destName[100];
    int ch;

    printf("Enter source file name: ");
    scanf("%s", sourceName);
    printf("Enter destination file name: ");
    scanf("%s", destName);

    sourceFile = fopen(sourceName, "r");
    if (sourceFile == NULL) {
        printf("Error: Cannot open source file '%s'.\n", sourceName);
        exit(1);
    }

    destFile = fopen(destName, "w");
    if (destFile == NULL) {
        printf("Error: Cannot open/create destination file '%s'.\n", destName);
        fclose(sourceFile);
        exit(1);
    }

    // Read character by character and write to destination
    while ((ch = fgetc(sourceFile)) != EOF) {
        fputc(ch, destFile);
    }

    printf("File copied successfully from '%s' to '%s'.\n", sourceName, destName);

    fclose(sourceFile);
    fclose(destFile);

    return 0;
}