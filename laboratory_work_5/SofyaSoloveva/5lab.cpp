#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void random_filling_double(double* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = (double)(rand() % 10000) + (rand() % 100) / 100.0;
    }
}

void random_filling_int(int* arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 10000;
    }
}

void swap_double(double* a, double* b) {
    double t = *a;
    *a = *b;
    *b = t;
}

// СОРТИРОВКА ВЫБОРОМ (double)
void selection(double* arr, int n) {
    for (int i = 0; i < n - 1; i++) {
        int minindex = i;
        for (int j = i + 1; j < n; j++) {
            if (arr[j] < arr[minindex]) {
                minindex = j;
            }
        }
        if (minindex != i) {
            swap_double(&arr[i], &arr[minindex]);
        }
    }
}

// БЫСТРАЯ СОРТИРОВКА (double)
void qSort(double* arr, int leftind, int rightind) {
    if (leftind >= rightind) {
        return;
    }

    double pivot = arr[(leftind + rightind) / 2];
    int i = leftind, j = rightind;

    while (i <= j) {
        while (arr[i] < pivot) {
            i++;
        }
        while (arr[j] > pivot) {
            j--;
        }
        if (i <= j) {
            swap_double(&arr[i], &arr[j]);
            i++;
            j--;
        }
    }

    qSort(arr, leftind, j);
    qSort(arr, i, rightind);
}

// СОРТИРОВКА ПОДСЧЕТОМ (int)
void counting(int* arr, int n) {
    int max = arr[0];
    for (int i = 1; i < n; i++) {
        if (arr[i] > max) {
            max = arr[i];
        }
    }

    int* count = (int*)malloc(sizeof(int) * (max + 1));
    if (count == NULL) {
        printf("Memory allocation error!\n");
        return;
    }

    for (int i = 0; i <= max; i++) {
        count[i] = 0;
    }
    for (int i = 0; i < n; i++) {
        count[arr[i]]++;
    }

    int id = 0;
    for (int i = 0; i <= max; i++) {
        while (count[i] > 0) {
            arr[id] = i;
            id++;
            count[i]--;
        }
    }

    free(count);
}

int main() {
    srand(time(NULL));

    int n;
    int sort_choice;

    printf("Enter the number of array elements up to 100000:\n");
    scanf_s("%d", &n);
    while (n <= 0 || n > 100000) {
        printf("The number must be a natural number from 1 to 100000:\n");
        scanf_s("%d", &n);
    }

    printf("\nChoose sorting type:\n");
    printf("1 - Selection sort\n");
    printf("2 - QSort\n");
    printf("3 - Counting sort\n");
    printf("Your choice: ");
    scanf_s("%d", &sort_choice);
    while (sort_choice < 1 || sort_choice > 3) {
        printf("Invalid choice! Enter 1, 2, or 3: ");
        scanf_s("%d", &sort_choice);
    }

    int curn = n;
    int steps = 3;

    for (int step = 0; step < steps; step++) {
        clock_t start, end;
        double elapsed_time;
        const char* sort_name = "";

        if (sort_choice == 1 || sort_choice == 2) {
            double* old = (double*)malloc(sizeof(double) * curn);
            double* arr = (double*)malloc(sizeof(double) * curn);

            if (old == NULL || arr == NULL) {
                printf("Memory allocation error!\n");
                free(old);
                free(arr);
                return 1;
            }

            random_filling_double(old, curn);
            for (int i = 0; i < curn; i++) {
                arr[i] = old[i];
            }

            start = clock();
            if (sort_choice == 1) {
                sort_name = "Selection";
                selection(arr, curn);
            }
            else {
                sort_name = "QSort";
                qSort(arr, 0, curn - 1);
            }
            end = clock();

            elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

            printf("\nSize: %d\n", curn);
            printf("| %-20s | %-15s |\n", "Sorting", "Time (sec)");
            printf("| %-20s | %-15.6f |\n", sort_name, elapsed_time);

            free(old);
            free(arr);
        }
        else {
            int* old = (int*)malloc(sizeof(int) * curn);
            int* arr = (int*)malloc(sizeof(int) * curn);

            if (old == NULL || arr == NULL) {
                printf("Memory allocation error!\n");
                free(old);
                free(arr);
                return 1;
            }

            random_filling_int(old, curn);
            for (int i = 0; i < curn; i++) {
                arr[i] = old[i];
            }

            start = clock();
            counting(arr, curn);
            end = clock();

            elapsed_time = (double)(end - start) / CLOCKS_PER_SEC;

            printf("\nSize: %d\n", curn);
            printf("| %-20s | %-15s |\n", "Sorting", "Time (sec)");
            printf("| %-20s | %-15.12f |\n", "Counting", elapsed_time);

            free(old);
            free(arr);
        }

        curn *= 5;
    }

    return 0;
}