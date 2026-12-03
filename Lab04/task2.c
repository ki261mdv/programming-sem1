#include <stdio.h>
#include <stdint.h>

void set_bit(uint32_t *reg, unsigned int n);
void clear_bit(uint32_t *reg, unsigned int n);
void toggle_bit(uint32_t *reg, unsigned int n);
int  check_bit(uint32_t reg, unsigned int n);
void print_binary(uint32_t reg);

int main(void)
{
    uint32_t reg = 0x0000A0F0u;

    printf("Початковий стан регістра:\n");
    print_binary(reg);

    printf("\n1) set_bit(3) - встановлення біта 3:\n");
    set_bit(&reg, 3);
    print_binary(reg);

    printf("\n2) clear_bit(7) - скидання біта 7:\n");
    clear_bit(&reg, 7);
    print_binary(reg);

    printf("\n3) toggle_bit(12) - інвертування біта 12:\n");
    toggle_bit(&reg, 12);
    print_binary(reg);

    printf("\n4) toggle_bit(12) ще раз - повернення біта 12:\n");
    toggle_bit(&reg, 12);
    print_binary(reg);

    printf("\n5) check_bit(15) - перевірка біта 15: %d\n", check_bit(reg, 15));
    print_binary(reg);

    printf("\nПеревірка check_bit(14) (контрольний): %d\n", check_bit(reg, 14));
    return 0;
}

void set_bit(uint32_t *reg, unsigned int n)    { *reg |= (1u << n); }
void clear_bit(uint32_t *reg, unsigned int n)  { *reg &= ~(1u << n); }
void toggle_bit(uint32_t *reg, unsigned int n) { *reg ^= (1u << n); }
int  check_bit(uint32_t reg, unsigned int n)   { return (reg & (1u << n)) ? 1 : 0; }

void print_binary(uint32_t reg)
{
    printf("HEX: 0x%08X  BIN: ", reg);
    for (int i = 31; i >= 0; i--) {
        putchar((reg >> i) & 1u ? '1' : '0');
        if (i % 4 == 0 && i != 0) putchar(' ');
    }
    putchar('\n');
}
