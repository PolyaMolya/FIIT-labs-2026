#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int main() {
    int rejim;

    printf("Vyberite rejim:\n");
    printf("1 - ugadyvaet chelovek\n");
    printf("2 - ugadyvaet programma\n");
    printf("Vash vybor: ");
    scanf("%d", &rejim);

    if (rejim == 1) {
      
        int zagadannoe, variant, popytki = 0;

        srand(time(NULL));
        zagadannoe = rand() % 1000 + 1;

        printf("Ugadayte chislo ot 1 do 1000\n");

        while (variant != zagadannoe) {
            printf("Vash variant: ");
            scanf("%d", &variant);
            popytki++;

            if (variant < zagadannoe) {
                printf("Zagadannoe chislo BOLSHE\n");
            }
            if (variant > zagadannoe) {
                printf("Zagadannoe chislo MENSHE\n");
            }
        }

        printf("Ugadali! Chislo popytok: %d\n", popytki);
    }
    else if (rejim == 2) {
        /* REZHIM 2: chelovek zagadyvaet, programma ugadyvaet */
        int niz = 1, verh = 1000;
        int variant, popytki = 0;
        char otvet;

        printf("Zagadayte chislo ot 1 do 1000.\n");

        while (otvet != '=') {
            variant = (niz + verh) / 2;
            popytki++;

            printf("Popytka %d: eto chislo %d? (> < =): ", popytki, variant);
            scanf(" %c", &otvet);

            if (otvet == '<') {
                verh = variant - 1;  /* zagadannoe chislo menshe — suzhaem sverhu */
            }
            if (otvet == '>') {
                niz = variant + 1;   /* zagadannoe chislo bolshe — suzhaem snizu */
            }
        }

        printf("Ugadala! Chislo = %d\n", variant);
        printf("Chislo popytok: %d\n", popytki);
    }
    else {
        printf("Nevernyy rejim\n");
    }

    return 0;
}
