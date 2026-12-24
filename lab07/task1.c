#include <stdio.h>
#include <stdint.h>

typedef struct {
    char location[32];
    uint32_t id;
    float temperature;
    float humidity;
    uint8_t active;
} Sensor;

int main(void)
{
    const Sensor sensors[] = {
        {"Житомир", 101, -3.5f, 85.0f, 1},
        {"Бердичів", 102, -1.2f, 72.5f, 1},
        {"Коростень", 103, -7.8f, 91.0f, 1},
        {"Малин", 104, -4.0f, 78.0f, 0},
        {"Овруч", 105, -9.3f, 66.0f, 1},
        {"Звягель", 106, -2.6f, 88.5f, 0}
    };
    const size_t count = sizeof(sensors) / sizeof(sensors[0]);

    printf("Розмір структури Sensor: %zu байтів\n", sizeof(Sensor));

    FILE *file = fopen("database.bin", "wb");
    if (file == NULL) {
        printf("Помилка відкриття файлу\n");
        return 1;
    }

    size_t written = fwrite(sensors, sizeof(Sensor), count, file);
    if (written != count) {
        printf("Помилка запису: %zu з %zu\n", written, count);
        fclose(file);
        return 1;
    }

    if (fclose(file) != 0) {
        printf("Помилка закриття файлу\n");
        return 1;
    }

    printf("Записано структур: %zu\n", written);
    return 0;
}
