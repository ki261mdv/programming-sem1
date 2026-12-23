#include <stdio.h>
#include <stddef.h>

int find_min(const int *start, size_t size, int *min, ptrdiff_t *index)
{
    if (start == NULL || min == NULL || index == NULL || size == 0) {
        return 1;
    }

    const int *end = start + size;
    const int *min_ptr = start;

    for (const int *ptr = start + 1; ptr < end; ptr++) {
        if (*ptr < *min_ptr) {
            min_ptr = ptr;
        }
    }

    *min = *min_ptr;
    *index = min_ptr - start;

    return 0;
}

int main(void)
{
    const int buffer[] = {34, 8, -2, 19, -11, 56, 4, -11, 23};
    const size_t size = sizeof(buffer) / sizeof(*buffer);
    int min = 0;
    ptrdiff_t index = 0;

    printf("Масив:");
    for (size_t i = 0; i < size; i++) {
        printf(" %d", *(buffer + i));
    }
    printf("\n");

    if (find_min(buffer, size, &min, &index) != 0) {
        printf("Помилка вхідних даних\n");
        return 1;
    }

    printf("Мінімальний елемент: %d\n", min);
    printf("Індекс: %td (порядковий номер: %td)\n", index, index + 1);

    return 0;
}
