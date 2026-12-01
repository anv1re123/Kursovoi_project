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

int read_data(int* n, double x[], double* q0);
double calc_Q(double X);
int check_control(double Q_i, double Q0);
const char* get_state(double Q_i, double Q0);

int main(void)
{
    setlocale(LC_ALL, "RUS");

    int n; // значения пользователь вводит 
    int i; // счетчик 
    int status; // корректно или нет в calc_q(1-успех 0-нет)
    int ctrl; // проверка порога(1- ниже 0 -нет)

    double q0; // порог контроля
    double x[MAX_N]; //массив входных значений расхода
    double q[MAX_N]; //массив вычисленных значений Q

    const char* state;

    printf("КТ2: Расчёт показателя Q и базовый контроль (Вариант 23)\n");
    printf("Линия розлива — мониторинг расхода жидкости\n\n");

    if (read_data(&n, x, &q0) == 0)
    {
        printf("Ошибка ввода данных!\n");
        return 1;
    }

    printf("\nРезультаты расчёта и контроля:\n");

    for (i = 0; i < n; i++) // 
    {
        q[i] = calc_Q(x[i]);
        ctrl = check_control(q[i], q0);
        state = get_state(q[i], q0);

        printf("\nИзмерение %d:\n", i + 1);
        printf("Расход X: %.2lf мл/с\n", x[i]);
        printf("Значение Q: %.2lf\n", q[i]);
        if (ctrl == 1) {
            printf("Значение ниже порога Q0 (%.2lf)\n", q0);
        }
        else {
            printf("Значение выше порога Q0 (%.2lf)\n", q0);
        }
        printf("Состояние: %s\n", state);
    }

    return 0;
}

int read_data(int* n, double x[], double* q0)
{
    int i;

    printf("Введите количество тестовых значений (1-%d): ", MAX_N);
    if (scanf("%d", n) != 1 ||  *n < 1 || *n > MAX_N){ // проверка на кол-во введенных значений и на их значение
        return 0;
    }
  
    printf("Введите порог Q0 (например, %.1f): ", DEFAULT_Q0); // проверка на то что порог это число а не что-то другое
    if (scanf("%lf", q0) != 1)
    {
        return 0;
    }

    for (i = 0; i < *n; i++){ // проверяется столько раз сколько ввели 
        printf("Введите расход X[%d] (мл/с): ", i + 1);
        if (scanf("%lf", &x[i]) != 1) // если расход это не число 
        {
            return 0;
        }
        if (x[i] < 0.0) // если расход отрицательный 
        {
            return 0;
        }
    }
    return 1;
}

double calc_Q(double X){ // проверка на то что введенный расход действительно находится внутри промежутка( между макс и мин порогами)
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

int check_control(double Q_i, double Q0){ // 
    if (Q_i < Q0)
    {
        return 1;
    }
    else
    {
        return 0;
    }
}

const char* get_state(double Q_i, double Q0){
    if (Q_i < Q0 * 0.8) // если отклонение больше 80 проц
    {
        return "ТРЕВОГА";
    }
    if (Q_i < Q0) // если отклонение меньше порога 
    {
        return "ПРЕДУПРЕЖДЕНИЕ";
    }
    return "НОРМА";
}