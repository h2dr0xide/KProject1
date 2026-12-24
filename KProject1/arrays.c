#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include "arrays.h"

/*---------------------------------------------------------------------------
 * Вычисляет значение функции x^3 + 3*x^2 - 3*sin(x).
 * Аргументы: value_x - аргумент функции.
 * Возвращает: вычисленное вещественное значение.
 *-------------------------------------------------------------------------*/
double compute_func(double value_x)
{
    return pow(value_x, 3) + 3.0 * pow(value_x, 2) - 3.0 * sin(value_x);
}

/*---------------------------------------------------------------------------
 * Заполняет массив значениями compute_func(x) на отрезке [INTERVAL_START; INTERVAL_END].
 * Аргументы: ptr_array - указатель на массив, size - количество элементов.
 * Возвращает: указатель ptr_array.
 *-------------------------------------------------------------------------*/
double* full_elements(double* ptr_array, int size)
{
    double step;
    double value_x;
    int i;

    if (ptr_array == NULL || size <= 0)
    {
        return ptr_array;
    }

    step = (size > 1) ? (INTERVAL_END - INTERVAL_START) / (size - 1) : 0.0;

    for (i = 0; i < size; i++)
    {
        value_x = INTERVAL_START + i * step;
        ptr_array[i] = compute_func(value_x);
    }

    return ptr_array;
}

/*---------------------------------------------------------------------------
 * Создаёт новый динамический массив с отброшенной дробной частью элементов.
 * Аргументы: ptr_array - исходный массив, size - количество элементов.
 * Возвращает: указатель на новый массив или NULL при ошибке.
 *-------------------------------------------------------------------------*/
double* calc_elements(const double* ptr_array, int size)
{
    double* result;
    int i;

    if (ptr_array == NULL || size <= 0)
    {
        return NULL;
    }

    result = (double*)malloc((size_t)size * sizeof(double));
    if (result == NULL)
    {
        puts("error");
        return NULL;
    }

    for (i = 0; i < size; i++)
    {
        result[i] = (double)(long long)ptr_array[i];
    }

    return result;
}

/*---------------------------------------------------------------------------
 * Выводит элементы массива по ITEMS_PER_ROW в одной строке.
 * Аргументы: ptr_array - указатель на массив, size - количество элементов.
 * Возвращает: 0 при успехе, -1 при некорректных аргументах.
 *-------------------------------------------------------------------------*/
int put_elements(const double* ptr_array, int size)
{
    int i;

    if (ptr_array == NULL || size <= 0)
    {
        return -1;
    }

    for (i = 0; i < size; i++)
    {
        printf("%10.4f", ptr_array[i]);
        if ((i + 1) % ITEMS_PER_ROW == 0)
        {
            printf("\n");
        }
    }

    if (size % ITEMS_PER_ROW != 0)
    {
        printf("\n");
    }

    return 0;
}

/*---------------------------------------------------------------------------
 * Суммирует элементы массива от begin до end включительно.
 * Аргументы: begin, end - указатели на начало и конец диапазона.
 * Возвращает: сумму элементов или 0.0 при некорректном диапазоне.
 *-------------------------------------------------------------------------*/
double sum_elements(const double* begin, const double* end)
{
    double sum = 0.0;
    const double* current;

    if (begin == NULL || end == NULL || begin > end)
    {
        return 0.0;
    }

    for (current = begin; current <= end; current++)
    {
        sum += *current;
    }

    return sum;
}

/*---------------------------------------------------------------------------
 * Ищет элемент в массиве с точностью SEARCH_EPS.
 * Аргументы: ptr_array - массив, size - размер, target - искомое значение.
 * Возвращает: индекс найденного элемента или -1, если элемент не найден.
 *-------------------------------------------------------------------------*/
int find_element(const double* ptr_array, int size, double target)
{
    int i;

    if (ptr_array == NULL || size <= 0)
    {
        return -1;
    }

    for (i = 0; i < size; i++)
    {
        if (fabs(ptr_array[i] - target) < SEARCH_EPS)
        {
            return i;
        }
    }

    return -1;
}

/*---------------------------------------------------------------------------
 * Находит индекс минимального элемента массива.
 * Аргументы: ptr_array - массив, size - количество элементов.
 * Возвращает: индекс минимума или -1 при некорректных аргументах.
 *-------------------------------------------------------------------------*/
int index_min_element(const double* ptr_array, int size)
{
    int min_index = 0;
    int i;

    if (ptr_array == NULL || size <= 0)
    {
        return -1;
    }

    for (i = 1; i < size; i++)
    {
        if (ptr_array[i] < ptr_array[min_index])
        {
            min_index = i;
        }
    }

    return min_index;
}

/*---------------------------------------------------------------------------
 * Удаляет элемент с заданным индексом со сдвигом остальных элементов влево.
 * Аргументы: ptr_array - массив, size - текущий размер, index - индекс.
 * Возвращает: новый размер массива.
 *-------------------------------------------------------------------------*/
int delete_k(double* ptr_array, int size, int index)
{
    int i;

    if (ptr_array == NULL || size <= 0 || index < 0 || index >= size)
    {
        return size;
    }

    for (i = index; i < size - 1; i++)
    {
        ptr_array[i] = ptr_array[i + 1];
    }

    return size - 1;
}

/*---------------------------------------------------------------------------
 * Вставляет INSERT_VALUE в случайную позицию (требуется запас памяти под size + 1).
 * Аргументы: ptr_array - массив, size - текущий размер.
 * Возвращает: новый размер массива.
 *-------------------------------------------------------------------------*/
int insert_random(double* ptr_array, int size)
{
    int position;
    int i;

    if (ptr_array == NULL || size < 0)
    {
        return size;
    }

    position = rand() % (size + 1);
    for (i = size; i > position; i--)
    {
        ptr_array[i] = ptr_array[i - 1];
    }

    ptr_array[position] = INSERT_VALUE;
    printf("Вставка %.0f в позицию %d\n", INSERT_VALUE, position);

    return size + 1;
}

/*---------------------------------------------------------------------------
 * Сжимает целочисленный массив, удаляя отрицательные значения.
 * Аргументы: array - массив целых чисел, size - количество элементов.
 * Возвращает: новое количество элементов.
 *-------------------------------------------------------------------------*/
int remove_negative(int* array, int size)
{
    int write_index = 0;
    int i;

    if (array == NULL || size <= 0)
    {
        return 0;
    }

    for (i = 0; i < size; i++)
    {
        if (array[i] >= 0)
        {
            array[write_index] = array[i];
            write_index++;
        }
    }

    return write_index;
}