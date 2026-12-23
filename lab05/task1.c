#include <stdio.h>
#include <stddef.h>

int analyze(const int *data, const size_t *size, int *min, int *max)
{
    if (data == NULL || size == NULL || min == NULL || max == NULL || *size == 0) {
        return 1;
    }

    const int *end = data + *size;
    *min = *data;
    *max = *data;

    for (const int *ptr = data + 1; ptr < end; ptr++) {
        if (*ptr < *min) {
            *min = *ptr;
        }
        if (*ptr > *max) {
            *max = *ptr;
        }
    }

    return 0;
}

int main(void)
{
    const int data[] = {12, -7, 45, 3, 0, 28, -15, 9};
    const size_t size = sizeof(data) / sizeof(*data);
    int min = 0;
    int max = 0;

    printf("Масив:");
    for (const int *ptr = data; ptr < data + size; ptr++) {
        printf(" %d", *ptr);
    }
    printf("\n");

    if (analyze(data, &size, &min, &max) != 0) {
        printf("Помилка вхідних даних\n");
        return 1;
    }

    printf("Мінімум: %d\nМаксимум: %d\n", min, max);
    printf("Перевірка NULL, код: %d\n", analyze(NULL, &size, &min, &max));
    printf("Перевірка порожнього масиву, код: %d\n", analyze(data, &(size_t){0}, &min, &max));

    return 0;
}
