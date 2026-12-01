#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include "header.h"

#define FILES_COUNT 4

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
            else {
                printf("Нет такого пункта, файл не изменён.\n");
            }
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
