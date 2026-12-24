#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "arrays.h"

/* Вычисляет значение функции по x. */
double func(double x) {
    return pow(x, 3) + 3 * pow(x, 2) - 3 * sin(x);
}

/* Заполняет массив значениями func(x) на отрезке [0; 2]. */
double* full_elements(double* ptr_array, int n) {
    double a = 0.0;
    double b = 2.0;
    double step;
    int i;

    if (ptr_array == NULL || n <= 0) {
        return ptr_array;
    }

    step = (n > 1) ? (b - a) / (n - 1) : 0.0;
    for (i = 0; i < n; i++) {
        double x = a + i * step;
        ptr_array[i] = func(x);
    }

    return ptr_array;
}

/* Создаёт новый динамический массив с отброшенной дробной частью. */
double* calc_elements(double* ptr_array, int n) {
    double* result;
    int i;

    if (ptr_array == NULL || n <= 0) {
        return NULL;
    }

    result = (double*)malloc((size_t)n * sizeof(double));
    if (result == NULL) {
        puts("error");
        return NULL;
    }

    for (i = 0; i < n; i++) {
        result[i] = (double)(long long)ptr_array[i];
    }

    return result;
}

/* Выводит элементы массива по 5 в строке. */
int put_elements(double* ptr_array, int n) {
    int i;

    if (ptr_array == NULL || n <= 0) {
        return -1;
    }

    for (i = 0; i < n; i++) {
        printf("%10.4f", ptr_array[i]);
        if ((i + 1) % 5 == 0) {
            printf("\n");
        }
    }
    if (n % 5 != 0) {
        printf("\n");
    }
    return 0;
}

/* Суммирует элементы от begin до end включительно. */
double sum_elements(double* begin, double* end) {
    double sum = 0.0;
    double* p;

    if (begin == NULL || end == NULL || begin > end) {
        return 0.0;
    }

    for (p = begin; p <= end; p++) {
        sum += *p;
    }

    return sum;
}

/* Ищет элемент с точностью 1e-9, возвращает индекс или -1. */
int find_element(double* ptr_array, int n, double element) {
    int i;

    if (ptr_array == NULL || n <= 0) {
        return -1;
    }

    for (i = 0; i < n; i++) {
        if (fabs(ptr_array[i] - element) < 1e-9) {
            return i;
        }
    }

    return -1;
}

/* Возвращает индекс минимального элемента или -1. */
int index_min_element(double* ptr_array, int n) {
    int imin = 0;
    int i;

    if (ptr_array == NULL || n <= 0) {
        return -1;
    }

    for (i = 1; i < n; i++) {
        if (ptr_array[i] < ptr_array[imin]) {
            imin = i;
        }
    }

    return imin;
}

/* Удаляет элемент с индексом k со сдвигом влево. */
int delete_k(double* ptr_arr, int size, int k) {
    int i;

    if (ptr_arr == NULL || size <= 0 || k < 0 || k >= size) {
        return size;
    }

    for (i = k; i < size - 1; i++) {
        ptr_arr[i] = ptr_arr[i + 1];
    }

    return size - 1;
}

/* Вставляет -999 в случайную позицию (в буфере должен быть запас под size + 1). */
int insert_random(double* ptr_arr, int size) {
    int pos;
    int i;

    if (ptr_arr == NULL || size < 0) {
        return size;
    }

    pos = rand() % (size + 1);
    for (i = size; i > pos; i--) {
        ptr_arr[i] = ptr_arr[i - 1];
    }
    ptr_arr[pos] = -999.0;

    printf("Вставка -999 в позицию %d\n", pos);
    return size + 1;
}

/* Сжимает массив целых чисел, убирая отрицательные элементы. */
int removeNegative(int* a, int n) {
    int k = 0;
    int i;

    if (a == NULL || n <= 0) {
        return 0;
    }

    for (i = 0; i < n; i++) {
        if (a[i] >= 0) {
            a[k] = a[i];
            k++;
        }
    }

    return k;
}