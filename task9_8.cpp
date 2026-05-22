#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, i;
    char choice;

    do {

        printf("\nВведіть розмір вектора: ");
        scanf("%d", &n);

        double a[100];
        double sum = 0;
        double average;
        double variance = 0;

        printf("Введіть елементи:\n");

        for (i = 0; i < n; i++) {

            printf("a[%d] = ", i);

            scanf("%lf", &a[i]);

            sum += a[i];
        }

        average = sum / n;

        for (i = 0; i < n; i++) {

            variance +=
                (a[i] - average) *
                (a[i] - average);
        }

        variance /= n;

        printf("\nСереднє арифметичне = %lf\n",
            average);

        printf("Дисперсія = %lf\n",
            variance);

        printf("\nПродовжити? (y/n): ");
        scanf(" %c", &choice);

    } while (choice == 'y' || choice == 'Y');

    return 0;
}