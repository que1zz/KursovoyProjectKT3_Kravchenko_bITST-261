#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <locale.h>

#define STATE_NORMAL   0
#define STATE_WARNING  1

#define LINE_OK     0
#define LINE_EMPTY  1
#define LINE_BAD    2
#define LINE_RANGE  3

#define N           70
#define X_MIN       1.0
#define X_MAX       8.0
#define SIZE        100
#define FILES_COUNT 4



double calc_q(double x)
{
    if (x < 2.0)
        return (x - 2.0) * (x - 2.0) + 10.0;
    if (x <= 5.0)
        return 3.0 * (x - 3.5) + 50.0;
    return 2.0 * sqrt(x - 5.0 + 1.0) + 60.0;
}

int check_state(double q, double q0, double delta_q)
{
    if (fabs(q - q0) > delta_q)
        return STATE_WARNING;
    return STATE_NORMAL;
}

int parse_line(char* line, double* x)
{
    double value;
    char extra;
    int n;

    n = sscanf(line, "%lf %c", &value, &extra);

    if (n == EOF)
        return LINE_EMPTY;
    if (n != 1)
        return LINE_BAD;
    if (value < X_MIN || value > X_MAX)
        return LINE_RANGE;

    *x = value;
    return LINE_OK;
}

int read_int(void)
{
    char buf[SIZE];
    int n;

    if (fgets(buf, SIZE, stdin) == NULL)
        return 0;
    if (sscanf(buf, "%d", &n) != 1)
        return -1;
    return n;
}
int ask_double(double* value)
{
    char buf[SIZE];

    if (fgets(buf, SIZE, stdin) == NULL)
        return 0;
    if (sscanf(buf, "%lf", value) != 1)
        return 0;
    return 1;
}

void print_menu(char* filename, double q0, double delta_q, int show_all)
{
    printf("\n----- МЕНЮ -----\n");
    printf("1. Файл с данными: %s\n", filename);
    printf("2. Q0 = %.2f, допуск dQ = %.2f\n", q0, delta_q);
    if (show_all)
        printf("3. Режим вывода: все записи\n");
    else
        printf("3. Режим вывода: только ПРЕДУПРЕЖДЕНИЕ\n");
    printf("4. Запустить обработку файла\n");
    printf("0. Выход\n");
}

void process_file(char* filename, double q0, double delta_q, int show_all)
{
    FILE* f;
    char line[SIZE];
    double x, q;
    int status, state;
    int line_no = 0, count_ok = 0, count_norm = 0, count_warn = 0, count_bad = 0;

    f = fopen(filename, "r");
    if (f == NULL) {
        printf("Ошибка: не удалось открыть файл \"%s\".\n", filename);
        return;
    }

    printf("\nОбработка файла \"%s\":\n", filename);

    while (fgets(line, SIZE, f) != NULL) {
        line_no++;
        status = parse_line(line, &x);

        if (status == LINE_EMPTY)
            continue;
        if (status == LINE_BAD) {
            count_bad++;
            printf("Строка %2d: ошибка, в строке не число. Запись пропущена.\n", line_no);
            continue;
        }
        if (status == LINE_RANGE) {
            count_bad++;
            printf("Строка %2d: ошибка, значение вне диапазона 1...8 бар. Запись пропущена.\n", line_no);
            continue;
        }

        q = calc_q(x);
        state = check_state(q, q0, delta_q);
        count_ok++;
        if (state == STATE_WARNING)
            count_warn++;
        else
            count_norm++;

        if (show_all || state == STATE_WARNING) {
            printf("Строка %2d: X = %.2f  Q = %.2f  ", line_no, x, q);
            if (state == STATE_WARNING)
                printf("ПРЕДУПРЕЖДЕНИЕ\n");
            else
                printf("НОРМА\n");
        }
    }
    fclose(f);

    if (count_ok + count_bad == 0) {
        printf("Файл пуст: в нём нет ни одной записи.\n");
        return;
    }
    printf("Конец файла. Итого записей: %d (верных %d, ошибочных %d).\n",
        count_ok + count_bad, count_ok, count_bad);
    printf("НОРМА: %d, ПРЕДУПРЕЖДЕНИЕ: %d.\n", count_norm, count_warn);
    if (count_ok + count_bad != N)
        printf("Внимание: по заданию ожидалось %d измерений.\n", N);
}
