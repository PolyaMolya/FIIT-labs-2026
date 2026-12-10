#include <stdio.h>
#include <math.h>

int main() {
    double x1, y1, r1;
    double x2, y2, r2;

    // вводим две окружности: центр и радиус
    scanf("%lf %lf %lf", &x1, &y1, &r1);
    scanf("%lf %lf %lf", &x2, &y2, &r2);

    // расстояние между центрами (теорема Пифагора)
    double d = sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));

    // сумма и разность радиусов
    double sum = r1 + r2;
    double diff = r1 - r2;
    if (diff < 0) {
        diff = -diff;
    }

    // маленькая погрешность, чтобы сравнивать вещественные числа
    double eps = 0.000001;

    if (d < eps && diff < eps) {
        printf("Совпадают\n");
    } else if (d > sum + eps) {
        printf("Не пересекаются\n");
    } else if (fabs(d - sum) < eps) {
        printf("Касаются внешне\n");
    } else if (d < diff - eps) {
        printf("Одна внутри другой\n");
    } else if (fabs(d - diff) < eps) {
        printf("Касаются внутренне\n");
    } else {
        printf("Пересекаются\n");
    }

    return 0;
}
