#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>
#include <float.h>

double ReLu(double x) {

    if (x > 0)
        return x;

    return 0;
}

double ReLu_derivative(double x) {

    if (x > 0)
        return 1;

    return 0;
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    double x;

    printf("Введіть x: ");
    scanf("%lf", &x);

    printf("ReLu(x) = %lf\n", ReLu(x));

    printf("ReLu'(x) = %lf\n",
        ReLu_derivative(x));

    return 0;
}