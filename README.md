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

## Блок-схемы
### Функция $calc_q$:

<img width="480" height="782" alt="{CE539B40-6067-412C-8F7F-1D9EE7A5AA7B}" src="https://github.com/user-attachments/assets/38ab6288-15e3-4e36-98d0-b4b419ffb18c" />

(Ссылка)[https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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]


```text
3.0
50.0
120.0
-4.5
abc
100.0
```


```
```text
Имя: Коноваленко Ярослав
Вариант: А23
Группа: бИЦТ-261
Подгруппа: 1
```
