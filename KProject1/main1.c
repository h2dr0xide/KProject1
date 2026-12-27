#include "reactor.h"
#include <locale.h>
#include <string.h>
#include <stdlib.h>
#include "arrays.h"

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
        clear_input_buffer();

        if (choice == 1) {
            printf("Введите имя входного файла (или '-' для stdin): ");
            if (scanf("%255s", filename) != 1) {
                clear_input_buffer();
                printf("Не удалось прочитать имя файла.\n\n");
            }
            else {
                clear_input_buffer();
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
                clear_input_buffer();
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
        else if (choice == 5) {
            printf("Работа программы завершена.\n");
        }
        else if (choice == 6) {
            int n = 6;
            double* arr = (double*)malloc((size_t)(n + 1) * sizeof(double));
            double* trunc_arr = NULL;

            if (arr == NULL) {
                printf("Ошибка выделения памяти.\n\n");
            }
            else {
                full_elements(arr, n);
                printf("Массив func(x):\n");
                put_elements(arr, n);

                trunc_arr = calc_elements(arr, n);
                if (trunc_arr != NULL) {
                    printf("Без дробной части:\n");
                    put_elements(trunc_arr, n);
                    free(trunc_arr);
                }

                printf("Минимум по индексу: %d\n", index_min_element(arr, n));
                n = insert_random(arr, n);
                n = delete_k(arr, n, 0);
                put_elements(arr, n);

                free(arr);
            }
        }
        else if (choice == 7) {
            run_single_measurement_mode(q0);
            printf("\n");
        }
        else {
            printf("Выберите пункт от 1 до 7 (5 — выход).\n\n");
        }
    } while (choice != 5);

    return 0;
}