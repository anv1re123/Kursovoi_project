
#include "monitoring.h"
#include <math.h>

/*
 * Очищает оставшиеся символы до конца строки стандартного потока ввода.
 */
void clear_stdin_line(void)
{
    int ch; /* Очередной считанный символ */

    while ((ch = getchar()) != '\n' && ch != EOF)
    {
    }
}

/*
 * Проверяет, является ли значение допустимым расходом.
 * value проверяемое значение
 * return 1, если значение конечное и неотрицательное, иначе 0
 */
int is_valid_value(double value)
{
    return isfinite(value) && value >= 0.0;
}

/*
 * Считывает и проверяет значение расхода из стандартного потока ввода.
 * x указатель на переменную для сохранения расхода
 * return 1, если данные введены правильно, иначе 0
 */
int read_value(double* x)
{
    int ch; /* Очередной считанный символ */
    int extra_characters = 0; /* Признак наличия лишних символов после числа */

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

    if (extra_characters)
    {
        printf("Ошибка: после числа обнаружены лишние символы.\n");
        return 0;
    }

    if (is_valid_value(*x)==0)
    {
        printf("Ошибка: значение должно быть конечным и неотрицательным.\n");
        return 0;
    }

    return 1;
}

/*
 * Считывает одно число из файла или стандартного потока ввода.
 * fp открытый файл или стандартный поток stdin
 * x указатель на переменную для сохранения расхода
 * return 1, если запись корректная;
 *        -1, если запись содержит ошибку;
 *         0, если достигнут конец потока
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
 * Обновляет текущую и максимальную серии значений ниже порога Q0.
 * ctrl результат проверки порога (1 - ниже Q0, 0 - не ниже Q0)
 * current указатель на переменную с текущей длиной серии
 * max указатель на переменную с максимальной длиной серии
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
 * Выводит результат одного измерения в едином формате.
 * x расход жидкости (мл/с)
 * q рассчитанное значение индикатора Q
 * ctrl признак нахождения значения ниже порога Q0
 * state текущее состояние контролируемого процесса
 */
void print_measurement(double x, double q, int ctrl, State state)
{
    printf("X = %.2lf мл/с -> Q = %.2lf | Ниже Q0: %s | Состояние: %s\n", x, q, ctrl ? "ДА" : "НЕТ", state_to_string(state));
}

/*
 * Выполняет ручной ввод показаний расхода и расчёт индикатора Q.
 * Дополнительно вычисляет статистические характеристики последовательности.
 * Данные обрабатываются последовательно без использования массивов.
 */
void run_manual(void)
{
    int n; /* Количество показаний расхода */
    int i; /* Счётчик обработанных показаний */
    int ctrl; /* Результат проверки значения Q относительно Q0 */

    int current_streak = 0; /* Текущая длина серии значений ниже Q0 */
    int max_streak = 0; /* Максимальная длина серии значений ниже Q0 */

    int count = 0; /* Количество обработанных значений для статистики */
    int direction = 0; /* Текущее направление изменения последовательности */
    int previous_direction = 0; /* Предыдущее ненулевое направление */
    int changes = 0; /* Количество смен направления */

    double q0; /* Установленный пороговый уровень индикатора */
    double x; /* Текущее введённое значение расхода */
    double q; /* Рассчитанное значение индикатора Q */

    double mean = 0.0; /* Среднее значение */
    double m2 = 0.0; /* Сумма квадратов отклонений от среднего */
    double min = 0.0; /* Минимальное значение последовательности */
    double max = 0.0; /* Максимальное значение последовательности */
    double previous_x = 0.0; /* Предыдущее значение расхода */
    double delta; /* Разность текущего значения и среднего */
    double delta2; /* Вспомогательная разность для расчёта дисперсии */

    State state; /* Состояние контролируемого процесса */

    printf("Введите количество тестовых значений (1-%d): ", MAX_N);

    if (scanf("%d", &n) != 1)
    {
        printf("Ошибка ввода количества значений!\n");
        clear_stdin_line();
        return;
    }

    clear_stdin_line();

    if (n < 1 || n > MAX_N)
    {
        printf("Ошибка: количество значений должно быть от 1 до %d.\n", MAX_N);
        return;
    }

    printf("Введите порог Q0 (например, %.1f): ", DEFAULT_Q0);

    if (read_value(&q0) == 0)
    {
        printf("Ошибка ввода порога Q0!\n");
        return;
    }

    if (q0 <= 0.0)
    {
        printf("Ошибка: порог Q0 должен быть больше нуля.\n");
        return;
    }

    printf("\nПотоковый расчёт и контроль:\n");

    for (i = 0; i < n; i++)
    {
        printf("Введите расход X[%d] (мл/с): ", i + 1);

        if (read_value(&x) == 0)
        {
            printf("Ошибка ввода данных на шаге %d!\n", i + 1);
            return;
        }

        q = calc_Q(x);
        ctrl = check_control(q, q0);
        state = get_state(q, q0);

        update_streak(ctrl, &current_streak, &max_streak);

        /* Расчёт статистики */
        count++;

        if (count == 1)
        {
            min = x;
            max = x;
            mean = x;
        }
        else
        {
            if (x < min)
            {
                min = x;
            }

            if (x > max)
            {
                max = x;
            }

            delta = x - mean;
            mean = mean + delta / count;
            delta2 = x - mean;
            m2 = m2 + delta * delta2;

            /* Определение направления изменения последовательности */
            if (x > previous_x)
            {
                direction = 1;
            }
            else if (x < previous_x)
            {
                direction = -1;
            }
            else
            {
                direction = 0;
            }

            if (direction != 0)
            {
                if (previous_direction != 0 && direction != previous_direction)
                {
                    changes++;
                }

                previous_direction = direction;
            }
        }

        previous_x = x;

        printf("Измерение %d: ", i + 1);
        print_measurement(x, q, ctrl, state);
    }

    printf("\nМаксимальная серия подряд ниже Q0: %d\n", max_streak);

    print_statistics(count, mean, min, max, m2, changes);
}


/*
 * Выводит статистические характеристики последовательности.
 * count количество обработанных значений
 * mean среднее значение
 * min минимальное значение
 * max максимальное значение
 * m2 сумма квадратов отклонений от среднего
 * changes количество смен направления
 */
void print_statistics(int count, double mean, double min,
    double max, double m2, int changes)
{
    if (count == 0)
    {
        printf("\nНет данных для расчёта статистики.\n");
        return;
    }

    printf("\nСтатистика:\n");
    printf("Среднее значение: %.2lf\n", mean);
    printf("Размах: %.2lf\n", max - min);
    printf("Дисперсия: %.2lf\n", m2 / count);
    printf("Количество смен направления: %d\n", changes);
}


/*
 * Обрабатывает показания расхода из открытого файла или стандартного потока.
 * fp открытый файл или стандартный поток stdin
 * source название файла или потока
 * q0 установленный пороговый уровень индикатора
 * only_below режим вывода (1 - только ниже Q0, 0 - все записи)
 * Дополнительно вычисляет статистические характеристики последовательности.
 * Поток внутри функции не закрывается.
 */
void run_file_stream(FILE* fp, const char source[], double q0, int only_below)
{
    double x; /* Текущее считанное значение расхода */
    double q; /* Рассчитанное значение индикатора Q */

    double mean = 0.0; /* Среднее значение */
    double m2 = 0.0; /* Сумма квадратов отклонений от среднего */
    double min = 0.0; /* Минимальное значение */
    double max = 0.0; /* Максимальное значение */
    double previous_x = 0.0; /* Предыдущее значение расхода */
    double delta; /* Разность текущего значения и среднего */
    double delta2; /* Вспомогательная разность для расчёта дисперсии */

    int ctrl; /* Результат проверки значения Q относительно Q0 */
    int status; /* Результат чтения очередной записи */
    int processed = 0; /* Количество успешно обработанных показаний */

    int current_streak = 0; /* Текущая длина серии значений ниже Q0 */
    int max_streak = 0; /* Максимальная длина серии значений ниже Q0 */

    int direction = 0; /* Текущее направление изменения последовательности */
    int previous_direction = 0; /* Предыдущее ненулевое направление */
    int changes = 0; /* Количество смен направления */

    State state; /* Состояние контролируемого процесса */

    printf("\nПотоковая обработка '%s' (Q0 = %.2lf):\n", source, q0);

    while ((status = read_stream_value(fp, &x)) != 0)
    {
        if (status == -1)
        {
            printf("Ошибка: некорректная запись в потоке '%s' (пропущена).\n",
                source);
            continue;
        }

        processed++;

        q = calc_Q(x);
        ctrl = check_control(q, q0);
        state = get_state(q, q0);

        update_streak(ctrl, &current_streak, &max_streak);

        /* Расчёт статистики */
        if (processed == 1)
        {
            min = x;
            max = x;
            mean = x;
        }
        else
        {
            if (x < min)
            {
                min = x;
            }

            if (x > max)
            {
                max = x;
            }

            delta = x - mean;
            mean = mean + delta / processed;
            delta2 = x - mean;
            m2 = m2 + delta * delta2;

            /* Определение направления изменения последовательности */
            if (x > previous_x)
            {
                direction = 1;
            }
            else if (x < previous_x)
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

        previous_x = x;

        if (only_below == 0 || ctrl == 1)
        {
            print_measurement(x, q, ctrl, state);
        }
    }

    if (ferror(fp))
    {
        printf("Ошибка при чтении потока '%s'.\n", source);
    }

    if (processed == 0)
    {
        printf("Поток '%s' не содержит корректных записей.\n", source);
    }

    printf("\nМаксимальная серия подряд ниже Q0: %d\n", max_streak);

    print_statistics(processed, mean, min, max, m2, changes);

}

/*
 * Открывает файл, запускает обработку показаний и закрывает файл.
 * filename имя или путь к файлу
 * q0 установленный пороговый уровень индикатора
 * only_below режим вывода (1 - только ниже Q0, 0 - все записи)
 */
void process_file(const char* filename, double q0, int only_below)
{
    FILE* fp = fopen(filename, "r"); /* Указатель на открытый файл */

    if (fp == NULL)
    {
        printf("\nОшибка: не удалось открыть файл '%s'.\n", filename);
        return;
    }

    run_file_stream(fp, filename, q0, only_below);

    fclose(fp);
}

/*
 * Вычисляет индикатор процесса Q по показанию расхода X.
 * X расход жидкости (мл/с), X >= 0
 * return рассчитанное значение индикатора Q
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
 * Проверяет, находится ли значение Q ниже установленного порога Q0.
 * Q_i текущее значение индикатора
 * Q0 установленный порог
 * return 1, если Q_i < Q0, иначе 0
 */
int check_control(double Q_i, double Q0)
{
    return (Q_i < Q0) ? 1 : 0;
}

/*
 * Определяет состояние контролируемого процесса по значению Q.
 * Q_i текущее значение индикатора
 * Q0 установленный порог
 * return состояние процесса (STATE_ALARM, STATE_WARNING или STATE_NORMAL)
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
 * Преобразует значение перечисления State в читаемую строку.
 * s состояние контролируемого процесса
 * return строковое представление состояния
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
