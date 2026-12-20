#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>

void swap(double* x, double* y) {
	double tmp = *x;
	*x = *y;
	*y = tmp;
}

void zapolnit_massiv(double* massiv, int* massiv_cel, int razmer) {
	for (int i = 0; i < razmer; i++) {
		int chislo = rand() % 1000;
		massiv[i] = chislo;
		massiv_cel[i] = chislo;
	}
}

void gnom_sort(double* massiv, int razmer) {
	int i = 1;
	while (i < razmer) {
		if (i == 0 || massiv[i] >= massiv[i - 1]) {
			i++;
		}
		else {
			swap(&massiv[i], &massiv[i - 1]);
			i--;
		}
	}
}

void qSort(double* massiv, int lev, int prav) {
	if (lev >= prav) return;
	double opora = massiv[(lev + prav) / 2];
	int i = lev;
	int j = prav;
	while (i <= j) {
		while (massiv[i] < opora)
			i++;
		while (massiv[j] > opora)
			j--;
		if (i <= j) {
			swap(&massiv[i], &massiv[j]);
			i++;
			j--;
		}
	}
	qSort(massiv, lev, j);
	qSort(massiv, i, prav);
}

void podschet_sort(int* massiv, int razmer) {
	int max = massiv[0];
	for (int i = 1; i < razmer; i++)
		if (massiv[i] > max)
			max = massiv[i];
	int* schet = (int*)calloc(max + 1, sizeof(int));
	int* rezult = (int*)malloc(razmer * sizeof(int));
	for (int i = 0; i < razmer; i++)
		schet[massiv[i]]++;
	for (int i = 1; i <= max; i++)
		schet[i] += schet[i - 1];
	for (int i = razmer - 1; i >= 0; i--) {
		rezult[schet[massiv[i]] - 1] = massiv[i];
		schet[massiv[i]]--;
	}
	for (int i = 0; i < razmer; i++)
		massiv[i] = rezult[i];
	free(schet);
	free(rezult);
}

int proverka_sortirovki(double* massiv, int razmer) {
	for (int i = 0; i < razmer - 1; i++)
		if (massiv[i] > massiv[i + 1])
			return 0;
	return 1;
}

int proverka_sortirovki_int(int* massiv, int razmer) {
	for (int i = 0; i < razmer - 1; i++)
		if (massiv[i] > massiv[i + 1])
			return 0;
	return 1;
}

int main() {
	SetConsoleCP(65001);
	SetConsoleOutputCP(65001);
	srand(time(NULL));

	int razmer;
	do {
		printf("Введите размер массива: ");
		scanf_s("%d", &razmer);
		while (getchar() != '\n');
		if (razmer <= 0)
			printf("Размер должен быть больше 0!\n");
	} while (razmer <= 0);

	double* massiv = (double*)malloc(razmer * sizeof(double));
	double* original = (double*)malloc(razmer * sizeof(double));
	int* massiv_cel = (int*)malloc(razmer * sizeof(int));
	int* original_cel = (int*)malloc(razmer * sizeof(int));

	zapolnit_massiv(massiv, massiv_cel, razmer);
	memcpy(original, massiv, razmer * sizeof(double));
	memcpy(original_cel, massiv_cel, razmer * sizeof(int));

	int vibor = -1;
	while (vibor != 0) {
		printf("\nВыберите действие:\n");
		printf("1 - сортировка подсчётом\n");
		printf("4 - быстрая сортировка (qSort)\n");
		printf("6 - гномья сортировка\n");
		printf("5 - поменять размер массива\n");
		printf("0 - выход\n");
		vibor = -1;
		scanf_s("%d", &vibor);
		while (getchar() != '\n');

		if (vibor == 1) {
			memcpy(massiv_cel, original_cel, razmer * sizeof(int));
			clock_t nachalo = clock();
			podschet_sort(massiv_cel, razmer);
			clock_t konec = clock();
			double vremya = (double)(konec - nachalo) * 1000 / CLOCKS_PER_SEC;
			printf("Время сортировки: %lf мс (%lf сек), элементов: %d\n", vremya, vremya / 1000, razmer);
			if (proverka_sortirovki_int(massiv_cel, razmer))
				printf("Массив отсортирован правильно\n");
			else
				printf("Ошибка! Массив отсортирован неправильно\n");
		}
		else if (vibor == 4) {
			memcpy(massiv, original, razmer * sizeof(double));
			clock_t nachalo = clock();
			qSort(massiv, 0, razmer - 1);
			clock_t konec = clock();
			double vremya = (double)(konec - nachalo) * 1000 / CLOCKS_PER_SEC;
			printf("Время сортировки: %lf мс (%lf сек), элементов: %d\n", vremya, vremya / 1000, razmer);
			if (proverka_sortirovki(massiv, razmer))
				printf("Массив отсортирован правильно\n");
			else
				printf("Ошибка! Массив отсортирован неправильно\n");
		}
		else if (vibor == 6) {
			memcpy(massiv, original, razmer * sizeof(double));
			clock_t nachalo = clock();
			gnom_sort(massiv, razmer);
			clock_t konec = clock();
			double vremya = (double)(konec - nachalo) * 1000 / CLOCKS_PER_SEC;
			printf("Время сортировки: %lf мс (%lf сек), элементов: %d\n", vremya, vremya / 1000, razmer);
			if (proverka_sortirovki(massiv, razmer))
				printf("Массив отсортирован правильно\n");
			else
				printf("Ошибка! Массив отсортирован неправильно\n");
		}
		else if (vibor == 5) {
			free(massiv);
			free(original);
			free(massiv_cel);
			free(original_cel);
			do {
				printf("Введите новый размер массива: ");
				scanf_s("%d", &razmer);
				while (getchar() != '\n');
				if (razmer <= 0)
					printf("Размер должен быть больше 0!\n");
			} while (razmer <= 0);
			massiv = (double*)malloc(razmer * sizeof(double));
			original = (double*)malloc(razmer * sizeof(double));
			massiv_cel = (int*)malloc(razmer * sizeof(int));
			original_cel = (int*)malloc(razmer * sizeof(int));
			zapolnit_massiv(massiv, massiv_cel, razmer);
			memcpy(original, massiv, razmer * sizeof(double));
			memcpy(original_cel, massiv_cel, razmer * sizeof(int));
			printf("Массив пересоздан, новый размер: %d элементов\n", razmer);
		}
		else if (vibor == 0) {
			printf("Выход из программы\n");
		}
		else {
			printf("Такого пункта нет, попробуйте ещё раз\n");
		}
	}

	free(massiv);
	free(original);
	free(massiv_cel);
	free(original_cel);
	return 0;
}
