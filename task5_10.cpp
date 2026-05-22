#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, i;

    double u[100], v[100];

    printf("Введіть n: ");
    scanf("%d", &n);

    // Початкові значення
    u[0] = 0;
    u[1] = 0;

    v[0] = 1;
    v[1] = 1;

    // Обчислення рекурентних формул
    for (i = 2; i <= n; i++) {

        u[i] = (u[i - 1]
            - u[i - 2] * v[i - 1]
            - v[i - 2])
            / (1 + pow(u[i - 1], 2)
                + pow(v[i - 1], 2));

        v[i] = (u[i - 1] - v[i - 1])
            / (fabs(u[i - 2] + v[i - 1]) + 2);
    }

    printf("\nu[%d] = %lf\n", n, u[n]);
    printf("v[%d] = %lf\n", n, v[n]);

    return 0;
}