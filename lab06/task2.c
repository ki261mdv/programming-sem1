#include <stdio.h>
#include <stdlib.h>

#define STOP_VALUE -999

int main(void)
{
    size_t capacity = 2;
    size_t size = 0;
    int value = 0;

    int *buffer = malloc(capacity * sizeof *buffer);
    if (buffer == NULL) {
        printf("Помилка виділення пам'яті\n");
        return 1;
    }

    printf("Вводьте цілі числа (%d - зупинка):\n", STOP_VALUE);

    while (scanf("%d", &value) == 1 && value != STOP_VALUE) {
        if (size == capacity) {
            size_t new_capacity = capacity * 2;
            int *temp = realloc(buffer, new_capacity * sizeof *buffer);

            if (temp == NULL) {
                printf("Помилка: недостатньо пам'яті\n");
                free(buffer);
                buffer = NULL;
                return 1;
            }

            buffer = temp;
            capacity = new_capacity;
            printf("Буфер розширено до %zu елементів\n", capacity);
        }

        buffer[size] = value;
        size++;
    }

    printf("Дані:");
    for (size_t i = 0; i < size; i++) {
        printf(" %d", buffer[i]);
    }
    printf("\nКількість: %zu, місткість: %zu\n", size, capacity);

    free(buffer);
    buffer = NULL;

    return 0;
}
