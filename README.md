# Курсовой проект «Мониторинг технологического процесса»

Денисова С.В. бИЦТ-261 Вариант А21

## КТ3

* **Чтение данных из файла и потоковый цикл**
  * Реализовано открытие текстового файла с показаниями температуры $X$ и последовательное чтение записей до конца файла (`EOF`)
  * Для каждого измерения сохранён порядок действий: чтение `X` → расчёт `Q` → контроль состояния → вывод результата → переход к следующей записи
* **Обработка ошибок и граничных случаев**
  * Обработаны ошибки открытия файла (файл не найден или недоступен) с возвратом в меню без аварийного завершения программы.
  * Добавлена обработка некорректных записей (например, текстовых символов вместо числа): ошибочный токен пропускается с выводом сообщения, а обработка файла продолжается
  * Учтены пустые файлы и файлы без корректных данных (выводится предупреждение, корректно вызывается закрытие файла)
* **Вариант 21 («Реактор — температура», контроль Тип С)**
  * Реализован расчёт индикатора $Q(x)$ по формуле варианта: $1.5x + 10$ при $x < 100$, $0.8x + 80$ при $100 \le x < 200$ и $0.4x + 160$ при $x \ge 200$
  * Реализован контроль состояния (`0` — норма, `1` — предупреждение, `2` — авария) с учётом порога $Q_0 = 220$ и накопленной суммы $S_{\max} = 500$
* **Скользящее окно (FIFO) и итоговая статистика**
  * Добавлено скользящее окно фиксированного размера (FIFO) для отслеживания последних значений $Q$ в потоке с возможностью включать и отключать его вывод
  * Реализован расчёт итоговой статистики по всем корректным значениям $Q$: среднее, минимум, максимум и среднее квадратов значений
* **Интерфейс управления настройками и режимами**
  * Добавлено консольное меню, позволяющее задать имя входного файла, изменить пороги $Q_0$ и $S_{\max}$, переключить вывод скользящего окна FIFO и запустить обработку файла

## Цель работы
Разработать программу на языке C, моделирующую цифровой двойник
технологического процесса по данным, поступающим от датчика. Программа
последовательно получает показания датчика, преобразует их в индикатор
состояния процесса Q, выполняет оперативный контроль и затем проводит
статистический анализ накопленного массива.

## Постановка задачи
Датчик технологической установки работает непрерывно и формирует
последовательность показаний X₁, X₂, …, Xₙ. (В программной реализации -
показания последовательно считываются из файла). Каждое показание
преобразуется по индивидуальной кусочной функции в индикатор технологического
процесса: `Qᵢ = f(Xᵢ)`
Контроль выполняется непосредственно при поступлении нового значения `Qᵢ`.


## Входные данные

Программа считывает последовательность показаний датчика температуры $X$ (в °C) из текстового файла (по умолчанию `znach.txt`)

### Формат входного файла
* Каждое измерение записывается как число с плавающей точкой (`double`), разделённое пробелом, табуляцией или переводом строки.
* Допускается запись значений в столбик (по одному числу на строку) или в строку через пробел.
* Некорректные токены (например, текст вроде `abc`): программа отмечает запись как ошибочную, пропускает её и продолжает чтение следующих данных
* Пустой файл или файл без корректных чисел обрабатывается корректно с выводом предупреждения

### Пример файла `znach.txt`
```text
50.0
150.0
250.0
```

## Формула Q

$$
Q(x) = 
\begin{cases} 
1.5x + 10, & x < 100 \\
0.8x + 80, & 100 \le x < 200 \\
0.4x + 160, & x \ge 200 
\end{cases}
$$


## Ручной расчет Q для трёх значений X
1. Пусть X = 50:
   Q(50) = 1.5 * 50 + 10 = 75 + 10 = 85
2. Пусть X = 150:
   Q(150) = 0.8 * 150 + 80 = 120 + 80 = 200
3. Пусть X = 250:
   Q(250) = 0.4 * 250 + 160 = 100 + 160 = 260

## Таблица тестовых примеров

![Таблица тестовых примеров](tabl3.png)

## Фактический вывод программы

![Фактический вывод программы](potok.png)

## Блок-схемa

### Блок-схема 1 (меню)

![Блок-схема 1](KPdiagr1.png)

### Блок-схема 2 (чтение файла)

![Блок-схема 2](KPdiagr2.png)

### Блок-схема 3 (расчёт Q)

![Блок-схема 3](KPdiagr3.png)

## Работа программы

![Программа](prog.png)

## Код программы

main1.c
```C
#include "reactor.h"
#include <locale.h>
#include <string.h>

int main(void) {
    char filename[256] = "znach.txt";
    double q0 = DEFAULT_Q0;
    double s_max = DEFAULT_S_MAX;
    int show_fifo = 1;
    int choice = 0;

    setlocale(LC_ALL, "");

    printf("Вариант 21. Реактор — температура (Контроль: Тип С).\n");
    printf("Читает температуру X из файла, вычисляет Q, контролирует состояние и считает статистику.\n\n");

    do {
        print_menu(filename, q0, s_max, show_fifo);

        if (scanf("%d", &choice) != 1) {
            clear_input_buffer();
            printf("Ошибка ввода пункта меню. Повторите попытку.\n\n");
            choice = 0;
            continue;
        }

        if (choice == 1) {
            printf("Введите имя входного файла (или '-' для stdin): ");
            if (scanf("%255s", filename) != 1) {
                clear_input_buffer();
                printf("Не удалось прочитать имя файла.\n\n");
            }
            else {
                printf("Файл обновлён: %s\n\n", filename);
            }
        }
        else if (choice == 2) {
            printf("Введите новые пороги Q0 и S_max через пробел: ");
            if (scanf("%lf %lf", &q0, &s_max) != 2 || q0 <= 0.0 || s_max <= 0.0) {
                clear_input_buffer();
                printf("Некорректные значения. Возвращены значения по умолчанию.\n\n");
                q0 = DEFAULT_Q0;
                s_max = DEFAULT_S_MAX;
            }
            else {
                printf("Установлены пороги: Q0 = %.2f, S_max = %.2f\n\n", q0, s_max);
            }
        }
        else if (choice == 3) {
            show_fifo = !show_fifo;
            printf("Вывод скользящего окна (FIFO): %s\n\n", show_fifo ? "ВКЛ" : "ВЫКЛ");
        }
        else if (choice == 4) {
            FILE* file = (strcmp(filename, "-") == 0) ? stdin : fopen(filename, "r");
            if (file == NULL) {
                printf("Ошибка: не удалось открыть файл '%s'.\n\n", filename);
            }
            else {
                process_file(file, q0, s_max, show_fifo);
                if (file != stdin) {
                    fclose(file);
                }
            }
        }
        else if (choice != 5) {
            printf("Выберите пункт от 1 до 5.\n\n");
        }
    } while (choice != 5);

    printf("Работа программы завершена.\n");
    return 0;
}
```

functions.c
```C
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
```

reactor.h
```C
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

/* Прототипы функций */
void print_menu(const char* filename, double q0, double s_max, int show_fifo);
void clear_input_buffer(void);
ReadStatus read_next_x(FILE* file, double* x);
double compute_q(double x);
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
```

