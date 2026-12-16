// home5otladka.cpp : Этот файл содержит функцию "main". Здесь начинается и заканчивается выполнение программы.
//

#include <iostream>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void merge(double* a, double* b, int n, int m, double* c) {
    int j = 0, k = 0;
    for (int i = 0;i < n + m;i++) {
        if (j == n) {
            c[i] = b[k++];
        }
        else {
            if (k == m) {
                c[i] = a[j++];
            }
            else {
                if (a[j] < b[k]) {
                    c[i] = a[j++];
                }
                else {
                    c[i] = b[k++];
                }
            }
        }
    }
}

void mergeSort(double* a, int n, double* b) {
    if (n == 1) {
        return;
    }
    mergeSort(&a[0], n / 2, &b[0]);
    mergeSort(&a[n / 2], n - n / 2, &b[n / 2]);
    merge(&a[0], &a[n / 2], n / 2, n - n / 2, &b[0]);
    for (int i = 0;i < n;i++) {
        a[i] = b[i];
    }
}

void swap(double& a, double& b) {
    int c = a;
    a = b;
    b = c;
}
void vstavka(double* a, int N) {
    for (int i = 1;i < N;i++) {
        int k = i;
        for (int j = i - 1;j >= 0;j--) {
            if (a[k] > a[j]) {
                swap(a[k], a[j]);
                k--;
            }
            else {
                break;
            }
        }
    }
}

unsigned int get_max(int* mas, int n) {
    int max = mas[0];
    for (int i = 0;i < n;i++) {
        if (mas[i] > max) {
            max = mas[i];
        }
    }
    return max;
}

void countingSort(int* arr, int n, int div) {
    int* output = (int*)malloc(n * sizeof(int));

    int count[10] = { 0 };

    for (int i = 0; i < n; i++) {
        count[(arr[i] / div) % 10]++;
    }

    for (int i = 1; i < 10; i++) {
        count[i] += count[i - 1];
    }

    for (int i = n - 1; i >= 0; i--) {
        output[count[(arr[i] / div) % 10] - 1] = arr[i];
        count[(arr[i] / div) % 10]--;
    }

    for (int i = 0; i < n; i++) {
        arr[i] = output[i];
    }
    free(output);
}



void RadixSort(int* mas, int n) {
    int max = get_max(mas, n);
    for (int div = 1;max / div > 0;div *= 10) {
        countingSort(mas, n, div);
    }
}

int main()
{
    printf("Enter the number of elements to be sorted\n");
    int n = 0;
    scanf_s("%i", &n);
    int* a = (int*)malloc(n * sizeof(int));
    for (int i = 0;i < n;i++) {
        a[i] = rand() % 20;
    }
    double* d = (double*)malloc(n * sizeof(double));
    for (int i = 0;i < n;i++) {
        d[i] = (double)(rand() % 20000)/100.0;
    }
    printf("Which method would you like to test for speed?\n0.with inserts\n1.mergeSort\n2.RadixSort\n");
    int b = 0;
    scanf_s("%i", &b);
    if (b == 0) {
        for (int i = 1;i < 4;i++) {
            n = n * i;
            double* d = (double*)malloc(n * sizeof(double));
            for (int i = 0;i < n;i++) {
                d[i] = (double)(rand() % 20000) / 100.0;
            }
            clock_t start = clock();
            vstavka(d, n);
            clock_t end = clock();
            double resTime = (double)(end - start) / CLOCKS_PER_SEC;
            printf("%i    %lf\n", n, resTime);
            free(d);
        }
    }
    else if (b == 1) {
        for (int i = 1;i < 4;i++) {
            n = n * i;
            double* d = (double*)malloc(n * sizeof(double));
            for (int i = 0;i < n;i++) {
                d[i] = (double)(rand() % 20000) / 100.0;
            }
            double* b = (double*)malloc(n * sizeof(double));
            clock_t start = clock();
            mergeSort(d, n, b);
            clock_t end = clock();
            double resTime = (double)(end - start) / CLOCKS_PER_SEC;
            printf("%i    %lf\n", n, resTime);

            free(d);
            free(b);

        }
    }
    else if (b == 2) {
        for (int i = 1;i < 4;i++) {
            n = n * i;
            int* a = (int*)malloc(n * sizeof(int));
            for (int i = 0;i < n;i++) {
                a[i] = rand();
            }
            clock_t start = clock();
            RadixSort(a, n);
            clock_t end = clock();
            double resTime = (double)(end - start) / CLOCKS_PER_SEC;
            printf("%i    %lf\n", n, resTime);
            free(a);
        }
    }







}