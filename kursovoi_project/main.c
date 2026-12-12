#include <stdio.h>
#include <string.h>
#include <locale.h>
#include "monitoring.h"

static void clear_stdin_line(void)
{
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

/**
 * Главная функция программы. Выводит меню и запускает выбранный режим.
 * return 0 при завершении программы
 */
int main(void)
{
    setlocale(LC_ALL, "RUS");

    int choice = -1;                                // Выбор пользователя в главном меню
    int file_choice;                                // Выбор файла или режима ввода
    int q0_choice;                                  // Выбор способа задания порога
    int valid_input;                                // Проверка корректности выбора в меню
    FILE* fp;                                       // Указатель на открытый поток
    char filename[MAX_NAME_LEN] = DEFAULT_FILE;     // Имя файла
    double q0 = DEFAULT_Q0;                         // Пороговое значение

    printf("Мониторинг: Линия розлива — расход жидкости (Вариант 23)\n");
    do
    {
        valid_input = 1;
        printf("\nВыберите действие:\n");
        printf("1 - Ручной ввод и полный расчёт\n");
        printf("2 - Чтение из файла: вывести все записи\n");
        printf("3 - Чтение из файла: вывести только ниже порога Q0\n");
        printf("4 - Чтение из стандартного потока\n");
        printf("5 - Настроить файл и порог Q0\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            if (feof(stdin))
            {
                printf("\nВвод завершён.\n");
                break;
            }
            printf("Ошибка: введите целое число.\n");
            clear_stdin_line();
            valid_input = 0;
            choice = -1;
            continue;
        }
        clear_stdin_line();

        switch (choice)
        {
        case 1:
            run_manual();
            break;

        case 2:
            fp = fopen(filename, "r");
            if (fp == NULL)
            {
                printf("\nОшибка: не удалось открыть файл '%s'.\n", filename);
            }
            else
            {
                run_file_stream(fp, filename, q0, 0);
                fclose(fp);
            }
            break;

        case 3:
            fp = fopen(filename, "r");
            if (fp == NULL)
            {
                printf("\nОшибка: не удалось открыть файл '%s'.\n", filename);
            }
            else
            {
                run_file_stream(fp, filename, q0, 1);
                fclose(fp);
            }
            break;

        case 4:
            printf("\nВыберите режим вывода:\n");
            printf("1 - Вывести все записи\n");
            printf("2 - Вывести только записи ниже Q0\n");
            printf("Ваш выбор: ");
            if (scanf("%d", &file_choice) != 1)
            {
                printf("Ошибка ввода.\n");
                clear_stdin_line();
                break;
            }
            clear_stdin_line();

            if (file_choice != 1 && file_choice != 2)
            {
                printf("Неверный выбор режима.\n");
                break;
            }

            printf("\nВведите показания расхода, каждое с новой строки.\n");
            printf("Для завершения ввода нажмите Ctrl+Z (Windows) или Ctrl+D (Linux).\n");
            if (file_choice == 1)
            {
                run_file_stream(stdin, "stdin", q0, 0);
            }
            else
            {
                run_file_stream(stdin, "stdin", q0, 1);
            }
            clearerr(stdin);
            break;

        case 5:
            printf("Файл: 1 - %s, 2 - указать свой: ", DEFAULT_FILE);
            if (scanf("%d", &file_choice) == 1)
            {
                clear_stdin_line();
                switch (file_choice)
                {
                case 1:
                    strcpy(filename, DEFAULT_FILE);
                    break;
                case 2:
                    printf("Введите имя файла: ");
                    if (scanf("%127s", filename) == 1)
                    {
                        clear_stdin_line();
                    }
                    else
                    {
                        printf("Ошибка ввода имени файла.\n");
                        clear_stdin_line();
                    }
                    break;
                default:
                    printf("Неверный выбор файла.\n");
                    break;
                }
            }
            else
            {
                printf("Ошибка ввода выбора файла.\n");
                clear_stdin_line();
            }

            printf("Порог Q0: 1 - по умолчанию (%.1f), 2 - ввести свой: ", DEFAULT_Q0);
            if (scanf("%d", &q0_choice) == 1)
            {
                clear_stdin_line();
                switch (q0_choice)
                {
                case 1:
                    q0 = DEFAULT_Q0;
                    break;
                case 2:
                    printf("Введите порог Q0: ");
                    if (scanf("%lf", &q0) != 1)
                    {
                        printf("Ошибка ввода порога.\n");
                    }
                    clear_stdin_line();
                    break;
                default:
                    printf("Неверный выбор порога.\n");
                    break;
                }
            }
            else
            {
                printf("Ошибка ввода выбора порога.\n");
                clear_stdin_line();
            }
            break;

        case 0:
            printf("Работа программы завершена.\n");
            break;

        default:
            printf("Неверный пункт меню! Попробуйте снова.\n");
            valid_input = 0;
            break;
        }
    } while (choice != 0 || valid_input == 0);

    return 0;
}