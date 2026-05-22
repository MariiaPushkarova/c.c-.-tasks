#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int isOdd(int n) {
    return n % 2 != 0;
}

int lastDigitIs5(int n) {
    return n % 10 == 5;
}

int isMultiple(int n, int m) {
    return n % m == 0;
}

int bothMultiple(int n, int k, int m) {
    return n % m == 0 && k % m == 0;
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, k, m;

    printf("Введіть n: ");
    scanf("%d", &n);

    printf("Введіть k: ");
    scanf("%d", &k);

    printf("Введіть m: ");
    scanf("%d", &m);

    printf("\nа) n непарне: %d\n", isOdd(n));

    printf("б) Остання цифра n = 5: %d\n",
        lastDigitIs5(n));

    printf("в) n кратне m: %d\n",
        isMultiple(n, m));

    printf("г) n і k кратні m: %d\n",
        bothMultiple(n, k, m));

    return 0;
}