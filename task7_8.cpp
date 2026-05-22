#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <math.h>
#include <windows.h>

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int N, i;
    int count = 0;

    printf("Введіть розмір масиву N: ");
    scanf("%d", &N);

    int a[100];

    printf("Введіть елементи масиву:\n");

    for (i = 0; i < N; i++) {
        scanf("%d", &a[i]);
    }

    for (i = 0; i < N; i++) {

        if (a[i] % 3 == 0) {

            int root = round(cbrt(a[i]));

            if (root * root * root == a[i]) {
                count++;
            }
        }
    }

    printf("\nКількість чисел = %d\n", count);

    return 0;
}