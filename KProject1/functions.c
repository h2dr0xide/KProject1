#define _CRT_SECURE_NO_WARNINGS
#include "reactor.h"

void print_menu(const char* filename, double q0, double s_max, int show_fifo) {
    printf("Текущие настройки: файл = '%s', Q0 = %.2f, S_max = %.2f, FIFO = %s\n",
        filename, q0, s_max, show_fifo ? "ВКЛ" : "ВЫКЛ");
    printf("1 - Указать имя входного файла\n");
    printf("2 - Изменить пороги Q0 и S_max\n");
    printf("3 - Переключить вывод скользящего окна (FIFO)\n");
    printf("4 - Запустить обработку файла\n");
    printf("5 - Выход\n");
    printf("Ваш выбор: ");
}

void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

int read_next_x(FILE* file, double* x, int* bad_record) {
    int res;
    char trash[128];

    *bad_record = 0;
    res = fscanf(file, "%lf", x);

    if (res == 1) {
        return 1;
    }
    if (res == EOF) {
        return 0;
    }

    if (fscanf(file, "%127s", trash) == 1) {
        *bad_record = 1;
        return 1;
    }

    return 0;
}

double compute_q(double x) {
    if (x < 100.0) {
        return 1.5 * x + 10.0;
    }
    else if (x < 200.0) {
        return 0.8 * x + 80.0;
    }
    else {
        return 0.4 * x + 160.0;
    }
}

int update_state_type_c(double q, double* accum_s, double q0, double s_max) {
    *accum_s += q;

    if (q > q0 || *accum_s > s_max) {
        *accum_s = 0.0;
        return 2;
    }
    if (q > 0.8 * q0 || *accum_s > 0.8 * s_max) {
        return 1;
    }
    return 0;
}

const char* state_to_string(int state) {
    if (state == 2) {
        return "авария";
    }
    if (state == 1) {
        return "предупреждение";
    }
    return "норма";
}

void push_fifo(double fifo[], int* count, int* pos, double value) {
    fifo[*pos] = value;
    *pos = (*pos + 1) % FIFO_SIZE;
    if (*count < FIFO_SIZE) {
        (*count)++;
    }
}

void print_fifo_window(const double fifo[], int count) {
    int i;
    printf("   FIFO (%d/%d): [", count, FIFO_SIZE);
    for (i = 0; i < count; i++) {
        printf("%.2f", fifo[i]);
        if (i < count - 1) {
            printf(", ");
        }
    }
    printf("]\n");
}

void update_statistics(double q, int* count, double* sum_q,
    double* sum_q2, double* min_q, double* max_q) {
    if (*count == 0) {
        *min_q = q;
        *max_q = q;
    }
    else {
        if (q < *min_q) {
            *min_q = q;
        }
        if (q > *max_q) {
            *max_q = q;
        }
    }

    *sum_q += q;
    *sum_q2 += q * q;
    (*count)++;
}

void print_total_statistics(int count, double sum_q, double sum_q2,
    double min_q, double max_q) {
    double mean = sum_q / count;
    double mean_sq = sum_q2 / count;

    printf("Статистика по Q (записей: %d):\n", count);
    printf("  Среднее:                   %.2f\n", mean);
    printf("  Минимум:                   %.2f\n", min_q);
    printf("  Максимум:                  %.2f\n", max_q);
    printf("  Среднее квадратов значений: %.2f\n", mean_sq);
}

int process_file(const char* filename, double q0, double s_max, int show_fifo) {
    FILE* file = fopen(filename, "r");
    double fifo[FIFO_SIZE] = { 0.0 };
    int fifo_count = 0;
    int fifo_pos = 0;
    double x = 0.0;
    double q;
    double accum_s = 0.0;
    int state;
    int bad_record = 0;
    int record_num = 0;
    int valid_count = 0;
    double sum_q = 0.0;
    double sum_q2 = 0.0;
    double min_q = 0.0;
    double max_q = 0.0;

    if (file == NULL) {
        printf("Ошибка: не удалось открыть файл '%s'.\n\n", filename);
        return -1;
    }

    printf("\nНачало потоковой обработки файла '%s'\n", filename);

    while (1) {
        int status = read_next_x(file, &x, &bad_record);
        record_num++;

        if (status == 0) {
            break;
        }

        if (bad_record) {
            printf("Запись #%d: ОШИБКА — некорректные данные, запись пропущена.\n",
                record_num);
            continue;
        }

        q = compute_q(x);
        state = update_state_type_c(q, &accum_s, q0, s_max);

        printf("Запись #%d: T = %.2f C -> Q = %.2f (S = %.2f) -> Состояние: %d (%s)\n",
            record_num, x, q, accum_s, state, state_to_string(state));

        update_statistics(q, &valid_count, &sum_q, &sum_q2, &min_q, &max_q);

        push_fifo(fifo, &fifo_count, &fifo_pos, q);
        if (show_fifo) {
            print_fifo_window(fifo, fifo_count);
        }
    }

    printf("Конец обработки\n");
    if (valid_count == 0) {
        printf("Внимание: файл пуст или не содержит корректных записей.\n\n");
    }
    else {
        print_total_statistics(valid_count, sum_q, sum_q2, min_q, max_q);
        printf("\n");
    }

    fclose(file);
    return 0;
}
