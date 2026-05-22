#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, i;

    printf("Введіть n: ");
    scanf("%d", &n);

    int a[100];

    for (i = 0; i < n; i++) {

        printf("a[%d] = ", i);

        scanf("%d", &a[i]);
    }

    int minSum = a[0] + a[1];

    for (i = 1; i < n - 1; i++) {

        int sum = a[i] + a[i + 1];

        if (sum < minSum) {

            minSum = sum;
        }
    }

    printf("\nМінімальна сума = %d\n", minSum);

    return 0;
}