
#ifndef REACTOR_H
#define REACTOR_H

#include <stdio.h>

#define DEFAULT_Q0 220.0
#define DEFAULT_S_MAX 500.0
#define FIFO_SIZE 3

/* Прототипы функций */

void print_menu(const char* filename, double q0, double s_max, int show_fifo);

int read_next_x(FILE* file, double* x, int* bad_record);

double compute_q(double x);

int update_state_type_c(double q, double* accum_s, double q0, double s_max);

void print_state_name(int state);

void push_fifo(double fifo[], int* count, int* pos, double value);

void print_fifo_window(const double fifo[], int count);

void print_total_statistics(int count, double sum_q, double sum_q2,
    double min_q, double max_q);

void clear_input_buffer(void);

void update_statistics(double q, int* valid_count,
    double* sum_q, double* sum_q2, double* min_q, double* max_q);

int process_file(const char* filename, double q0, double s_max, int show_fifo);

#endif
