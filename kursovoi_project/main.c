
#include <stdio.h>
#include <string.h>
#include <locale.h>
#include "monitoring.h"

/*
 * Главная функция программы.
 * Выводит меню, получает выбор пользователя и запускает нужный режим.
 * После завершения мониторинга запускает статистическую обработку.
 * return 0 при успешном завершении программы.
 */
int main(void)
{
    setlocale(LC_ALL, "RUS");
    setlocale(LC_NUMERIC, "C");   // дробные числа пишутся с точкой

    int choice = -1; /* Выбранный пользователем пункт главного меню */
    int file_choice; /* Выбор файла или режима вывода */
    int q0_choice; /* Выбор способа установки порога Q0 */
    int valid_input; /* Признак корректности выбора пункта меню */
    int n = 0; /* Количество сохранённых значений Q */

    char filename[MAX_NAME_LEN] = DEFAULT_FILE; /* Имя файла для чтения */

    double q0 = DEFAULT_Q0; /* Текущее пороговое значение */
    double new_q0; /* Новое значение порога */
    double q_values[MAX_N]; /* Массив рассчитанных значений Q */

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
            /* Ручной ввод показаний и сохранение значений Q */
            if (run_manual(q_values, &n) == 1)
            {
                print_statistics(q_values, n);
            }
            break;

        case 2:
            /* Чтение файла и вывод всех корректных записей */
            if (process_file(filename, q0, 0, q_values, &n) == 1)
            {
                print_statistics(q_values, n);
            }
            break;

        case 3:
            /* Чтение файла и вывод только записей ниже порога Q0 */
            if (process_file(filename, q0, 1, q_values, &n) == 1)
            {
                print_statistics(q_values, n);
            }
            break;

        case 4:
            /* Выбор режима обработки стандартного потока ввода */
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

            /* Обработка стандартного потока и сохранение значений Q */
            run_file_stream(stdin, "stdin", q0,
                file_choice == 2 ? 1 : 0, q_values, &n);

            /* Статистическая обработка после завершения мониторинга */
            print_statistics(q_values, n);

            /* Сбрасывает признак конца стандартного потока */
            clearerr(stdin);
            break;

        case 5:
            /* Выбор файла для последующей обработки */
            printf("Файл: 1 - %s, 2 - указать свой: ", DEFAULT_FILE);

            if (scanf("%d", &file_choice) == 1)
            {
                clear_stdin_line();

                switch (file_choice)
                {
                case 1:
                    /* Использование файла по умолчанию */
                    strcpy(filename, DEFAULT_FILE);
                    break;

                case 2:
                    /* Ввод пользователем имени собственного файла */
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

            /* Выбор способа установки порога Q0 */
            printf("\nПорог Q0: 1 - по умолчанию (%.1f), 2 - ввести свой: ",
                DEFAULT_Q0);

            if (scanf("%d", &q0_choice) == 1)
            {
                clear_stdin_line();

                switch (q0_choice)
                {
                case 1:
                    /* Установка порога Q0 по умолчанию */
                    q0 = DEFAULT_Q0;
                    break;

                case 2:
                    /* Ввод нового порогового значения */
                    printf("Введите порог Q0: ");

                    if (read_value(&new_q0) == 1 && new_q0 > 0.0)
                    {
                        q0 = new_q0;
                        printf("Новый порог Q0 установлен: %.2lf\n", q0);
                    }
                    else
                    {
                        printf("Ошибка: Q0 должен быть больше нуля. Старое значение сохранено.\n");
                    }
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
            /* Завершение работы программы */
            printf("Работа программы завершена.\n");
            break;

        default:
            /* Обработка неверного пункта меню */
            printf("Неверный пункт меню! Попробуйте снова.\n");
            valid_input = 0;
            break;
        }

    } while (choice != 0 || valid_input == 0);

    return 0;
}
