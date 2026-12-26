
#include <stdio.h>
#include <math.h>
#include "monitoring.h"

/*
 * Очищает оставшиеся символы до конца строки стандартного ввода.
 */
void clear_stdin_line(void)
{
    int ch; /* Очередной считанный символ */

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

/*
 * Проверяет допустимость значения расхода.
 * value — проверяемое значение.
 * return 1, если значение конечное и неотрицательное, иначе 0.
 */
int is_valid_value(double value)
{
    return isfinite(value) && value >= 0.0;
}

/*
 * Считывает и проверяет значение из стандартного ввода.
 * x — адрес переменной для сохранения значения.
 * return 1, если значение введено правильно, иначе 0.
 */
int read_value(double* x)
{
    int ch; /* Очередной считанный символ */
    int extra_characters = 0; /* Признак лишних символов после числа */

    if (scanf("%lf", x) != 1)
    {
        clear_stdin_line();
        printf("Ошибка: введено некорректное значение.\n");
        return 0;
    }

    ch = getchar();

    while (ch != '\n' && ch != EOF)
    {
        if (ch != ' ' && ch != '\t' && ch != '\r')
        {
            extra_characters = 1;
        }

        ch = getchar();
    }

    if (extra_characters == 1)
    {
        printf("Ошибка: после числа обнаружены лишние символы.\n");
        return 0;
    }

    if (is_valid_value(*x) == 0)
    {
        printf("Ошибка: значение должно быть конечным и неотрицательным.\n");
        return 0;
    }

    return 1;
}

/*
 * Считывает одно значение из файла или стандартного потока.
 * fp — открытый файл или поток stdin.
 * x — адрес переменной для сохранения значения.
 * return 1 — запись корректная;
 *       -1 — запись некорректная;
 *        0 — конец потока.
 */
int read_stream_value(FILE* fp, double* x)
{
    int result; /* Результат выполнения fscanf */
    int extra_characters = 0; /* Признак наличия лишних символов */
    char ch; /* Очередной считанный символ */

    result = fscanf(fp, " %lf", x);

    if (result == EOF)
    {
        return 0;
    }

    if (result != 1)
    {
        while (fscanf(fp, "%c", &ch) == 1 && ch != '\n')
        {
        }

        return -1;
    }

    while (fscanf(fp, "%c", &ch) == 1 && ch != '\n')
    {
        if (ch != ' ' && ch != '\t' && ch != '\r')
        {
            extra_characters = 1;
        }
    }

    if (extra_characters == 1 || is_valid_value(*x) == 0)
    {
        return -1;
    }

    return 1;
}

/*
 * Обновляет текущую и максимальную серии значений ниже Q0.
 * ctrl — результат проверки порога.
 * current — адрес текущей длины серии.
 * max — адрес максимальной длины серии.
 */
void update_streak(int ctrl, int* current, int* max)
{
    if (ctrl == 1)
    {
        (*current)++;

        if (*current > *max)
        {
            *max = *current;
        }
    }
    else
    {
        *current = 0;
    }
}

/*
 * Выводит результат одного измерения.
 * x — расход жидкости.
 * q — рассчитанное значение индикатора.
 * ctrl — результат проверки порога.
 * state — состояние процесса.
 */
void print_measurement(double x, double q, int ctrl, State state)
{
    printf("X = %.2lf мл/с -> Q = %.2lf | Ниже Q0: %s | Состояние: %s\n",
        x, q, ctrl ? "ДА" : "НЕТ", state_to_string(state));
}

/*
 * Выполняет ручной ввод показаний и расчёт индикатора Q.
 * q_values — массив для сохранения рассчитанных значений Q.
 * n — адрес количества сохранённых элементов.
 * return 1 при успешном завершении, иначе 0.
 */
int run_manual(double q_values[], int* n)
{
    int input_count; /* Количество показаний для ввода */
    int i; /* Счётчик введённых показаний */
    int ctrl; /* Результат проверки порога */

    int current_streak = 0; /* Текущая длина серии ниже Q0 */
    int max_streak = 0; /* Максимальная длина серии ниже Q0 */

    double q0; /* Установленный порог */
    double x; /* Текущее значение расхода */
    double q; /* Рассчитанное значение Q */

    State state; /* Состояние процесса */

    *n = 0;

    printf("Введите количество показаний (1-%d): ", MAX_N);

    if (scanf("%d", &input_count) != 1)
    {
        printf("Ошибка ввода количества значений!\n");
        clear_stdin_line();
        return 0;
    }

    clear_stdin_line();

    if (input_count < 1 || input_count > MAX_N)
    {
        printf("Количество значений должно быть от 1 до %d.\n", MAX_N);
        return 0;
    }

    printf("Введите порог Q0 (например, %.1f): ", DEFAULT_Q0);

    if (read_value(&q0) == 0 || q0 <= 0.0)
    {
        printf("Ошибка ввода порога Q0!\n");
        return 0;
    }

    printf("\nРасчёт и контроль:\n");

    for (i = 0; i < input_count; i++)
    {
        printf("Введите расход X[%d] (мл/с): ", i + 1);

        if (read_value(&x) == 0)
        {
            printf("Ошибка ввода данных на шаге %d!\n", i + 1);
            return 0;
        }

        q = calc_Q(x);
        ctrl = check_control(q, q0);
        state = get_state(q, q0);

        update_streak(ctrl, &current_streak, &max_streak);

        /* Запись рассчитанного значения Q в массив */
        if (*n < MAX_N)
        {
            q_values[*n] = q;
            (*n)++;
        }

        printf("Измерение %d: ", i + 1);
        print_measurement(x, q, ctrl, state);
    }

    printf("\nМаксимальная серия подряд ниже Q0: %d\n", max_streak);
    printf("Сохранено значений Q: %d\n", *n);

    return 1;
}

/*
 * Обрабатывает значения из открытого файла или стандартного потока.
 * fp — открытый файл или поток stdin.
 * source — название файла или потока.
 * q0 — установленный порог.
 * only_below — режим вывода (1 — только ниже Q0, 0 — все записи).
 * q_values — массив для сохранения значений Q.
 * n — адрес количества сохранённых элементов.
 */
void run_file_stream(FILE* fp, const char source[],
    double q0, int only_below, double q_values[], int* n)
{
    double x; /* Текущее считанное значение расхода */
    double q; /* Рассчитанное значение Q */

    int ctrl; /* Результат проверки порога */
    int status; /* Результат чтения записи */

    int current_streak = 0; /* Текущая длина серии ниже Q0 */
    int max_streak = 0; /* Максимальная длина серии ниже Q0 */

    int capacity_message = 0; /* Признак сообщения о заполнении массива */

    State state; /* Состояние процесса */

    *n = 0;

    printf("\nПотоковая обработка '%s' (Q0 = %.2lf):\n", source, q0);

    while ((status = read_stream_value(fp, &x)) != 0)
    {
        if (status == -1)
        {
            printf("Ошибка: некорректная запись в потоке '%s' (пропущена).\n",
                source);
            continue;
        }

        q = calc_Q(x);
        ctrl = check_control(q, q0);
        state = get_state(q, q0);

        update_streak(ctrl, &current_streak, &max_streak);

        /* Сохранение значения Q при наличии свободного места */
        if (*n < MAX_N)
        {
            q_values[*n] = q;
            (*n)++;
        }
        else if (capacity_message == 0)
        {
            printf("Массив заполнен. Последующие значения Q не сохраняются.\n");
            capacity_message = 1;
        }

        if (only_below == 0 || ctrl == 1)
        {
            print_measurement(x, q, ctrl, state);
        }
    }

    if (ferror(fp))
    {
        printf("Ошибка при чтении потока '%s'.\n", source);
    }

    if (*n == 0)
    {
        printf("Поток '%s' не содержит корректных записей.\n", source);
    }

    printf("\nМаксимальная серия подряд ниже Q0: %d\n", max_streak);
    printf("Сохранено значений Q: %d\n", *n);
}

/*
 * Открывает файл, запускает обработку и закрывает его.
 * filename — имя или путь к файлу.
 * q0 — установленный порог.
 * only_below — режим вывода.
 * q_values — массив для сохранения значений Q.
 * n — адрес количества сохранённых элементов.
 * return 1, если файл удалось обработать, иначе 0.
 */
int process_file(const char* filename, double q0, int only_below,
    double q_values[], int* n)
{
    FILE* fp; /* Указатель на открытый файл */

    *n = 0;

    fp = fopen(filename, "r");

    if (fp == NULL)
    {
        printf("\nОшибка: не удалось открыть файл '%s'.\n", filename);
        return 0;
    }

    run_file_stream(fp, filename, q0, only_below, q_values, n);

    fclose(fp);

    return 1;
}

/*
 * Вычисляет значение индикатора Q по расходу X.
 * X — расход жидкости.
 * return — рассчитанное значение Q.
 */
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

/*
 * Проверяет, находится ли значение Q ниже порога Q0.
 * Q_i — текущее значение индикатора.
 * Q0 — установленный порог.
 * return 1, если Q_i < Q0, иначе 0.
 */
int check_control(double Q_i, double Q0)
{
    return (Q_i < Q0) ? 1 : 0;
}

/*
 * Определяет состояние контролируемого процесса.
 * Q_i — текущее значение индикатора.
 * Q0 — установленный порог.
 * return — состояние процесса.
 */
State get_state(double Q_i, double Q0)
{
    if (Q_i < Q0 * 0.8)
    {
        return STATE_ALARM;
    }

    if (Q_i < Q0)
    {
        return STATE_WARNING;
    }

    return STATE_NORMAL;
}

/*
 * Преобразует состояние процесса в текстовую строку.
 * s — состояние контролируемого процесса.
 * return — строковое представление состояния.
 */
const char* state_to_string(State s)
{
    switch (s)
    {
    case STATE_ALARM:
        return "ТРЕВОГА";

    case STATE_WARNING:
        return "ПРЕДУПРЕЖДЕНИЕ";

    case STATE_NORMAL:
    default:
        return "НОРМА";
    }
}

/*
 * Вычисляет среднее арифметическое элементов массива.
 * data — массив значений Q.
 * n — количество элементов.
 * return — среднее значение или NAN, если массив пустой.
 */
double calc_mean(const double data[], int n)
{
    int i; /* Счётчик элементов массива */
    double sum = 0.0; /* Сумма элементов */

    if (n <= 0)
    {
        return NAN;
    }

    for (i = 0; i < n; i++)
    {
        sum += data[i];
    }

    return sum / n;
}

/*
 * Находит минимальное значение массива.
 * data — массив значений Q.
 * n — количество элементов.
 * return — минимальное значение или NAN, если массив пустой.
 */
double calc_min(const double data[], int n)
{
    int i; /* Счётчик элементов массива */
    double min; /* Минимальное значение */

    if (n <= 0)
    {
        return NAN;
    }

    min = data[0];

    for (i = 1; i < n; i++)
    {
        if (data[i] < min)
        {
            min = data[i];
        }
    }

    return min;
}

/*
 * Находит максимальное значение массива.
 * data — массив значений Q.
 * n — количество элементов.
 * return — максимальное значение или NAN, если массив пустой.
 */
double calc_max(const double data[], int n)
{
    int i; /* Счётчик элементов массива */
    double max; /* Максимальное значение */

    if (n <= 0)
    {
        return NAN;
    }

    max = data[0];

    for (i = 1; i < n; i++)
    {
        if (data[i] > max)
        {
            max = data[i];
        }
    }

    return max;
}

/*
 * Вычисляет размах последовательности.
 * data — массив значений Q.
 * n — количество элементов.
 * return — размах или NAN, если массив пустой.
 */
double calc_range(const double data[], int n)
{
    if (n <= 0)
    {
        return NAN;
    }

    return calc_max(data, n) - calc_min(data, n);
}

/*
 * Вычисляет дисперсию последовательности.
 * data — массив значений Q.
 * n — количество элементов.
 * return — дисперсия или NAN, если массив пустой.
 */
double calc_variance(const double data[], int n)
{
    int i; /* Счётчик элементов массива */
    double mean; /* Среднее арифметическое */
    double sum = 0.0; /* Сумма квадратов отклонений */

    if (n <= 0)
    {
        return NAN;
    }

    mean = calc_mean(data, n);

    for (i = 0; i < n; i++)
    {
        sum += (data[i] - mean) * (data[i] - mean);
    }

    return sum / n;
}

/*
 * Подсчитывает количество смен направления последовательности.
 * data — массив значений Q.
 * n — количество элементов.
 * return — количество смен направления или -1, если массив пустой.
 */
int count_direction_changes(const double data[], int n)
{
    int i; /* Счётчик элементов массива */
    int direction; /* Текущее направление изменения */
    int previous_direction = 0; /* Последнее ненулевое направление */
    int changes = 0; /* Количество смен направления */

    if (n <= 0)
    {
        return -1;
    }

    for (i = 1; i < n; i++)
    {
        if (data[i] > data[i - 1])
        {
            direction = 1;
        }
        else if (data[i] < data[i - 1])
        {
            direction = -1;
        }
        else
        {
            direction = 0;
        }

        if (direction != 0)
        {
            if (previous_direction != 0 &&
                direction != previous_direction)
            {
                changes++;
            }

            previous_direction = direction;
        }
    }

    return changes;
}

/*
 * Выводит статистические характеристики массива.
 * data — массив значений Q.
 * n — количество элементов.
 */
void print_statistics(const double data[], int n)
{
    if (n <= 0)
    {
        printf("\nНет данных для расчёта статистики.\n");
        return;
    }

    printf("\nСтатистика по значениям Q:\n");
    printf("Количество элементов: %d\n", n);
    printf("Среднее значение: %.2lf\n", calc_mean(data, n));
    printf("Минимальное значение: %.2lf\n", calc_min(data, n));
    printf("Максимальное значение: %.2lf\n", calc_max(data, n));
    printf("Размах: %.2lf\n", calc_range(data, n));
    printf("Дисперсия: %.2lf\n", calc_variance(data, n));
    printf("Количество смен направления: %d\n",
        count_direction_changes(data, n));
}
