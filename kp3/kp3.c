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

double calc_q(double x);
int check_state(double q, double q0, double delta_q);
int parse_line(char* line, double* x);
int read_int(void);
int ask_double(double* value);
void print_menu(char* filename, double q0, double delta_q, int show_all);
void process_file(char* filename, double q0, double delta_q, int show_all);

int main(void)
{
    char filename[SIZE] = "data.txt";
    char buf[SIZE];
    double q0 = 50.0, delta_q = 11.0;
    const char* files[FILES_COUNT] = { "data.txt", "data_test.txt", "data_errors.txt", "data_empty.txt" };
    double new_q0, new_delta;
    int show_all = 1;
    int choice = -1;
    int pick, i;

    setlocale(LC_CTYPE, "");

    printf("Мониторинг давления инертного газа в реакторе.\n");
    printf("Программа читает измерения X (бар) из файла, переводит их в Q\n");
    printf("и определяет состояние процесса (НОРМА / ПРЕДУПРЕЖДЕНИЕ).\n");

    while (choice != 0) {
        print_menu(filename, q0, delta_q, show_all);
        printf("Ваш выбор: ");
        choice = read_int();

        switch (choice) {
        case 1:
            printf("Выберите файл:\n");
            for (i = 0; i < FILES_COUNT; i++)
                printf("%d. %s\n", i + 1, files[i]);
            printf("%d. Ввести имя вручную\n", FILES_COUNT + 1);
            printf("Ваш выбор: ");
            pick = read_int();
            if (pick >= 1 && pick <= FILES_COUNT) {
                strcpy(filename, files[pick - 1]);
            }
            else if (pick == FILES_COUNT + 1) {
                printf("Имя файла: ");
                if (fgets(buf, SIZE, stdin) != NULL) {
                    buf[strcspn(buf, "\r\n")] = '\0';
                    if (buf[0] != '\0')
                        strcpy(filename, buf);
                }
            }
            else {printf("Нет такого пункта, файл не изменён.\n");}
            break;
        case 2:
            printf("Новое Q0: ");
            if (!ask_double(&new_q0)) {
                printf("Ошибка: нужно число, настройки не изменены.\n");
            }
            else {
                printf("Новый допуск dQ (больше 0): ");
                if (!ask_double(&new_delta) || new_delta <= 0) {
                    printf("Ошибка: нужно число больше 0, настройки не изменены.\n");
                }
                else {
                    q0 = new_q0;
                    delta_q = new_delta;
                }
            }
            break;
        case 3:
            show_all = !show_all;
            break;
        case 4:
            process_file(filename, q0, delta_q, show_all);
            break;
        case 0:
            break;
        default:
            printf("Нет такого пункта меню.\n");
        }
    }

    printf("Работа завершена.\n");
    return 0;
}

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
