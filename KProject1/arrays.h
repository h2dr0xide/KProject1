#ifndef ARRAYS_H
#define ARRAYS_H

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

double func(double x);
double* full_elements(double* ptr_array, int n);
double* calc_elements(double* ptr_array, int n);
int put_elements(double* ptr_array, int n);
double sum_elements(double* begin, double* end);
int find_element(double* ptr_array, int n, double element);
int index_min_element(double* ptr_array, int n);
int delete_k(double* ptr_arr, int size, int k);
int insert_random(double* ptr_arr, int size);
int removeNegative(int* a, int n);

#endif