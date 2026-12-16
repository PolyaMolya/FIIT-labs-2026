#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

int main() {
    int n;

    srand(time(NULL));

    printf("Vvedite dlinu chisla (ot 2 do 5): ");
    scanf("%d", &n);

    if (n < 2 || n > 5) {
        printf("Nedopustimaya dlina\n");
        return 1;
    }

    /* Kompyuter zagadyvaet chislo bez povtornykh cifr */
    int zagadannoe[5];
    for (int i = 0; i < n; i++) {
        int cifra, povtor;
        do {
            cifra = rand() % 10;
            povtor = 0;
            for (int j = 0; j < i; j++) {
                if (zagadannoe[j] == cifra) {
                    povtor = 1;
                }
            }
        } while (povtor);
        zagadannoe[i] = cifra;
    }

    char vvod[10];
    int igrok[5];
    int popytki = 0;

    printf("Kompyuter zagadal chislo. Ugadayte!\n");

    while (1) {
        int verno = 1;

        printf("Vash variant: ");
        scanf("%s", vvod);

        /* proverka dliny */
        if (strlen(vvod) != n) {
            printf("Nuzhno vvesti chislo iz %d cifr\n", n);
            continue;
        }

        /* proverka: vse simvoly - cifry */
        for (int i = 0; i < n; i++) {
            if (vvod[i] < '0' || vvod[i] > '9') {
                verno = 0;
            }
        }
        if (!verno) {
            printf("Vvod soderzhit ne cifry\n");
            continue;
        }

        /* razbiraem vvod na cifry */
        for (int i = 0; i < n; i++) {
            igrok[i] = vvod[i] - '0';
        }

        /* proverka: cifry ne povtoryayutsya */
        for (int i = 0; i < n; i++) {
            for (int j = i + 1; j < n; j++) {
                if (igrok[i] == igrok[j]) {
                    verno = 0;
                }
            }
        }
        if (!verno) {
            printf("Cifry ne dolzhny povtoryatsya\n");
            continue;
        }

        /* schitaem byki: sovpala cifra I pozitsiya */
        int byki = 0, korovy = 0;
        for (int i = 0; i < n; i++) {
            if (igrok[i] == zagadannoe[i]) {
                byki++;
            }
        }

        /* schitaem korovy: cifra est', no pozitsiya drugaya */
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                if (igrok[i] == zagadannoe[j] && i != j) {
                    korovy++;
                    break;
                }
            }
        }

        popytki++;

        if (byki == n) {
            printf("Ugadali! Chislo popytok: %d\n", popytki);
            break;
        }
        else {
            printf("Byki: %d, Korovy: %d\n", byki, korovy);
        }
    }

    return 0;
}
