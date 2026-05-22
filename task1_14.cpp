#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    double a, t, v;
    double s, time_to_v;

    printf("Введіть прискорення a: ");
    scanf("%lf", &a);

    printf("Введіть час руху t: ");
    scanf("%lf", &t);

    printf("Введіть швидкість v: ");
    scanf("%lf", &v);

    s = a * t * t / 2;
    time_to_v = v / a;

    printf("Відстань s = %.2lf\n", s);
    printf("Час досягнення швидкості v = %.2lf\n", time_to_v);

    return 0;
}