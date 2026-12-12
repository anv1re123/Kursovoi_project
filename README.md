# Мониторинг: Линия розлива — расход жидкости

> Курсовой проект по дисциплине «Основы программирования и алгоритмизации». Вариант 23.

## Постановка задач
Датчик технологической линии розлива работает непрерывно и формирует последовательность показаний расхода жидкости:
- $X(1), X(2), \dots, X(n)$

Для оценки текущего состояния технологического процесса каждое измерение $X(i)$ преобразуется в индикатор технологического процесса $Q(i)$ с помощью индивидуальной кусочной функции:
- $Q(i) = f(X(i))$

В процессе обработки показаний выполняется оперативный контроль по заданному пороговому уровню $Q_0$ (контроль отклонений / серия значений ниже $Q_0$) и определяется состояние процесса.

Для подтверждения корректности реализации алгоритма преобразования показаний выполняется проверка на основе контрольных и граничных примеров с ручным расчётом.

## Описание входных данных
В качестве входного параметра используется показание датчика расхода жидкости на линии розлива.

| Параметр | Значение |
|:-----|:-----------:|
| Название | Расход жидкости |
| Обозначение | $X$ |
| Единица измерения | мл/с |
| Ограничение области значений | $X \ge 0$ |
| Порог контроля | $Q_0$ (задаётся пользователем, например `100.0`) |

Отрицательные значения расхода физически недопустимы для датчика расхода жидкости ($X < 0$), поэтому при поступлении такого значения программа фиксирует ошибку ввода.

## Математическая модель
Преобразование показания выполняется по индивидуальной кусочной функции при условии $X \ge 0$:

$$Q(X) = \begin{cases} 1.5 \cdot X + 5.0, & \text{при } 0 \le X < 50 \\ 
   X + 30.0, & \text{при } 50 \le X < 100 \\ 
   0.6 \cdot X + 70.0, & \text{при } X \ge 100 \end{cases}$$

Правило базового контроля: проверка того, находится ли рассчитанное значение $Q$ ниже заданного порога $Q_0$ ($Q < Q_0$).

## Ручная проверка математической модели

Для проверки правильности заданной функции выполним расчёты для значений $X$, принадлежащих разным участкам определения и границам:

**Пример 1: $X = 3.00$** (первый участок, $0 \le X < 50$)
$$Q(3.00) = 1.5 \cdot 3.00 + 5.0 = 4.50 + 5.0 = \boxed{9.50}$$

**Пример 2: $X = 50.00$** (граница перехода ко второму участку, $50 \le X < 100$)
$$Q(50.00) = 50.00 + 30.0 = \boxed{80.00}$$

**Пример 3: $X = 120.00$** (третий участок, $X \ge 100$)
$$Q(120.00) = 0.6 \cdot 120.00 + 70.0 = 72.00 + 70.0 = \boxed{142.00}$$

Полученные результаты подтверждают корректность вычислений на всех интервалах определения функции.

## Цепочка преобразования данных
Полная цепочка обработки данных в программе:
$X \rightarrow \text{read data()} \rightarrow \text{calc Q(X)} \rightarrow Q \rightarrow \text{check control()} \rightarrow \text{getstate()} \rightarrow \text{STATE}$


# КТ1: Модель и каркас программы

### Алгоритм
1. Начало.
2. Вывод краткого приветствия и назначения программы в функции `main`.
3. Функция `calc_Q(double X)` для вычисления индикатора по формуле варианта:
   - если $X < 50.0$, возвращает `1.5 * X + 5.0`;
   - если $50.0 \le X < 100.0$, возвращает `X + 30.0`;
   - иначе ($X \ge 100.0$), возвращает `0.6 * X + 70.0`.
4. Считывание входного значения $X$ и проверка корректности ввода (`scanf("%lf", &X) == 1` и $X \ge 0.0$):
   - если данные корректны — вызов `calc_Q(X)` и вывод результата;
   - если нет — вывод сообщения об ошибке.
5. Конец.

### Блок-схема


### Реализация программы (КТ1)
Программа написана на языке **C**.

```c
#include <stdio.h>
#include <locale.h>

#define COEFF_A 1.5
#define COEFF_B 5.0
#define COEFF_C 30.0
#define COEFF_D 0.6
#define COEFF_E 70.0

#define LIMIT_LOW 50.0
#define LIMIT_MAX 100.0

double calc_Q(double X);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    printf("Линия розлива — мониторинг расхода жидкости (Вариант 23)\n");
    printf("Программа вычисляет индикатор Q по входному расходу X (>= 0).\n\n");

    double X;
    printf("Введите значение расхода X (>= 0): ");
    if (scanf("%lf", &X) != 1 || X < 0.0)
    {
        printf("Ошибка ввода!!!\n");
        return 1;
    }

    printf("Вывод Q: %.2lf\n", calc_Q(X));
    return 0;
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
```
# КТ2: Расчёт показателя Q и базовый контроль 

## Входные данные и ограничения
- **$X$** — расход жидкости на линии розлива (мл/с), вещественное число (`double`).
- **Ограничение области определения:** $X \ge 0$ (при $X < 0$ программа фиксирует ошибку ввода).
- **$Q_0$** — пороговое значение индикатора (задаётся пользователем при запуске, ориентир по умолчанию — `100.0`).

## Правило контроля

- **Базовый контроль (`check_control`):** проверяет условие $Q < Q_0$ (`1` — значение ниже порога, `0` — не ниже порога).
- **Состояния процесса (`get_state`):**
  - `ТРЕВОГА` — если $Q < 0.8 \cdot Q_0$;
  - `ПРЕДУПРЕЖДЕНИЕ` — если $0.8 \cdot Q_0 \le Q < Q_0$;
  - `НОРМА` — если $Q \ge Q_0$.

## Ручная проверка и тестовые случаи (при $Q_0 = 100.0$)

| Случай | $X$ | Формула | Ручной расчёт $Q$ | Контроль ($Q < Q_0$) | Состояние |
|:--|:--:|:--|:--:|:--:|:--|
| Обычное значение (1-я ветвь) | `3.00` | $1.5 \cdot 3.00 + 5.0$ | `9.50` | `ДА` | `ТРЕВОГА` |
| Граница перехода (2-я ветвь) | `50.00` | $50.00 + 30.0$ | `80.00` | `ДА` | `ПРЕДУПРЕЖДЕНИЕ` |
| Граница перехода (3-я ветвь) | `100.00` | $0.6 \cdot 100.00 + 70.0$ | `130.00` | `НЕТ` | `НОРМА` |
| Значение выше порога | `120.00` | $0.6 \cdot 120.00 + 70.0$ | `142.00` | `НЕТ` | `НОРМА` |
| Нарушение ограничения ($X < 0$) | `-5.00` | — | не вычисляется | — | Ошибка ввода |

## Реализация программы

```c
#include <stdio.h>
#include <locale.h>

#define MAX_N 100

#define COEFF_A 1.5
#define COEFF_B 5.0
#define COEFF_C 30.0
#define COEFF_D 0.6
#define COEFF_E 70.0

#define LIMIT_LOW 50.0
#define LIMIT_MAX 100.0
#define DEFAULT_Q0 100.0

int read_data(int *n, double x[], double *q0);
double calc_Q(double X);
int check_control(double Q_i, double Q0);
const char *get_state(double Q_i, double Q0);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    int n;
    int i;
    int ctrl;

    double q0;
    double x[MAX_N];
    double q[MAX_N];

    const char *state;

    printf("КТ2: Расчёт показателя Q и базовый контроль (Вариант 23)\n");
    printf("Линия розлива — мониторинг расхода жидкости\n\n");

    if (read_data(&n, x, &q0) == 0)
    {
        printf("Ошибка ввода данных!\n");
        return 1;
    }

    printf("\nРезультаты расчёта и контроля:\n");

    for (i = 0; i < n; i++)
    {
        q[i] = calc_Q(x[i]);
        ctrl = check_control(q[i], q0);
        state = get_state(q[i], q0);

        printf("\nИзмерение %d:\n", i + 1);
        printf("Расход X: %.2lf мл/с\n", x[i]);
        printf("Значение Q: %.2lf\n", q[i]);
        if (ctrl == 1)
        {
            printf("Значение ниже порога Q0 (%.2lf): ДА\n", q0);
        }
        else
        {
            printf("Значение ниже порога Q0 (%.2lf): НЕТ\n", q0);
        }
        printf("Состояние: %s\n", state);
    }

    return 0;
}

int read_data(int *n, double x[], double *q0)
{
    int i;

    printf("Введите количество тестовых значений (1-%d): ", MAX_N);
    if (scanf("%d", n) != 1 || *n < 1 || *n > MAX_N)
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
        if (scanf("%lf", &x[i]) != 1 || x[i] < 0.0)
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

const char *get_state(double Q_i, double Q0)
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
```
# КТ3: Чтение файла, потоковая обработка и интерфейс

## Описание задачи
Модуль мониторинга линии розлива по показаниям расхода жидкости $X$ (мл/с) с переходом от ручного ввода к потоковой обработке записей из текстового файла и интерактивным меню управления.

## Реализованные возможности
* **Интерактивное меню (`do ... while` + `switch`)**:
  * `1` — ручной ввод данных и расчёт по каждому измерению;
  * `2` — чтение из файла и вывод всех корректных записей;
  * `3` — чтение из файла и вывод только записей с $Q < Q_0$;
  * `4` — выбор файла (по умолчанию `data.txt` или свой) и настройка порога $Q_0$;
  * `0` — выход из программы.
* **Построчное чтение и потоковая обработка (`read_line` + `run_file_stream`)**:
  * каждая строка читается через `fgets` с удалением переноса строки `\n`;
  * для каждой записи последовательно выполняется: чтение $X \rightarrow$ вычисление $Q \rightarrow$ проверка порога $\rightarrow$ определение и вывод состояния $\rightarrow$ переход к следующей строке.
* **Обработка ошибок и граничных случаев**:
  * невозможность открыть файл (`fopen` вернул `NULL`);
  * некорректная строка или лишние символы после числа (`sscanf(line, " %lf %c", &x, &extra) != 1`);
  * отрицательное значение расхода $X < 0.0$;
  * корректное завершение при достижении конца файла (EOF).
## Формат входного файла (`data.txt`)
Каждое значение расхода $X$ записывается с новой строки:

```text
3.0
50.0
120.0
-4.5
abc
100.0
```

## Реализация программы

```c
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
```
```text
Имя: Коноваленко Ярослав
Вариант: А23
Группа: бИЦТ-261
Подгруппа: 1
```
