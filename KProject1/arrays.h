#ifndef ARRAYS_H
#define ARRAYS_H

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#define INTERVAL_START 0.0
#define INTERVAL_END   2.0
#define ITEMS_PER_ROW  5
#define SEARCH_EPS     1e-9
#define INSERT_VALUE   (-999.0)

/*--- вычисление значения функции в точке ---*/
double compute_func(double value_x);

/*--- заполнение динамического массива значениями функции на [0; 2] ---*/
double* full_elements(double* ptr_array, int size);

/*--- создание нового массива с отброшенной дробной частью ---*/
double* calc_elements(const double* ptr_array, int size);

/*--- форматированный вывод элементов массива ---*/
int put_elements(const double* ptr_array, int size);

/*--- суммирование элементов на диапазоне указателей [begin; end] ---*/
double sum_elements(const double* begin, const double* end);

/*--- поиск элемента с заданной точностью ---*/
int find_element(const double* ptr_array, int size, double target);

/*--- поиск индекса минимального элемента ---*/
int index_min_element(const double* ptr_array, int size);

/*--- удаление элемента по индексу со сдвигом влево ---*/
int delete_k(double* ptr_array, int size, int index);

/*--- вставка константы в случайную позицию ---*/
int insert_random(double* ptr_array, int size);

/*--- удаление отрицательных элементов из целочисленного массива ---*/
int remove_negative(int* array, int size);

#endif