#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_RUNS 10   // максимум прогонов


// меняет два числа местами
void swap(int& a, int& b) {
	int tmp = a;
	a = b;
	b = tmp;
}


// пузырёк: идём по массиву и меняем соседей, если они стоят не по порядку.
// если за проход ничего не поменяли, значит массив уже отсортирован и можно выйти
void bubble_sort(int *arr, int n) {
	int flag = 0;
	for (int i = 0; i < n; i++) {
		flag = 0;
		for (int j = 0; j < n - i - 1; j++)
			if (arr[j] < arr[j + 1]) {
				swap(arr[j], arr[j + 1]);
				flag++;
			}
		if (flag == 0)
			break;
	}
}


// быстрая сортировка: берём элемент из середины (pivot),
// маленькие кидаем влево, большие вправо, потом так же сортируем каждую половину
void qSort(int *arr, int left, int right) {
	if (left > right)
		return;
	int pivot = arr[(left + right) / 2];
	int i = left;
	int j = right;
	while (i <= j) {
		while (arr[i] < pivot)
			i++;
		while (arr[j] > pivot)
			j--;
		if (i <= j) {
			swap(arr[i], arr[j]);
			i++;
			j--;
		}
	}
	qSort(arr, left, j);
	qSort(arr, i, right);
}


// склеивает две уже отсортированные половины в одну:
// каждый раз берём меньший элемент из двух половин и кладём во временный массив,
// когда одна половина кончилась, дописываем остаток другой, потом копируем всё обратно
void merge(int* arr, int left, int mid, int right) {
	int size = right - left + 1;
	int* tmp = (int*)malloc(sizeof(int) * size);
	int i = left;
	int j = mid + 1;
	int k = 0;

	while (i <= mid && j <= right) {
		if (arr[i] <= arr[j])
			tmp[k++] = arr[i++];
		else
			tmp[k++] = arr[j++];
	}
	while (i <= mid)
		tmp[k++] = arr[i++];
	while (j <= right)
		tmp[k++] = arr[j++];

	for (k = 0; k < size; k++)
		arr[left + k] = tmp[k];
	free(tmp);
}


// сортировка слиянием: делим массив пополам, пока не останется по одному элементу,
// а потом склеиваем обратно через merge
void mergeSort(int* arr, int left, int right) {
	if (left >= right)
		return;
	int mid = (left + right) / 2;
	mergeSort(arr, left, mid);
	mergeSort(arr, mid + 1, right);
	merge(arr, left, mid, right);
}


// заполняет массив случайными числами от 0 до 999
void fill_array(int* arr, int n) {
	for (int i = 0; i < n; i++)
		arr[i] = rand() % 1000;
}


// сортирует массив нужной сортировкой (1 - пузырёк, 2 - qSort, 3 - mergeSort)
// и возвращает, сколько секунд это заняло.
// clock() засекаем до и после, разницу делим на CLOCKS_PER_SEC чтобы были секунды,
// double нужен чтобы не потерять дробную часть
double sort_time(int type, int* arr, int n) {
	clock_t start = clock();
	if (type == 1)
		bubble_sort(arr, n);
	if (type == 2)
		qSort(arr, 0, n - 1);
	if (type == 3)
		mergeSort(arr, 0, n - 1);
	clock_t end = clock();
	return (double)(end - start) / CLOCKS_PER_SEC;
}


// выводит табличку для одной сортировки: сколько элементов и за сколько секунд
void print_table(int type, int* sizes, double* times, int runs) {
	if (type == 1)
		printf("\nBubble sort\n");
	if (type == 2)
		printf("\nqSort\n");
	if (type == 3)
		printf("\nmergeSort\n");
	printf("-------------------------\n");
	printf("| Elements  | Time (s)  |\n");
	printf("-------------------------\n");
	for (int i = 0; i < runs; i++)
		printf("| %-9i | %-9lf |\n", sizes[i], times[i]);
	printf("-------------------------\n");
}


int main() {
	srand(time(NULL));   // чтобы числа каждый раз были разные

	int sizes[MAX_RUNS];         // сколько элементов в каждом прогоне
	double times[4][MAX_RUNS];   // время: times[сортировка][прогон], нулевая строка не нужна
	int runs = 0;
	int again = 1;

	while (again == 1) {
		// спрашиваем сколько прогонов и сколько элементов в каждом
		printf("How many runs (1-%i): ", MAX_RUNS);
		scanf("%i", &runs);
		if (runs > MAX_RUNS)
			runs = MAX_RUNS;

		for (int i = 0; i < runs; i++) {
			printf("Number of elements for run %i: ", i + 1);
			scanf("%i", &sizes[i]);
		}

		// на каждый прогон делаем случайный массив и сортируем его всеми тремя сортировками.
		// перед каждой сортировкой копируем исходный массив, чтобы у всех были одинаковые данные
		for (int i = 0; i < runs; i++) {
			int n = sizes[i];
			int* original = (int*)malloc(sizeof(int) * n);
			int* arr = (int*)malloc(sizeof(int) * n);
			fill_array(original, n);

			printf("\nRun %i: %i elements\n", i + 1, n);
			for (int type = 1; type <= 3; type++) {
				for (int j = 0; j < n; j++)
					arr[j] = original[j];
				times[type][i] = sort_time(type, arr, n);
			}

			free(original);
			free(arr);
		}

		// выводим по табличке на каждую сортировку
		for (int type = 1; type <= 3; type++)
			print_table(type, sizes, times[type], runs);

		printf("\nContinue? (0 - no, 1 - yes): ");
		scanf("%i", &again);
	}
	return 0;
}
