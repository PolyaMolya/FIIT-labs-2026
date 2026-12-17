
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <locale.h>

void swap(double& x, double& y);
void viborka(double a[], int N);
void merge(double* a, double* b, int n, int m, double* c);
void merge_sort(double* a, int n, double* b);
void bubble_sort(double* a, int N);
void radix_sort(int* a, int n);
void radix_sort_negative(int* a, int n);
void fill_array(double* a, int N);
void fill_int_array(int* a, int N);

int main() {
    setlocale(LC_ALL, "Russian");
    setlocale(LC_NUMERIC, "C");
    srand(time(NULL));
    int N;
    int x = 100;
    clock_t start, end;
    double res_time;

    printf("Введите размер массива: ");
    scanf_s("%d", &N);

    if (N <= 0) {
        printf("Некорректный размер массива!\n");
        return 1;
    }

    double* a = (double*)malloc(N * sizeof(double));
    double* original = (double*)malloc(N * sizeof(double));

    fill_array(a, N);
    memcpy(original, a, N * sizeof(double));

    int M = N;
    int* ia = (int*)malloc(M * sizeof(int));
    int* ioriginal = (int*)malloc(M * sizeof(int));

    fill_int_array(ia, M);
    memcpy(ioriginal, ia, M * sizeof(int));

    while (x != 0) {
        printf("Выберите сортировку:\n 1-выбором\n 2-merge_sort\n 3-radix_sort\n 4-просмотр массива\n 5-поменять размер массива\n 6-сортировка пузырьком\n 7-новый массив интов\n 8-просмотр массива интов\n 0-завершить программу\n");

        scanf_s("%d", &x);

        switch (x) {

        case 1:
            memcpy(a, original, N * sizeof(double));
            start = clock();

            viborka(a, N);

            end = clock();
            res_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("сортировка выполнена за %lf мс / %lf сек\nмассив из %d элементов\n", res_time, res_time / 1000, N);
            break;

        case 2: {
            memcpy(a, original, N * sizeof(double));
            double* b = (double*)malloc(N * sizeof(double));
            start = clock();

            merge_sort(a, N, b);

            end = clock();
            res_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("сортировка выполнена за %lf мс\nмассив из %d элементов\n", res_time, N);
            free(b);
            break;
        }
        case 3:
            memcpy(ia, ioriginal, M * sizeof(int));
            start = clock();
            radix_sort_negative(ia, M);

            end = clock();
            res_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("сортировка выполнена за %lf мс\nмассив из %d элементов\n", res_time, M);
            break;

        case 4:
            printf("Массив:\n");

            for (int i = 0; i < N; i++) {
                printf("%.4f ", a[i]);
            }

            printf("\n");
            break;

        case 5: {
            int newN;
            printf("Введите новый размер массива: ");
            scanf_s("%d", &newN);

            if (newN <= 0) {
                printf("Некорректный размер массива!\n");
                break;
            }

            free(a);
            free(original);
            N = newN;
            a = (double*)malloc(N * sizeof(double));
            original = (double*)malloc(N * sizeof(double));

            fill_array(a, N);
            memcpy(original, a, N * sizeof(double));

            printf("Массив пересоздан. Новый размер: %d элементов\n", N);
            break;
        }
        case 6:
            memcpy(a, original, N * sizeof(double));
            start = clock();

            bubble_sort(a, N);

            end = clock();
            res_time = (double)(end - start) * 1000 / CLOCKS_PER_SEC;
            printf("сортировка выполнена за %lf мс / %lf сек\nмассив из %d элементов\n", res_time, res_time / 1000, N);
            break;

        case 7: {
            int newM;
            printf("Введите размер массива интов: ");
            scanf_s("%d", &newM);

            if (newM <= 0) {
                printf("Некорректный размер массива!\n");
                break;
            }

            free(ia);
            free(ioriginal);
            M = newM;
            ia = (int*)malloc(M * sizeof(int));
            ioriginal = (int*)malloc(M * sizeof(int));

            fill_int_array(ia, M);
            memcpy(ioriginal, ia, M * sizeof(int));

            printf("Массив интов создан. Размер: %d элементов\n", M);
            break;
        }

        case 8: {
            printf("Массив интов:\n");

            for (int i = 0; i < M; i++) {
                printf("%d ", ia[i]);
            }

            printf("\n");
            break;
        }
        }
    }
        free(a);
        free(original);
        free(ia);
        free(ioriginal);
        return 0;
}

double random_double() {
    double base = (double)RAND_MAX + 1.0;
    double r1 = rand();
    double r2 = rand();
    double unit = (r1 * base + r2) / (base * base);  
    return unit * 20000.0 - 10000.0;
}

void fill_array(double* a, int N) {
    for (int i = 0; i < N; i++)
        a[i] = random_double();
}

void fill_int_array(int* a, int N) {
    for (int i = 0; i < N; i++)
        a[i] = rand() % 20001 - 10000;
}

void swap(double& x, double& y) {
    double tmp = x;
    x = y;
    y = tmp;
}

void viborka(double a[], int N) {
    for (int i = 0; i < N; i++) {
        int k = i;
        for (int j = i + 1; j < N; j++) {
            if (a[k] > a[j])
                k = j;
        }
        swap(a[k], a[i]);
    }
}

void merge(double* a, double* b, int n, int m, double* c) {
    int j = 0, k = 0;
    for (int i = 0; i < n + m; i++) {
        if (j == n) {
            c[i] = b[k++];
        }
        else if (k == m) {
            c[i] = a[j++];
        }
        else if (a[j] < b[k]) {
            c[i] = a[j++];
        }
        else {
            c[i] = b[k++];
        }
    }
}

void merge_sort(double* a, int n, double* b) {
    if (n <= 1) return;
    merge_sort(&a[0], n / 2, &b[0]);
    merge_sort(&a[n / 2], n - n / 2, &b[n / 2]);
    merge(&a[0], &a[n / 2], n / 2, n - n / 2, &b[0]);
    for (int i = 0; i < n; i++) {
        a[i] = b[i];
    }
}

void radix_sort(int* a, int n) {
    if (n <= 1) return;
    int max = a[0];
    for (int i = 1; i < n; i++) if (a[i] > max) max = a[i];

    int* out = (int*)malloc(n * sizeof(int));
    for (long exp = 1; max / exp > 0; exp *= 10) {
        int count[10] = { 0 };
        for (int i = 0; i < n; i++) count[(a[i] / exp) % 10]++;
        for (int d = 1; d < 10; d++) count[d] += count[d - 1];
        for (int i = n - 1; i >= 0; i--) {
            int d = (a[i] / exp) % 10;
            out[--count[d]] = a[i];
        }
        memcpy(a, out, n * sizeof(int));
    }
    free(out);
}


void radix_sort_negative(int* a, int n) {
    int* neg = (int*)malloc(n * sizeof(int));
    int* pos = (int*)malloc(n * sizeof(int));
    int nn = 0, np = 0;

    for (int i = 0; i < n; i++) {
        if (a[i] < 0) neg[nn++] = -a[i];
        else          pos[np++] = a[i];
    }
    radix_sort(neg, nn);
    radix_sort(pos, np);

    int k = 0;
    for (int i = nn - 1; i >= 0; i--) a[k++] = -neg[i];
    for (int i = 0; i < np; i++)      a[k++] = pos[i];

    free(neg);
    free(pos);
}

void bubble_sort(double* a, int N) {
    for (int i = 0; i < N - 1; i++) {
        for (int j = 0; j < N - 1 - i; j++) {
            if (a[j] > a[j + 1]) {
                swap(a[j], a[j + 1]);
            }
        }
    }
}