#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    char location[32];
    uint32_t id;
    float temperature;
    float humidity;
    uint8_t active;
} Sensor;

static void print_header(void)
{
    printf("+------+--------+--------+---------+------------------+\n");
    printf("| ID   | T, C   | RH, %%  | Active  | Location\n");
    printf("+------+--------+--------+---------+------------------+\n");
}

static void print_sensor(const Sensor *s)
{
    printf("| %-4u | %6.1f | %6.1f | %-7s | %s\n", (unsigned)s->id,
           s->temperature, s->humidity, s->active ? "yes" : "no", s->location);
}

int main(void)
{
    FILE *file = fopen("database.bin", "rb");
    if (file == NULL) {
        printf("Помилка відкриття файлу\n");
        return 1;
    }

    if (fseek(file, 0, SEEK_END) != 0) {
        fclose(file);
        return 1;
    }

    long bytes = ftell(file);
    if (bytes <= 0) {
        printf("Файл порожній або пошкоджений\n");
        fclose(file);
        return 1;
    }

    size_t count = (size_t)bytes / sizeof(Sensor);
    Sensor *sensors = malloc(count * sizeof *sensors);
    if (sensors == NULL) {
        printf("Помилка виділення пам'яті\n");
        fclose(file);
        return 1;
    }

    rewind(file);
    if (fread(sensors, sizeof *sensors, count, file) != count) {
        printf("Помилка читання\n");
        free(sensors);
        sensors = NULL;
        fclose(file);
        return 1;
    }

    printf("Розмір файлу: %ld байтів, записів: %zu\n\nУсі датчики:\n", bytes, count);
    print_header();
    for (size_t i = 0; i < count; i++) {
        print_sensor(&sensors[i]);
    }

    printf("\nДатчики з вологістю понад 80%%:\n");
    print_header();
    for (size_t i = 0; i < count; i++) {
        if (sensors[i].humidity > 80.0f) {
            print_sensor(&sensors[i]);
        }
    }

    size_t min = 0;
    for (size_t i = 1; i < count; i++) {
        if (sensors[i].temperature < sensors[min].temperature) {
            min = i;
        }
    }

    printf("\nДатчик з мінімальною температурою:\n");
    print_header();
    print_sensor(&sensors[min]);

    free(sensors);
    sensors = NULL;
    fclose(file);
    return 0;
}
