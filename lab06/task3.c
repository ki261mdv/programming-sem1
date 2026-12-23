#include <stdio.h>
#include <stdlib.h>

static void free_matrix(int **matrix, int rows)
{
    if (matrix == NULL) {
        return;
    }

    for (int i = 0; i < rows; i++) {
        free(matrix[i]);
        matrix[i] = NULL;
    }

    free(matrix);
}

static int **create_matrix(int rows, int cols)
{
    int **matrix = calloc((size_t)rows, sizeof *matrix);
    if (matrix == NULL) {
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        matrix[i] = malloc((size_t)cols * sizeof *matrix[i]);
        if (matrix[i] == NULL) {
            free_matrix(matrix, rows);
            return NULL;
        }
    }

    return matrix;
}

int main(void)
{
    int rows = 0;
    int cols = 0;

    printf("Введіть кількість рядків і стовпців: ");
    if (scanf("%d %d", &rows, &cols) != 2 || rows <= 0 || cols <= 0) {
        printf("Некоректні розміри\n");
        return 1;
    }

    int **matrix = create_matrix(rows, cols);
    if (matrix == NULL) {
        printf("Помилка виділення пам'яті\n");
        return 1;
    }

    printf("\n");
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            matrix[i][j] = (i + 1) * (j + 1);
            printf("%4d", matrix[i][j]);
        }
        printf("\n");
    }

    free_matrix(matrix, rows);
    matrix = NULL;

    return 0;
}
