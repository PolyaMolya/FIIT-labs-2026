#include <stdio.h>
#include <math.h>
#include <stdlib.h>

double my_sin(double x, double eps, int Nmax, int *count){
    double tek_sl = x; double sum = x;
    int numb = 1; int st = 1;
    while (numb < Nmax && (tek_sl >= eps || tek_sl <= -eps)){
        tek_sl *= ((x * -x) / (double)((st+1) * (st+2)));
        sum += tek_sl;
        numb += 1; st += 2;
    }
    *count = numb;
    return sum;
}

double my_cos(double x, double eps, int Nmax, int *count){
    double tek_sl = 1; double sum = 1;
    int numb = 1; int st = 0;
    while (numb < Nmax && (tek_sl >= eps || tek_sl <= -eps)){
        tek_sl *= ((x * -x) / (double)((st+1) * (st+2)));
        sum += tek_sl;
        numb += 1; st += 2;
    }
    *count = numb;
    return sum;
}

double my_exp(double x, double eps, int Nmax, int *count){
    double tek_sl = 1; double sum = 1;
    int numb = 1; int st = 0;
    while (numb < Nmax && (tek_sl >= eps || tek_sl <= -eps)){
        tek_sl *= x / (double)(st + 1);
        sum += tek_sl;
        numb += 1; st += 1;
    }
    *count = numb;
    return sum;
}

double my_arcsinh(double x, double eps, int Nmax, int *count){
    double tek_sl = x; double sum = x;
    int numb = 1; int st = 0;
    while (numb < Nmax && (tek_sl >= eps || tek_sl <= -eps)){
        tek_sl *= (-x * x * (2*st+1) * (2*st+1)) / ((double)(2*st+2) * (2*st+3));
        sum += tek_sl;
        numb += 1; st += 1;
    }
    *count = numb;
    return sum;
}

int main(){
    int rez;
    do {
        printf("Выберите один из указанных режимов:\n");
        printf("1)Однократный расчет функции в заданной точке\n");
        printf("2)Серийный эксперимент\n");
        printf("Выбор: ");
        scanf("%d", &rez);
        if (rez != 1 && rez != 2){printf("Неверный выбор!\n");}
    } while (rez != 1 && rez != 2);

    if (rez == 1) {
        int funct;
        printf("Выберите функцию:\n1) sin(x)\n2) cos(x)\n3) exp(x)\n4) arsinh(x)\n");
        printf("Выбор: ");
        scanf("%d", &funct);

        double (*f)(double, double, int, int *);
        if (funct == 1) {f = my_sin;}
        else if (funct == 2) {f = my_cos;}
        else if (funct == 3) {f = my_exp;}
        else if (funct == 4) {f = my_arcsinh;}

        double eps; double x; int Nmax;
        printf("Введите x, eps, Nmax: ");
        scanf("%lf%lf%d", &x, &eps, &Nmax);
        if (funct == 4) { 
            if (x > 1.0 || x < -1.0) { printf("Ошибка\n"); return 1; } }

        int kol_sl = 0;
        double rezult = f(x, eps, Nmax, &kol_sl);

        double et = 0;
        if (funct == 1) {et = sin(x);}
        else if (funct == 2) {et = cos(x);}
        else if (funct == 3) {et = exp(x);}
        else if (funct == 4) {et = asinh(x);}

        double raz = fabs(rezult - et);

        printf("\nРезультат: %f\n", rezult);
        printf("Эталон: %f\n", et);
        printf("Разница: %f\n", raz);
        printf("Слагаемых посчитано: %d\n", kol_sl);
    }
    if (rez == 2) {
        int funct;
        printf("Выберите функцию:\n1) sin(x)\n2) cos(x)\n3) exp(x)\n4) arsinh(x)\n");
        printf("Выбор: ");
        scanf("%d", &funct);

        double (*f)(double, double, int, int *);
        if (funct == 1) {f = my_sin;}
        else if (funct == 2) {f = my_cos;}
        else if (funct == 3) {f = my_exp;}
        else if (funct == 4) {f = my_arcsinh;}

        double x; int NMax;
        printf("Введите x, Nmax: ");
        scanf("%lf %d", &x, &NMax);
        if (funct == 4) { 
            if (x > 1.0 || x < -1.0) { printf("Ошибка\n"); return 1; } }

        double et = 0;
        if (funct == 1) {et = sin(x);}
        else if (funct == 2) {et = cos(x);}
        else if (funct == 3) {et = exp(x);}
        else if (funct == 4) {et = asinh(x);}

        printf("Эталон: %f\n", et);

        for (int n = 1; n <= NMax; n++) {
        int c = 0;
        double val = f(x, 0.0, n, &c);
        printf("N= %d Результат: %f Разница: %e\n", n, val, fabs(val - et));
        }
    }
    return 0;
}