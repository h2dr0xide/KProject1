
#define _CRT_SECURE_NO_WARNINGS
#include "reactor.h"
#include <locale.h>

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

