#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int gcd(int a, int b) {

    while (b != 0) {

        int temp = b;
        b = a % b;
        a = temp;
    }

    return a;
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, m, d;

    printf("Введіть n: ");
    scanf("%d", &n);

    printf("Введіть m: ");
    scanf("%d", &m);

    d = gcd(n, m);

    n /= d;
    m /= d;

    printf("Скорочений дріб: %d/%d\n", n, m);

    return 0;
}