
#include <stdio.h>
#include <locale.h>

#define Q0 220.0

// Прототипы функций
double read_value(void);
double compute_q(double x);
int update_state(double q, int current_state);
void calc_statistics(double q_array[], int size);

int main(void) {
    // Объявление переменных
    double x, q;
    int state;
    double test_q[] = { 85.0, 200.0, 260.0 };

    setlocale(LC_CTYPE, "RUS");

    // Приветствие и назначение программы
    printf("Программа мониторинга технологического процесса.\n");
    printf("Считывает показания датчика X, вычисляет индикатор Q\n");
    printf("и выполняет контроль состояния процесса.\n\n");

    // Чтение входного значения
    x = read_value();
    printf("Считано X = %.2f\n", x);

    // Расчёт индикатора
    q = compute_q(x);
    printf("Рассчитано Q = %.2f\n", q);

    // Контроль состояния
    state = update_state(q, 0);

    // Вывод результата
    printf("Результат: X = %.2f, Q = %.2f, Состояние = %d\n",
        x, q, state);

    // Расчёт статистики
    calc_statistics(test_q, 3);

    return 0;
}

// Чтение входного значения X
double read_value(void) {
    // Временное тестовое значение
    return 150.0;
}

// Расчёт индикатора Q по кусочно-заданной формуле
double compute_q(double x) {
    if (x >= 0 && x < 100.0) {
        return 1.5 * x + 10.0;
    }
    else if (x >= 100.0 && x < 200.0) {
        return 0.8 * x + 80.0;
    }
    else {
        return 0.4 * x + 160.0;
    }
}

// Контроль и переход состояний
// 0 — норма, 1 — предупреждение, 2 — авария
int update_state(double q, int current_state) {
    if (q > Q0)
        return 2;

    if (q > Q0 * 0.8)
        return 1;

    return 0;
}

// Расчёт статистики
void calc_statistics(double q_array[], int size) {
    printf("Статистика: получен массив из %d элементов\n", size);
}
