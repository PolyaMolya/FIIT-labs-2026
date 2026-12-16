#include <stdio.h>
#include <string.h>

int main() {
    int vybor;
    char shtrih[5];
    int itog = 0;

    char kod[6][5] = {"1001", "1002", "1003", "1004", "1005", "1006"};
    char name[6][100] = {"Bread", "Meat", "Milk", "Butter", "Chocolate", "Cookies"};
    int price[6] = {40, 500, 70, 100, 80, 150};
    int skidka[6] = {0};
    int kolvo[6] = {0};
    int last = -1;

    printf("ELEKTRONNAYA KASSA\n");

    do {
        printf("\n1. Skanirovat tovar\n");
        printf("2. Vyvesti opisanie otaskanirovannogo tovara\n");
        printf("3. Dobavit tovar v chek\n");
        printf("4. Sformirovat chek\n");
        printf("5. Summa k oplate\n");
        printf("6. Zavershit rabotu\n");
        printf("Vybor: ");
        scanf("%d", &vybor);

        if (vybor == 1) {
            printf("Vvedite shtrih: ");
            scanf("%4s", shtrih);

            int flag = -1;
            for (int i = 0; i < 6; i++) {
                if (strcmp(kod[i], shtrih) == 0) {
                    flag = i;
                    break;
                }
            }

            if (flag != -1) {
                last = flag;
                printf("Tovar nayden: %s\n", name[flag]);
            } else {
                printf("Oshibka! Tovar so shtrihkodom %s ne nayden\n", shtrih);
            }

        } else if (vybor == 2) {
            if (last == -1) {
                printf("Oshibka! Otaskaniruyte tovar\n");
            } else {
                printf("\nOpisanie tovara\n");
                printf("Shtrihkod: %s\n", kod[last]);
                printf("Name: %s\n", name[last]);
                printf("Price: %d rub\n", price[last]);
            }

        } else if (vybor == 3) {
            if (last == -1) {
                printf("Oshibka! Otaskaniruyte tovar\n");
                continue;
            }
            int i = last;

            if (kolvo[i] == 0) {
                int discount;
                do {
                    printf("Vvedite skidku %s (1-50): ", name[i]);
                    scanf("%d", &discount);
                    if (discount < 1 || discount > 50) {
                        printf("Oshibka!\n");
                    }
                } while (discount < 1 || discount > 50);
                skidka[i] = discount;
            } else {
                printf("Tovar v cheke. Skidka: %d%%\n", skidka[i]);
            }

            kolvo[i]++;
            printf("Tovar dobavlen! Kol-vo v cheke: %d sht.\n", kolvo[i]);

        } else if (vybor == 4) {
            int pust = 1;
            for (int i = 0; i < 6; i++) {
                if (kolvo[i] > 0) { pust = 0; break; }
            }

            if (pust == 1) {
                printf("\n Oshibka! Chek pust. \n");
                continue;
            }

            printf("\n CHEK \n");
            int summa_bez_skidki = 0;
            int summa_skidki = 0;
            itog = 0;

            for (int i = 0; i < 6; i++) {
                if (kolvo[i] > 0) {
                    int stoimost_bez = price[i] * kolvo[i];
                    int summa_tovara = stoimost_bez * (100 - skidka[i]) / 100;

                    printf("%s | Price: %d | Kol-vo: %d | Itog: %d rub\n",
                           name[i], price[i], kolvo[i], summa_tovara);

                    summa_bez_skidki += stoimost_bez;
                    summa_skidki += (stoimost_bez - summa_tovara);
                    itog += summa_tovara;
                }
            }

            printf("Stoimost bez skidki: %d rub.\n", summa_bez_skidki);
            printf("Summarnaya skidka: %d rub.\n", summa_skidki);
            printf("K oplate: %d rub.\n", itog);

        } else if (vybor == 5) {
            itog = 0;
            for (int i = 0; i < 6; i++) {
                if (kolvo[i] > 0) {
                    int stoimost_bez = price[i] * kolvo[i];
                    int summa_tovara = stoimost_bez * (100 - skidka[i]) / 100;
                    itog += summa_tovara;
                }
            }
            printf("Summa k oplate: %d rub.\n", itog);

        } else if (vybor == 6) {
            printf("Spasibo za pokupku!\n");
        }

    } while (vybor != 6);

    return 0;
}
