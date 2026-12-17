#include <stdio.h>
#include <string.h>
#include <locale.h>

int main() {
    setlocale(LC_ALL, "Russian");

    char kody[5][5] = { "0001", "0002", "0003", "0004", "0005" };
    char imena[5][30] = { "Хлеб", "Молоко", "Яблоки", "Шоколад", "Кофе" };
    int ceny[5] = { 50, 90, 120, 150, 350 };
    int skidki[5] = { 5, 10, 15, 20, 25 };
    int kolvo[5] = { 0, 0, 0, 0, 0 };

    int posledniy = -1;
    int vybor = 0;
    char vvod[10];

    while (1) {
        printf("\n1. Сканировать товар\n");
        printf("2. Описание товара\n");
        printf("3. Добавить в чек\n");
        printf("4. Показать чек\n");
        printf("5. Итоговая сумма и выход\n");
        printf("Выбор: ");
        scanf_s("%d", &vybor);

        if (vybor == 1) {
            printf("Введите штрих-код (0001-0005): ");
            scanf_s("%s", vvod, (unsigned)sizeof(vvod));
            posledniy = -1;
            for (int i = 0; i < 5; i++) {
                if (strcmp(kody[i], vvod) == 0) {
                    posledniy = i;
                    break;
                }
            }
            if (posledniy != -1) printf("Товар найден!\n");
            else printf("Ошибка: товар не найден.\n");
        }
        else if (vybor == 2) {
            if (posledniy == -1) printf("Сначала отсканируйте товар!\n");
            else printf("%s (%s) — %d руб., скидка %d%%\n",
                        imena[posledniy], kody[posledniy], ceny[posledniy], skidki[posledniy]);
        }
        else if (vybor == 3) {
            if (posledniy == -1) printf("Сначала отсканируйте товар!\n");
            else {
                kolvo[posledniy]++;
                printf("Добавлено: %s (в чеке %d шт.)\n", imena[posledniy], kolvo[posledniy]);
            }
        }
        else if (vybor == 4 || vybor == 5) {
            int bez_skidki = 0, vsego_skidka = 0, est_tovar = 0;

            if (vybor == 4) printf("\n--- ЧЕК ---\n");
            for (int i = 0; i < 5; i++) {
                if (kolvo[i] > 0) {
                    est_tovar = 1;
                    int summa = ceny[i] * kolvo[i];
                    int skidka = (summa * skidki[i]) / 100;
                    bez_skidki += summa;
                    vsego_skidka += skidka;

                    if (vybor == 4) {
                        printf("%s - %d руб. - %d шт. - %d руб.\n",
                               imena[i], ceny[i], kolvo[i], summa - skidka);
                    }
                }
            }

            if (est_tovar == 0) {
                printf("Чек пуст! Добавьте хотя бы один товар.\n");
            } else {
                if (vybor == 4) {
                    printf("Без скидки: %d руб.\n", bez_skidki);
                    printf("Скидка: %d руб.\n", vsego_skidka);
                }
                printf("Итого к оплате: %d руб.\n", bez_skidki - vsego_skidka);
                if (vybor == 5) break;
            }
        }
        else {
            printf("Введите число от 1 до 5.\n");
        }
    }

    return 0;
}
