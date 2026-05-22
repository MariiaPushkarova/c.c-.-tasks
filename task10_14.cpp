#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <windows.h>

#define N 100

// Запис про людину
struct Person {

    int nameIndex;   // номер імені в масиві L
    char gender;     // 'M' або 'F'
    double height;   // зріст
};

// Середній зріст жінок
double averageWomenHeight(
    struct Person P[],
    int size) {

    int i;
    double sum = 0;
    int count = 0;

    for (i = 0; i < size; i++) {

        if (P[i].gender == 'F' ||
            P[i].gender == 'f') {

            sum += P[i].height;

            count++;
        }
    }

    if (count == 0)
        return 0;

    return sum / count;
}

// Ім'я найвищого чоловіка
void tallestManName(
    char L[][50],
    struct Person P[],
    int size) {

    int i;
    int index = -1;

    double maxHeight = -1;

    for (i = 0; i < size; i++) {

        if ((P[i].gender == 'M' ||
            P[i].gender == 'm')
            &&
            P[i].height > maxHeight) {

            maxHeight = P[i].height;

            index = P[i].nameIndex;
        }
    }

    if (index != -1) {

        printf("\nНайвищий чоловік: %s\n",
            L[index]);
    }
    else {

        printf("\nЧоловіків немає.\n");
    }
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int n, i;

    char L[N][50];

    struct Person P[N];

    printf("Введіть кількість людей: ");
    scanf("%d", &n);

    for (i = 0; i < n; i++) {

        printf("\nІм'я %d: ", i);

        scanf("%s", L[i]);

        P[i].nameIndex = i;

        printf("Стать (M/F): ");
        scanf(" %c", &P[i].gender);

        printf("Зріст: ");
        scanf("%lf", &P[i].height);
    }

    double avg =
        averageWomenHeight(P, n);

    printf("\nСередній зріст жінок = %.2lf\n",
        avg);

    tallestManName(L, P, n);

    return 0;
}