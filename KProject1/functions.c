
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

/*
 * Чтение очередного значения температуры X из файла.
 * Возвращает 1 при прочитанном числе или битой записи (bad_record = 1).
 * Возвращает 0 при достижении конца файла (EOF).
 */
int read_next_x(FILE* file, double* x, int* bad_record) {
    int res;
    *bad_record = 0;

    res = fscanf(file, "%lf", x);
    if (res == 1) {
        return 1;
    }
    if (res == EOF) {
        return 0;
    }

    char trash[128];
    if (fscanf(file, "%127s", trash) == 1) {
        *bad_record = 1;
        return 1;
    }

    return 0;
}

/*
 * Формула варианта 21:
 * Q(x) = 1.5*x + 10,     x < 100
 * Q(x) = 0.8*x + 80,     100 <= x < 200
 * Q(x) = 0.4*x + 160,    x >= 200
 */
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

/*
 * Контроль Тип С с накоплением S и порогами Q0, S_max:
 * 2 - авария (Q > Q0 или S > S_max), при аварии накопление S сбрасывается в 0;
 * 1 - предупреждение (Q > 0.8*Q0 или S > 0.8*S_max);
 * 0 - норма.
 */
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

void print_state_name(int state) {
    if (state == 2) {
        printf("авария");
    }
    else if (state == 1) {
        printf("предупреждение");
    }
    else {
        printf("норма");
    }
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