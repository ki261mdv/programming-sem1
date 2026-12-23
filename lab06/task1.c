#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(void)
{
    int n = 0;

    printf("Введіть розмір масиву N: ");
    if (scanf("%d", &n) != 1 || n <= 0) {
        printf("Некоректний розмір\n");
        return 1;
    }

    double *array = malloc((size_t)n * sizeof *array);
    if (array == NULL) {
        printf("Помилка: недостатньо оперативної пам'яті\n");
        return 1;
    }

    printf("Введіть %d чисел: ", n);
    for (int i = 0; i < n; i++) {
        if (scanf("%lf", &array[i]) != 1) {
            printf("Некоректне значення\n");
            free(array);
            array = NULL;
            return 1;
        }
    }

    double log_sum = 0.0;
    int count = 0;
    for (int i = 0; i < n; i++) {
        if (array[i] > 0.0) {
            log_sum += log(array[i]);
            count++;
        }
    }

    printf("\nМасив:");
    for (int i = 0; i < n; i++) {
        printf(" %.2f", array[i]);
    }
    printf("\n");

    if (count > 0) {
        printf("Середнє геометричне додатних елементів: %.4f\n", exp(log_sum / count));
    } else {
        printf("Додатних елементів немає\n");
    }

    free(array);
    array = NULL;

    return 0;
}
