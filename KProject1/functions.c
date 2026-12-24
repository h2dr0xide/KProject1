#include "reactor.h"

/*
 * Выводит текущие настройки и пункты главного меню.
 * Параметры: filename, q0, s_max, show_fifo.
 * Возвращает: ничего.
 */
void print_menu(const char* filename, double q0, double s_max, int show_fifo) {
    printf("Текущие настройки: файл = '%s', Q0 = %.2f, S_max = %.2f, FIFO = %s\n",
        filename, q0, s_max, show_fifo ? "ВКЛ" : "ВЫКЛ");
    printf("1 - Указать имя входного файла\n");
    printf("2 - Изменить пороги Q0 и S_max\n");
    printf("3 - Переключить вывод скользящего окна (FIFO)\n");
    printf("4 - Запустить обработку файла\n");
    printf("5 - Выход\n");
    printf("6 - Динамический массив\n");
    printf("Ваш выбор: ");
}

/*
 * Очищает остатки строки во входном потоке.
 * Параметры: нет.
 * Возвращает: ничего.
 */
void clear_input_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/*
 * Пропускает остаток некорректного токена до разделителя.
 * Параметры: file — поток.
 * Возвращает: ничего.
 */
static void skip_to_delimiter(FILE* file) {
    int ch;
    while ((ch = fgetc(file)) != EOF) {
        if (ch == ' ' || ch == '\t' || ch == '\n' || ch == '\r') {
            break;
        }
    }
}

/*
 * Читает следующее число x из потока; при мусоре пропускает токен.
 * Параметры: file — поток, x — указатель на значение.
 * Возвращает: READ_OK, READ_BAD или READ_EOF.
 */
ReadStatus read_next_x(FILE* file, double* x) {
    int rc = fscanf(file, "%lf", x);
    int next_ch;

    if (rc == EOF) {
        return READ_EOF;
    }
    if (rc != 1) {
        skip_to_delimiter(file);
        return READ_BAD;
    }

    next_ch = fgetc(file);
    if (next_ch != EOF && next_ch != ' ' && next_ch != '\t' &&
        next_ch != '\n' && next_ch != '\r') {
        skip_to_delimiter(file);
        return READ_BAD;
    }

    return READ_OK;
}

/*
 * Вычисляет индикатор процесса Q по показанию X (вариант 21).
 * Параметры: x — температура, °C.
 * Возвращает: значение Q.
 */
double compute_q(double x) {
    if (x < 100.0) {
        return 1.5 * x + 10.0;
    }
    if (x < 200.0) {
        return 0.8 * x + 80.0;
    }
    return 0.4 * x + 160.0;
}

/*
 * Обновляет накопленную сумму S, возвращает состояние и причину аварии.
 * Параметры: q, accum_s, q0, s_max, reason.
 * Возвращает: состояние ProcessState.
 */
ProcessState update_state_type_c(double q, double* accum_s, double q0, double s_max, AlarmReason* reason) {
    int over_q;
    int over_s;

    *accum_s += q;
    over_q = (q > q0);
    over_s = (*accum_s > s_max);

    if (reason != NULL) {
        *reason = ALARM_NONE;
    }

    if (over_q || over_s) {
        if (reason != NULL) {
            if (over_q && over_s) {
                *reason = ALARM_BOTH;
            }
            else if (over_q) {
                *reason = ALARM_Q;
            }
            else {
                *reason = ALARM_S;
            }
        }
        *accum_s = 0.0;
        return STATE_ALARM;
    }
    if (q > 0.8 * q0 || *accum_s > 0.8 * s_max) {
        return STATE_WARNING;
    }
    return STATE_NORMAL;
}

/*
 * Переводит код состояния в строку.
 * Параметры: state — состояние процесса.
 * Возвращает: текстовое название состояния.
 */
const char* state_to_string(ProcessState state) {
    if (state == STATE_ALARM) {
        return "авария";
    }
    if (state == STATE_WARNING) {
        return "предупреждение";
    }
    return "норма";
}

/*
 * Печатает причину срабатывания порога при аварии.
 * Параметры: state, reason.
 * Возвращает: ничего.
 */
void print_state_reason(ProcessState state, AlarmReason reason) {
    if (state != STATE_ALARM) {
        return;
    }
    if (reason == ALARM_BOTH) {
        printf(" (причина: Q > Q0 и S > S_max)");
    }
    else if (reason == ALARM_Q) {
        printf(" (причина: Q > Q0)");
    }
    else if (reason == ALARM_S) {
        printf(" (причина: S > S_max)");
    }
}

/*
 * Добавляет значение в кольцевой буфер FIFO.
 * Параметры: fifo, count, pos, value.
 * Возвращает: ничего.
 */
void push_fifo(double fifo[], int* count, int* pos, double value) {
    fifo[*pos] = value;
    *pos = (*pos + 1) % FIFO_SIZE;
    if (*count < FIFO_SIZE) {
        (*count)++;
    }
}

/*
 * Печатает текущее скользящее окно FIFO.
 * Параметры: fifo, count.
 * Возвращает: ничего.
 */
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

/*
 * Обновляет статистику по корректным значениям Q.
 * Параметры: q, valid_count, sum_q, sum_q2, min_q, max_q.
 * Возвращает: ничего.
 */
void update_statistics(double q, int* valid_count, double* sum_q,
    double* sum_q2, double* min_q, double* max_q) {
    if (*valid_count == 0) {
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
    (*valid_count)++;
}

/*
 * Печатает итоговую статистику по Q.
 * Параметры: count, sum_q, sum_q2, min_q, max_q.
 * Возвращает: ничего.
 */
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

/*
 * Обрабатывает одну считанную запись x: считает Q, состояние, статистику и FIFO.
 * Параметры: record_num, x, accum_s, q0, s_max, show_fifo, fifo, fifo_count, fifo_pos, stats.
 * Возвращает: ничего.
 */
void process_record(int record_num, double x, double* accum_s,
    double q0, double s_max, int show_fifo,
    double fifo[], int* fifo_count, int* fifo_pos,
    int* valid_count, double* sum_q, double* sum_q2, double* min_q, double* max_q) {
    double q = compute_q(x);
    AlarmReason reason = ALARM_NONE;
    ProcessState state = update_state_type_c(q, accum_s, q0, s_max, &reason);

    printf("Запись #%d: T = %.2f C -> Q = %.2f (S = %.2f) -> Состояние: %d (%s)",
        record_num, x, q, *accum_s, state, state_to_string(state));
    print_state_reason(state, reason);
    printf("\n");

    update_statistics(q, valid_count, sum_q, sum_q2, min_q, max_q);

    push_fifo(fifo, fifo_count, fifo_pos, q);
    if (show_fifo) {
        print_fifo_window(fifo, *fifo_count);
    }
}

/*
 * Потоково обрабатывает открытый файл или stdin и выводит итог.
 * Параметры: file, q0, s_max, show_fifo.
 * Возвращает: количество обработанных корректных записей.
 */
int process_file(FILE* file, double q0, double s_max, int show_fifo) {
    double fifo[FIFO_SIZE] = { 0.0 };
    int fifo_count = 0;
    int fifo_pos = 0;
    double x = 0.0;
    double accum_s = 0.0;
    int record_num = 0;
    int valid_count = 0;
    double sum_q = 0.0;
    double sum_q2 = 0.0;
    double min_q = 0.0;
    double max_q = 0.0;
    ReadStatus status;

    printf("\nНачало потоковой обработки\n");

    while ((status = read_next_x(file, &x)) != READ_EOF) {
        record_num++;

        if (status == READ_BAD) {
            printf("Запись #%d: ОШИБКА — некорректные данные, запись пропущена.\n",
                record_num);
            continue;
        }

        process_record(record_num, x, &accum_s, q0, s_max, show_fifo,
            fifo, &fifo_count, &fifo_pos,
            &valid_count, &sum_q, &sum_q2, &min_q, &max_q);
    }

    printf("Конец обработки\n");
    if (valid_count == 0) {
        printf("Внимание: файл пуст или не содержит корректных записей.\n\n");
    }
    else {
        print_total_statistics(valid_count, sum_q, sum_q2, min_q, max_q);
        printf("\n");
    }

    return valid_count;
}