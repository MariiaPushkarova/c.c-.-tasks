#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    double x, e;
    double y = 1;
    double a = 1;
    int k = 1;

    printf("Введіть x (|x| < 1): ");
    scanf("%lf", &x);

    printf("Введіть e: ");
    scanf("%lf", &e);

    while (fabs(a) >= e) {

        a = a * (-(2.0 * k - 1) * x)
            / (2.0 * k);

        y += a;

        k++;
    }

    printf("\ny = %lf\n", y);

    return 0;
}