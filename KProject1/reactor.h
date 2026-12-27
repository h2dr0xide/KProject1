#ifndef REACTOR_H
#define REACTOR_H

#ifdef _MSC_VER
#define _CRT_SECURE_NO_WARNINGS
#endif

#include <stdio.h>

#define DEFAULT_Q0 220.0
#define DEFAULT_S_MAX 500.0
#define FIFO_SIZE 3
#define MIN_VALID_X (-100.0)
#define MAX_VALID_X 1500.0

typedef enum {
    STATE_NORMAL = 0,
    STATE_WARNING = 1,
    STATE_ALARM = 2
} ProcessState;

typedef enum {
    ALARM_NONE = 0,
    ALARM_Q = 1,
    ALARM_S = 2,
    ALARM_BOTH = 3
} AlarmReason;

typedef enum {
    READ_OK,
    READ_BAD,
    READ_EOF
} ReadStatus;

typedef enum {
    INPUT_VALID = 0,
    INPUT_NOT_NUMBER = 1,
    INPUT_NON_FINITE = 2,
    INPUT_OUT_OF_RANGE = 3
} InputValidationStatus;

/* Объявления функций */
void print_menu(const char* filename, double q0, double s_max, int show_fifo);
void clear_input_buffer(void);
ReadStatus read_next_x(FILE* file, double* x);
double compute_q(double x);
int validate_single_x(double x, InputValidationStatus* status);
ProcessState evaluate_single_state(double q, double q0, AlarmReason* reason);
void print_single_diagnostics(double x, double q, ProcessState state, AlarmReason reason, double q0);
void run_single_measurement_mode(double q0);
ProcessState update_state_type_c(double q, double* accum_s, double q0, double s_max, AlarmReason* reason);
const char* state_to_string(ProcessState state);
void print_state_reason(ProcessState state, AlarmReason reason);
void push_fifo(double fifo[], int* count, int* pos, double value);
void print_fifo_window(const double fifo[], int count);
void update_statistics(double q, int* valid_count, double* sum_q,
    double* sum_q2, double* min_q, double* max_q);
void print_total_statistics(int count, double sum_q, double sum_q2,
    double min_q, double max_q);
void process_record(int record_num, double x, double* accum_s,
    double q0, double s_max, int show_fifo,
    double fifo[], int* fifo_count, int* fifo_pos,
    int* valid_count, double* sum_q, double* sum_q2, double* min_q, double* max_q);
int process_file(FILE* file, double q0, double s_max, int show_fifo);

#endif