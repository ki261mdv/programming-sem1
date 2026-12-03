#include <stdio.h>

unsigned long long factorial(unsigned int n);
unsigned long long get_total_multiplications(void);
unsigned long long track_multiplications(unsigned int added);

int main(void)
{
    int count;
    printf("Скільки чисел обчислити? ");
    if (scanf("%d", &count) != 1 || count <= 0) {
        printf("Некоректне значення.\n");
        return 1;
    }

    for (int i = 1; i <= count; i++) {
        unsigned int n;
        printf("Введіть n (0..20) для числа #%d: ", i);
        if (scanf("%u", &n) != 1 || n > 20) {
            printf("Некоректне n (для unsigned long long допустимо 0..20).\n");
            return 1;
        }
        unsigned long long f = factorial(n);
        printf("%u! = %llu\n", n, f);
        printf("Сумарна кількість множень за всі виклики: %llu\n",
               get_total_multiplications());
    }
    return 0;
}

unsigned long long track_multiplications(unsigned int added)
{
    static unsigned long long total = 0;
    total += added;
    return total;
}

unsigned long long get_total_multiplications(void)
{
    return track_multiplications(0);
}

unsigned long long factorial(unsigned int n)
{
    unsigned long long result = 1;
    unsigned int mults = 0;
    for (unsigned int i = 2; i <= n; i++) {
        result *= i;
        mults++;
    }
    track_multiplications(mults);
    return result;
}
