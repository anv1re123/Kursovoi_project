#include "monitoring.h"

/**
 * Выполняет ручной ввод данных и полный расчёт.
 */
void run_manual(void)
{
    int n;                       // Количество измерений
    int i;                       // Счётчик цикла
    int ctrl;                    // Результат проверки значения Q относительно Q0
    int current_streak = 0;      // Текущая серия значений ниже порога
    int max_streak = 0;          // Максимальная серия таких значений
    double q0;                   // Установленный пользователем порог
    double x[MAX_N];             // Массив исходных значений расхода
    double q[MAX_N];             // Массив рассчитанных значений индикатора
    const char* state;           // Название состояния процесса

    printf("Введите количество тестовых значений (1-%d): ", MAX_N);
    if (scanf("%d", &n) != 1)
    {
        printf("Ошибка ввода количества значений!\n");
        return;
    }
    if (n < 1 || n > MAX_N)
    {
        printf("Ошибка: количество значений должно быть от 1 до %d.\n", MAX_N);
        return;
    }

    printf("Введите порог Q0 (например, %.1f): ", DEFAULT_Q0);
    if (scanf("%lf", &q0) != 1)
    {
        printf("Ошибка ввода порога Q0!\n");
        return;
    }

    if (read_data(x, n) == 0)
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
            printf("Значение выше или равно порогу Q0 (%.2lf)\n", q0);
        }
        printf("Состояние: %s\n", state);
    }

    printf("\nМаксимальная серия подряд ниже Q0: %d\n", max_streak);
}

/**
 * Считывает показания расхода жидкости в массив.
 * x массив для сохранения показаний расхода
 * n количество показаний
 * return 1, если данные введены правильно, иначе 0
 */
int read_data(double x[], int n)
{
    int i;
    for (i = 0; i < n; i++)
    {
        printf("Введите расход X[%d] (мл/с): ", i + 1);
        if (scanf("%lf", &x[i]) != 1)
        {
            return 0;
        }
        if (x[i] < 0.0)
        {
            printf("Ошибка: расход не может быть отрицательным.\n");
            return 0;
        }
    }
    return 1;
}

/**
 * Обрабатывает данные из открытого потока.
 * fp открытый файл или стандартный поток stdin
 * source название файла или потока
 * q0 установленный порог
 * only_below 1 - только ниже Q0, 0 - все записи
 */
void run_file_stream(FILE* fp, const char source[], double q0, int only_below)
{
    char line[MAX_LINE_LEN];       // Хранит текущую прочитанную строку
    char extra;                    // Проверяет наличие лишних символов после числа
    double x;                      // Расход из текущей строки
    double q;                      // Рассчитанное значение индикатора
    int ctrl;                      // Результат проверки порога
    int processed = 0;             // Количество корректных записей
    int current_streak = 0;        // Текущая серия значений ниже порога
    int max_streak = 0;            // Максимальная серия значений ниже порога
    int i;

    printf("\nПотоковая обработка '%s' (Q0 = %.2lf):\n", source, q0);
    while (fgets(line, MAX_LINE_LEN, fp) != NULL)
    {
        /* Удаление символа перехода на новую строку. */
        for (i = 0; line[i] != '\0'; i++)
        {
            if (line[i] == '\n' || line[i] == '\r')
            {
                line[i] = '\0';
                break;
            }
        }

        /* Проверка правильности записи. */
        if (sscanf(line, " %lf %c", &x, &extra) != 1)
        {
            printf("Ошибка: некорректная строка '%s' (пропущено).\n", line);
            continue;
        }

        /* Проверка расхода. */
        if (x < 0.0)
        {
            printf("Ошибка: расход X = %.2lf < 0 (пропущено).\n", x);
            continue;
        }

        processed++;
        q = calc_Q(x);
        ctrl = check_control(q, q0);
        const char* state = get_state(q, q0);

        /* Подсчёт максимальной серии значений ниже Q0. */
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

        /* Вывод всех записей или только значений ниже Q0. */
        if (only_below == 0 || ctrl == 1)
        {
            if (ctrl == 1)
            {
                printf("X = %.2lf мл/с -> Q = %.2lf | Ниже Q0: ДА | Состояние: %s\n",
                    x, q, state);
            }
            else
            {
                printf("X = %.2lf мл/с -> Q = %.2lf | Ниже Q0: НЕТ | Состояние: %s\n",
                    x, q, state);
            }
        }
    }

    if (processed == 0)
    {
        printf("Поток '%s' не содержит корректных записей.\n", source);
    }
    printf("Максимальная серия подряд ниже Q0: %d\n", max_streak);
    printf("Конец обработки.\n");
}

/**
 * Вычисляет индикатор процесса Q по показанию расхода X.
 * X расход жидкости (мл/с), X >= 0
 * return значение индикатора Q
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

/**
 * Проверяет, находится ли значение Q ниже порога Q0.
 * Q_i текущее значение индикатора
 * Q0 установленный порог
 * return 1, если Q_i < Q0, иначе 0
 */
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

/**
 * Определяет состояние процесса по значению Q.
 * Q_i текущее значение индикатора
 * Q0 установленный порог
 * return название состояния процесса
 */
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