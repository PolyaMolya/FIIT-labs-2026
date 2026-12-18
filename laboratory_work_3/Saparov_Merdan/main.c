#include <iostream>
#include <stdlib.h>
#include <stdio.h>
#include <time.h>

int main()
{
    srand((unsigned int)time(NULL)); // Чтобы числа при каждом запуске были разными

    printf("Enter a number from 2 to 5\n");
    int n;
    scanf_s("%i", &n);
    if (n < 2 || n > 5) {
        return 0;
    }

    int* a = new int[n];

    // 1. Загадываем n неповторяющихся цифр
    for (int i = 0; i < n; i++) {
        int cifra, povtor;
        do {
            cifra = rand() % 10;
            povtor = 0;
            for (int j = 0; j < i; j++) {
                if (a[j] == cifra) {
                    povtor = 1; // Такая цифра уже есть, пробуем снова
                }
            }
        } while (povtor == 1);
        a[i] = cifra;
    }

    int y;
    int* b = new int[n];

    for (int i = 0; ; i++) {
        int korov = 0;
        int bik = 0;
        printf("Enter a number\n");
        scanf_s("%i", &y);

        // 2. Разбиваем введённое число на цифры с конца (без лишних if)
        int u = y;
        for (int j = n - 1; j >= 0; j--) {
            b[j] = u % 10;
            u = u / 10;
        }

        // 3. Считаем быков и коров
        for (int j = 0; j < n; j++) {
            if (a[j] == b[j]) {
                bik++;
            }
            for (int s = 0; s < n; s++) {
                if (a[j] == b[s]) {
                    korov++;
                }
            }
        }
        korov = korov - bik;

        if (bik == n) {
            printf("You guessed the number!\n");
            break;
        }

        printf("%i korov and %i bikov\n", korov, bik);
    }

    delete[] a;
    delete[] b;
    return 0;
}
