#include <stdio.h>
#include <stdint.h>
#include <stddef.h>

#define SET_BIT_POS 4
#define CLEAR_BIT_POS 11
#define TOGGLE_BIT_POS 23
#define CHECK_BIT_POS 31

void configure_register(uint32_t *reg)
{
    if (reg == NULL) {
        return;
    }

    *reg |= (UINT32_C(1) << SET_BIT_POS);
    *reg &= ~(UINT32_C(1) << CLEAR_BIT_POS);
    *reg ^= (UINT32_C(1) << TOGGLE_BIT_POS);
}

int check_status_flag(const uint32_t *reg, uint8_t bit_pos)
{
    if (reg == NULL || bit_pos > 31) {
        return 0;
    }

    return (*reg & (UINT32_C(1) << bit_pos)) != 0;
}

static void print_register(const char *label, const uint32_t *reg)
{
    printf("%s 0x%08X  ", label, (unsigned int)*reg);
    for (int bit = 31; bit >= 0; bit--) {
        printf("%d", check_status_flag(reg, (uint8_t)bit));
        if (bit % 8 == 0) {
            printf(" ");
        }
    }
    printf("\n");
}

int main(void)
{
    uint32_t reg = UINT32_C(0x80000800);

    print_register("До:   ", &reg);
    configure_register(&reg);
    print_register("Після:", &reg);
    printf("Біт %d: %d\n", CHECK_BIT_POS, check_status_flag(&reg, CHECK_BIT_POS));
    configure_register(NULL);

    return 0;
}
