#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <windows.h>

int main() {
    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);
    double A, B, C;
    double arithmetic, harmonic;

    printf("Введіть числа у форматі:\n");
    printf("A=..., B=..., C=...\n");

    scanf("A=%lf", &A);
    scanf(" B=%lf", &B);
    scanf(" C=%lf", &C);

    arithmetic = (A + B + C) / 3.0;

    harmonic = 3.0 / (1.0 / A + 1.0 / B + 1.0 / C);

    printf("\nСереднє арифметичне:\n");
    printf("Науковий формат: %e\n", arithmetic);
    printf("Фіксована крапка: %f\n", arithmetic);

    printf("\nСереднє гармонічне:\n");
    printf("Науковий формат: %e\n", harmonic);
    printf("Фіксована крапка: %f\n", harmonic);

    return 0;
}