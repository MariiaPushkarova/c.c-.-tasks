#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    double x, y;

    printf("Введіть x: ");
    scanf("%lf", &x);

    y = cos(x);

    printf("cos(x) = %lf\n", y);

    return 0;
}