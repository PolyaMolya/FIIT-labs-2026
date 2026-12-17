#include <stdio.h>
#include <string.h>
#include <locale.h>

const int N = 10;
double calc_total();


char barcodes[N][5] = { "1111", "2222", "1234", "5678", "2323",
                        "8977", "6572", "3625", "1477", "1625" };
char names[N][32] = { "Хлеб", "Молоко", "Сыр", "Яблоки", "Шоколад",
                      "Чай", "Кофе", "Колбаса", "Салфетки", "Котлеты" };
double prices[N] = { 49, 99, 349, 135, 95, 190, 299, 449, 200, 269 };
double discounts[N] = { 0.40, 0.10, 0.30, 0.10, 0.13, 0.50, 0.40, 0.20, 0.15, 0.10 };
int count[N] = { 0 };

int main() {
    setlocale(LC_ALL, "Russian");

    char barcode[32];
    int choice;


    while (1) {
        printf("Введите штрих-код, введите 's' для показа суммы к оплате или введите 'q' для показа чека:\n");
        scanf_s("%31s", barcode, (unsigned)sizeof(barcode));

        if (strcmp(barcode, "q") == 0) {
            break;
        }

        if (strcmp(barcode, "s") == 0) {
            printf("Итого к оплате: %.2f руб\n", calc_total());
            continue;
        }

        int found = -1;
        for (int i = 0; i < N; i++) {
            if (strcmp(barcode, barcodes[i]) == 0) {
                found = i;
            }
        }

        if (found == -1) {
            printf("Такого товара нет\n");
            continue;
        }

        choice = 0;
        while (choice != 2 && choice != 3) {
            printf("1 - описание, 2 - в чек, 3 - ничего: ");
            if (scanf_s("%d", &choice) != 1) {
                choice = 0;                            
            }
            while (getchar() != '\n');

            switch (choice) {
            case 1:
                printf("%s, цена %.2f руб, скидка %.0f%%, цена со скидкой %.2f руб\n",
                    names[found],
                    prices[found],
                    discounts[found] * 100,
                    prices[found] * (1 - discounts[found]));
                break;
            case 2:
                count[found] = count[found] + 1;
                printf("Добавлено в чек\n");
                break;
            case 3:
                printf("Товар пропущен\n");
                break;
            default:
                printf("Неверный выбор\n");
                break;
            }
        }
    }


    double fulldiscount = 0.0;
    double total_cost = 0.0;
    double fullprice = 0.0;
    int flag = 0;
    for (int i = 0;i < N;i++) {
        flag += count[i];
    }
    if (flag != 0) {
        printf("\n\nЧЕК:\n\n");
        printf("%-12s %10s %6s %8s %12s\n", "Товар", "Цена", "Кол.", "Скидка", "Сумма");
        for (int i = 0; i < N; i++) {
            if (count[i] != 0) {

                total_cost += prices[i] * count[i];
                double price_of_one_item = (prices[i] - (prices[i] * discounts[i])) * count[i];
                printf("%-12s %10.2f %6d %7.0f %%  %12.2f\n", names[i], prices[i], count[i], discounts[i] * 100, price_of_one_item);
                fullprice += price_of_one_item;
                fulldiscount += prices[i] * discounts[i] * count[i];
            }
        }
        printf("\n\nОбщая стоимость без скидки:%.2f руб\n", total_cost);
        printf("\nОбщая скидка:%.2f руб\n", fulldiscount);
        printf("К оплате:%.2f руб\n\n\n", fullprice);
    }
    else {
        printf("В ЧЕКЕ НЕТ ТОВАРОВ\n\n\n");
    }

    return 0;
}

double calc_total() {
    double total = 0.0;
    for (int i = 0; i < N; i++) {
        total += prices[i] * (1 - discounts[i]) * count[i];
    }
    return total;
}