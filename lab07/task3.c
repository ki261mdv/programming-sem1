#include <stdio.h>
#include <stdint.h>

typedef struct {
    char location[32];
    uint32_t id;
    float temperature;
    float humidity;
    uint8_t active;
} Sensor;

static int fail(FILE *file, const char *message)
{
    printf("%s\n", message);
    fclose(file);
    return 1;
}

int main(void)
{
    FILE *file = fopen("database.bin", "rb+");
    if (file == NULL) {
        printf("Помилка відкриття файлу\n");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        return fail(file, "Помилка позиціонування");
    }

    long count = ftell(file) / (long)sizeof(Sensor);
    long index = 0;

    printf("Введіть номер запису (0..%ld): ", count - 1);
    if (scanf("%ld", &index) != 1 || index < 0 || index >= count) {
        return fail(file, "Номер поза межами файлу");
    }

    long offset = index * (long)sizeof(Sensor);
    Sensor sensor;

    if (fseek(file, offset, SEEK_SET) != 0 || fread(&sensor, sizeof sensor, 1, file) != 1) {
        return fail(file, "Помилка читання");
    }

    printf("\nЗміщення: %ld байтів\n", offset);
    printf("Поточні дані: ID=%u, %s, T=%.1f, RH=%.1f, active=%u\n", (unsigned)sensor.id,
           sensor.location, sensor.temperature, sensor.humidity, (unsigned)sensor.active);

    unsigned id = 0;
    unsigned active = 0;

    printf("Нові значення (ID локація температура вологість активність): ");
    if (scanf("%u %31s %f %f %u", &id, sensor.location, &sensor.temperature,
              &sensor.humidity, &active) != 5 || active > 1) {
        return fail(file, "Некоректні дані");
    }
    sensor.id = id;
    sensor.active = (uint8_t)active;

    if (fseek(file, offset, SEEK_SET) != 0 || fwrite(&sensor, sizeof sensor, 1, file) != 1) {
        return fail(file, "Помилка запису");
    }

    if (fclose(file) != 0) {
        printf("Помилка закриття файлу\n");
        return 1;
    }

    printf("\nЗапис %ld оновлено\n", index);
    return 0;
}
