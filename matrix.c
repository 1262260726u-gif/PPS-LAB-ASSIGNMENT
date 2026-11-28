#include <stdio.h>

#define ROWS 3
#define COLS 3

void transpose(int (*src)[COLS], int (*dst)[ROWS]) {
    for (int i = 0; i < ROWS; i++) {
        for (int j = 0; j < COLS; j++) {
            *(*(dst + j) + i) = *(*(src + i) + j);
        }
    }
}

void print_matrix(int rows, int cols, int matrix[rows][cols]) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%4d", matrix[i][j]);
        }
        printf("\n");
    }
}

int main() {
    int grid[ROWS][COLS] = {
        {1, 2, 3},
        {4, 5, 6},
        {7, 8, 9}
    };
    int result[COLS][ROWS];

    transpose(grid, result);

    printf("Original Matrix:\n");
    print_matrix(ROWS, COLS, grid);

    printf("\nTransposed Matrix:\n");
    print_matrix(COLS, ROWS, result);
    return 0;
}