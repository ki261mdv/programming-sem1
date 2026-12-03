#include <stdio.h>
#include <stdint.h>

#define SENSOR_SHIFT 0
#define SENSOR_MASK  0xFFu
#define MODE_SHIFT   8
#define MODE_MASK    0x0Fu
#define ALARM_SHIFT  12
#define ALARM_MASK   0x01u
#define CHANNEL_SHIFT 13
#define CHANNEL_MASK 0x07u

uint16_t pack_telemetry(unsigned sensor, unsigned mode,
                        unsigned alarm, unsigned channel);
void unpack_telemetry(uint16_t word, unsigned *sensor, unsigned *mode,
                      unsigned *alarm, unsigned *channel);

int main(void)
{
    unsigned sensor = 173, mode = 9, alarm = 1, channel = 5;

    printf("Початкові параметри:\n");
    printf("  Код сенсора = %u\n  Режим       = %u\n  Тривога     = %u\n  Канал       = %u\n",
           sensor, mode, alarm, channel);

    uint16_t word = pack_telemetry(sensor, mode, alarm, channel);
    printf("\nСформоване слово пакета: 0x%04X\n", word);

    unsigned s2, m2, a2, c2;
    unpack_telemetry(word, &s2, &m2, &a2, &c2);
    printf("\nПісля розпакування:\n");
    printf("  Код сенсора = %u\n  Режим       = %u\n  Тривога     = %u\n  Канал       = %u\n",
           s2, m2, a2, c2);

    int ok = (s2 == sensor && m2 == mode && a2 == alarm && c2 == channel);
    printf("\nПараметри %s.\n", ok ? "ідентичні" : "НЕ збігаються");
    return ok ? 0 : 1;
}

uint16_t pack_telemetry(unsigned sensor, unsigned mode,
                        unsigned alarm, unsigned channel)
{
    uint16_t w = 0;
    w |= (uint16_t)((sensor  & SENSOR_MASK)  << SENSOR_SHIFT);
    w |= (uint16_t)((mode    & MODE_MASK)    << MODE_SHIFT);
    w |= (uint16_t)((alarm   & ALARM_MASK)   << ALARM_SHIFT);
    w |= (uint16_t)((channel & CHANNEL_MASK) << CHANNEL_SHIFT);
    return w;
}

void unpack_telemetry(uint16_t word, unsigned *sensor, unsigned *mode,
                      unsigned *alarm, unsigned *channel)
{
    *sensor  = (word >> SENSOR_SHIFT)  & SENSOR_MASK;
    *mode    = (word >> MODE_SHIFT)    & MODE_MASK;
    *alarm   = (word >> ALARM_SHIFT)   & ALARM_MASK;
    *channel = (word >> CHANNEL_SHIFT) & CHANNEL_MASK;
}
