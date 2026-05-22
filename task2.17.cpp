#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

double sigmweight(double x) {
    return x / (1 + exp(-x));
}

double sigmweight_derivative(double x) {
    double ex = exp(-x);

    return 1.0 / (1 + ex) + (x * ex) / ((1 + ex) * (1 + ex));
}

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    double x;

    printf("Введіть x: ");
    scanf("%lf", &x);

    printf("f(x) = %lf\n", sigmweight(x));
    printf("f'(x) = %lf\n", sigmweight_derivative(x));

    return 0;
}