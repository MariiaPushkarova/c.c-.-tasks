#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, i, j;

    printf("Введіть n: ");
    scanf("%d", &n);

    int size = 2 * n;

    int a[100][100];
    int b[100][100];

    printf("Введіть матрицю %d x %d:\n",
        size, size);

    for (i = 0; i < size; i++) {

        for (j = 0; j < size; j++) {

            scanf("%d", &a[i][j]);
        }
    }

    // Поворот на 90 градусів
    for (i = 0; i < size; i++) {

        for (j = 0; j < size; j++) {

            b[i][j] = a[size - 1 - j][i];
        }
    }

    printf("\nПовернута матриця:\n");

    for (i = 0; i < size; i++) {

        for (j = 0; j < size; j++) {

            printf("%4d", b[i][j]);
        }

        printf("\n");
    }

    return 0;
}