#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

void process_file(const char *in_path, const char *out_path, int shift) {
    FILE *in = fopen(in_path, "r");
    FILE *out = fopen(out_path, "w");
    if (!in || !out) {
        perror("File error");
        exit(EXIT_FAILURE);
    }

    int ch;
    while ((ch = fgetc(in)) != EOF) {
        if (isupper(ch)) {
            ch = ((ch - 'A' + shift + 26) % 26) + 'A';
        } else if (islower(ch)) {
            ch = ((ch - 'a' + shift + 26) % 26) + 'a';
        }
        fputc(ch, out);
    }

    fclose(in);
    fclose(out);
}

int main() {
    // Create a sample input file
    FILE *sample = fopen("message.txt", "w");
    fprintf(sample, "Hello, GitHub! C Programming 101.\n");
    fclose(sample);

    int key = 4;
    process_file("message.txt", "encrypted.txt", key);
    process_file("encrypted.txt", "decrypted.txt", -key);

    printf("Encryption and decryption complete. Check decrypted.txt.\n");
    return 0;
}