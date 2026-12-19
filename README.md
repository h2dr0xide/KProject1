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

## Блок-схемa

### Блок-схема 1 (меню)

![Блок-схема 1](KPdiagr1.png)

### Блок-схема 2 (чтение файла)

![Блок-схема 2](KPdiagr2.png)

### Блок-схема 3 (расчёт Q)

![Блок-схема 3](KPdiagr3.png)

## Работа программы

![Программа](prog.png)



## Программа
```C

#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>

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

int main(void) {
    char filename[256] = "znach.txt";
    double q0 = DEFAULT_Q0;
    double s_max = DEFAULT_S_MAX;
    int show_fifo = 1;
    int choice = 0;

    setlocale(LC_CTYPE, "RUS");

    printf("Вариант 21. Реактор — температура (Контроль: Тип С).\n");
    printf("Читает температуру X из файла, вычисляет Q, контролирует состояние и считает статистику.\n\n");

    do {
        print_menu(filename, q0, s_max, show_fifo);
        if (scanf("%d", &choice) != 1) {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
            printf("Ошибка ввода пункта меню. Повторите попытку.\n\n");
            choice = 0;
            continue;
        }

        if (choice == 1) {
            printf("Введите имя входного файла: ");
            scanf("%255s", filename);
            printf("Файл обновлён: %s\n\n", filename);
        }
        else if (choice == 2) {
            printf("Введите новые пороги Q0 и S_max через пробел: ");
            if (scanf("%lf %lf", &q0, &s_max) != 2 || q0 <= 0.0 || s_max <= 0.0) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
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
            FILE* file = fopen(filename, "r");
            if (file == NULL) {
                printf("Ошибка: не удалось открыть файл '%s'.\n\n", filename);
                continue;
            }

            double fifo[FIFO_SIZE] = { 0.0 };
            int fifo_count = 0;
            int fifo_pos = 0;

            double x = 0.0;
            double q = 0.0;
            double accum_s = 0.0;
            int state = 0;
            int bad_record = 0;
            int line_num = 0;

            /* Переменные для итоговой статистики по Q */
            int valid_count = 0;
            double sum_q = 0.0;
            double sum_q2 = 0.0;
            double min_q = 0.0;
            double max_q = 0.0;

            printf("\n Начало потоковой обработки файла '%s' \n", filename);

            while (1) {
                int status = read_next_x(file, &x, &bad_record);
                line_num++;

                if (status == 0) {
                    /* Конец файла */
                    break;
                }

                if (bad_record) {
                    printf("Запись #%d: ОШИБКА — некорректные данные, запись пропущена.\n",
                        line_num);
                    continue;
                }

                /* Порядок: прочитать X -> вычислить Q -> контроль -> показать состояние */
                q = compute_q(x);
                state = update_state_type_c(q, &accum_s, q0, s_max);

                printf("Запись #%d: T = %.2f C -> Q = %.2f (S = %.2f) -> Состояние: %d (",
                    line_num, x, q, accum_s, state);
                print_state_name(state);
                printf(")\n");

                /* Обновление общей статистики по Q */
                if (valid_count == 0) {
                    min_q = q;
                    max_q = q;
                }
                else {
                    if (q < min_q) {
                        min_q = q;
                    }
                    if (q > max_q) {
                        max_q = q;
                    }
                }
                sum_q += q;
                sum_q2 += q * q;
                valid_count++;

                /* Скользящее окно FIFO */
                push_fifo(fifo, &fifo_count, &fifo_pos, q);
                if (show_fifo) {
                    print_fifo_window(fifo, fifo_count);
                }
            }

            printf(" Конец обработки \n");
            if (valid_count == 0) {
                printf("Внимание: файл пуст или не содержит корректных записей.\n\n");
            }
            else {
                print_total_statistics(valid_count, sum_q, sum_q2, min_q, max_q);
                printf("\n");
            }

            fclose(file);
        }
        else if (choice != 5) {
            printf("Выберите пункт от 1 до 5.\n\n");
        }
    } while (choice != 5);

    printf("Работа программы завершена.\n");
    return 0;
}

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

```
