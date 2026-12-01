#include <stdio.h>
#include <locale.h>
#include <windows.h>
#include "monitoring.h"

int main(void)
{
    setlocale(LC_ALL, "RUS");
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    int choice;
    int file_choice;
    int q0_choice;
    int valid_input;
    int only_below = 0;
    char filename[MAX_NAME_LEN] = DEFAULT_FILE;
    double q0 = DEFAULT_Q0;

    printf("Мониторинг: Линия розлива — расход жидкости (Вариант 23)\n");
    do
    {
        valid_input = 1;
        printf("\nВыберите действие:\n");
        printf("1 - Ручной ввод и полный расчёт\n");
        printf("2 - Чтение из файла: вывести все записи\n");
        printf("3 - Чтение из файла: вывести только ниже порога Q0\n");
        printf("4 - Настроить файл и порог Q0\n");
        printf("0 - Выход\n");
        printf("Ваш выбор: ");

        if (scanf("%d", &choice) != 1)
        {
            printf("Ошибка: введите целое число.\n");
            while (getchar() != '\n')
            {
            }
            valid_input = 0;
            choice = -1;
            continue;
        }

        switch (choice)
        {
        case 1:
            run_manual();
            break;

        case 2:
            only_below = 0;
            run_file_stream(filename, q0, only_below);
            break;

        case 3:
            only_below = 1;
            run_file_stream(filename, q0, only_below);
            break;

        case 4:
            printf("Файл: 1 - %s, 2 - указать свой: ", DEFAULT_FILE);
            if (scanf("%d", &file_choice) == 1)
            {
                switch (file_choice)
                {
                case 1:
                    break;
                case 2:
                    printf("Введите имя файла: ");
                    scanf("%127s", filename);
                    break;
                default:
                    printf("Неверный выбор файла.\n");
                    break;
                }
            }

            printf("Порог Q0: 1 - по умолчанию (%.1f), 2 - ввести свой: ", DEFAULT_Q0);
            if (scanf("%d", &q0_choice) == 1)
            {
                switch (q0_choice)
                {
                case 1:
                    q0 = DEFAULT_Q0;
                    break;
                case 2:
                    printf("Введите порог Q0: ");
                    scanf("%lf", &q0);
                    break;
                default:
                    printf("Неверный выбор порога.\n");
                    break;
                }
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