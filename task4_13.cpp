#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, i;
    double x, y = 0;

    printf("Введіть n: ");
    scanf("%d", &n);

    printf("Введіть x: ");
    scanf("%lf", &x);

    for (i = n; i >= 1; i--) {

        y += i * pow(x, i - 1);
    }

    printf("y = %lf\n", y);

    return 0;
}