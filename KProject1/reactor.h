
#ifndef REACTOR_H
#define REACTOR_H

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>

#define DEFAULT_Q0 220.0
#define DEFAULT_S_MAX 500.0
#define FIFO_SIZE 3

typedef enum {
    STATE_NORMAL = 0,
    STATE_WARNING = 1,
    STATE_ALARM = 2
} ProcessState;

typedef enum {
    READ_OK,
    READ_BAD,
    READ_EOF
} ReadStatus;

/* Прототипы функций */
void print_settings(const char* filename, double q0, double s_max, int show_fifo);
void print_menu_items(void);
void clear_input_buffer(void);
ReadStatus read_next_x(FILE* file, double* x);
double compute_q(double x);
ProcessState update_state_type_c(double q, double* accum_s, double q0, double s_max);
const char* state_to_string(ProcessState state);
void print_state_reason(ProcessState state, double q, double accum_s, double q0, double s_max);
void push_fifo(double fifo[], int* count, int* pos, double value);
void print_fifo_window(const double fifo[], int count);
void update_statistics(double q, int* valid_count, double* sum_q,
    double* sum_q2, double* min_q, double* max_q);
void print_total_statistics(int count, double sum_q, double sum_q2,
    double min_q, double max_q);
int process_file(FILE* file, double q0, double s_max, int show_fifo);

#endif
