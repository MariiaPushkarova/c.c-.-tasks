#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <windows.h>

int isConsonant(char c) {

    c = tolower(c);

    return (c >= 'a' && c <= 'z') &&
        !(c == 'a' || c == 'e' ||
            c == 'i' || c == 'o' ||
            c == 'u');
}

int hasDoubleConsonant(char word[]) {

    int i;

    for (i = 0; word[i + 1] != '\0'; i++) {

        if (tolower(word[i]) ==
            tolower(word[i + 1]) &&

            isConsonant(word[i])) {

            return 1;
        }
    }

    return 0;
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    char text[1000];

    printf("Введіть англійський текст:\n");

    fgets(text, sizeof(text), stdin);

    int totalWords = 0;
    int count = 0;

    char* token =
        strtok(text, " ,.!?;:\n\t");

    while (token != NULL) {

        totalWords++;

        if (hasDoubleConsonant(token)) {

            count++;
        }

        token =
            strtok(NULL,
                " ,.!?;:\n\t");
    }

    double percent = 0;

    if (totalWords > 0) {

        percent =
            (double)count * 100 /
            totalWords;
    }

    printf("\nСлів з подвійною "
        "приголосною: %d\n",
        count);

    printf("Усього слів: %d\n",
        totalWords);

    printf("Відсоток = %.2lf%%\n",
        percent);

    return 0;
}