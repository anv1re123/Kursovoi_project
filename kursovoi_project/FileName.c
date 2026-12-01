#include <stdio.h>
#include <locale.h>
#include <windows.h>

#define MAX_N 100
#define MAX_NAME_LEN 128
#define MAX_LINE_LEN 128
#define DEFAULT_FILE "data.txt"

#define COEFF_A 1.5
#define COEFF_B 5.0
#define COEFF_C 30.0
#define COEFF_D 0.6
#define COEFF_E 70.0

#define LIMIT_LOW 50.0
#define LIMIT_MAX 100.0
#define DEFAULT_Q0 100.0

int read_line(FILE* in, char* line, int size);
int read_data(int* n, double x[], double* q0);
double calc_Q(double X);
int check_control(double Q_i, double Q0);
const char* get_state(double Q_i, double Q0);
void run_manual(void);
void run_file_stream(const char filename[], double q0, int only_below);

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

void run_manual(void)
{
    int n;
    int i;
    int ctrl;
    int current_streak = 0;
    int max_streak = 0;
    double q0;
    double x[MAX_N];
    double q[MAX_N];
    const char* state;

    if (read_data(&n, x, &q0) == 0)
    {
        printf("Ошибка ввода данных!\n");
        return;
    }

    printf("\nРезультаты расчёта и контроля:\n");

    for (i = 0; i < n; i++)
    {
        q[i] = calc_Q(x[i]);
        ctrl = check_control(q[i], q0);
        state = get_state(q[i], q0);

        if (ctrl == 1)
        {
            current_streak++;
            if (current_streak > max_streak)
            {
                max_streak = current_streak;
            }
        }
        else
        {
            current_streak = 0;
        }

        printf("\nИзмерение %d:\n", i + 1);
        printf("Расход X: %.2lf мл/с\n", x[i]);
        printf("Значение Q: %.2lf\n", q[i]);
        if (ctrl == 1)
        {
            printf("Значение ниже порога Q0 (%.2lf)\n", q0);
        }
        else
        {
            printf("Значение выше порога Q0 (%.2lf)\n", q0);
        }
        printf("Состояние: %s\n", state);
    }

    printf("\nМаксимальная серия подряд ниже Q0: %d\n", max_streak);
}

int read_line(FILE* in, char* line, int size)
{
    if (fgets(line, size, in) == NULL)
    {
        return 0;
    }
    for (int i = 0; line[i] != '\0'; i++)
    {
        if (line[i] == '\n')
        {
            line[i] = '\0';
        }
    }
    return 1;
}

void run_file_stream(const char filename[], double q0, int only_below)
{
    FILE* fp = fopen(filename, "r");
    if (fp == NULL)
    {
        printf("\nОшибка: не удалось открыть файл '%s'.\n", filename);
        return;
    }

    char line[MAX_LINE_LEN];
    char extra;
    double x;
    double q;
    int ctrl;
    int current_streak = 0;
    int max_streak = 0;

    printf("\nПотоковая обработка файла '%s' (Q0 = %.2lf):\n", filename, q0);
    while (read_line(fp, line, MAX_LINE_LEN) == 1)
    {
        if (sscanf(line, " %lf %c", &x, &extra) != 1)
        {
            printf("Ошибка: некорректная строка '%s' (пропущено).\n", line);
            continue;
        }
        if (x < 0.0)
        {
            printf("Ошибка: расход X = %.2lf < 0 (пропущено).\n", x);
            continue;
        }

        q = calc_Q(x);
        ctrl = check_control(q, q0);
        const char* state = get_state(q, q0);

        if (ctrl == 1)
        {
            current_streak++;
            if (current_streak > max_streak)
            {
                max_streak = current_streak;
            }
        }
        else
        {
            current_streak = 0;
        }

        if (only_below == 0 || ctrl == 1)
        {
            if (ctrl == 1)
            {
                printf("X = %.2lf мл/с -> Q = %.2lf | Ниже Q0: ДА | Состояние: %s\n", x, q, state);
            }
            else
            {
                printf("X = %.2lf мл/с -> Q = %.2lf | Ниже Q0: НЕТ | Состояние: %s\n", x, q, state);
            }
        }
    }

    printf("Максимальная серия подряд ниже Q0: %d\n", max_streak);
    printf("Конец файла.\n");
    fclose(fp);
}

int read_data(int* n, double x[], double* q0)
{
    int i;
    printf("Введите количество тестовых значений (1-%d): ", MAX_N);
    if (scanf("%d", n) != 1)
    {
        return 0;
    }
    if (*n < 1 || *n > MAX_N)
    {
        return 0;
    }
    printf("Введите порог Q0 (например, %.1f): ", DEFAULT_Q0);
    if (scanf("%lf", q0) != 1)
    {
        return 0;
    }
    for (i = 0; i < *n; i++)
    {
        printf("Введите расход X[%d] (мл/с): ", i + 1);
        if (scanf("%lf", &x[i]) != 1)
        {
            return 0;
        }
        if (x[i] < 0.0)
        {
            return 0;
        }
    }
    return 1;
}

double calc_Q(double X)
{
    if (X < LIMIT_LOW)
    {
        return COEFF_A * X + COEFF_B;
    }
    else if (X < LIMIT_MAX)
    {
        return X + COEFF_C;
    }
    else
    {
        return COEFF_D * X + COEFF_E;
    }
}

int check_control(double Q_i, double Q0)
{
    if (Q_i < Q0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

const char* get_state(double Q_i, double Q0)
{
    if (Q_i < Q0 * 0.8)
    {
        return "ТРЕВОГА";
    }
    if (Q_i < Q0)
    {
        return "ПРЕДУПРЕЖДЕНИЕ";
    }
    return "НОРМА";
}