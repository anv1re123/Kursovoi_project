# Мониторинг: Линия розлива — расход жидкости

Курсовой проект по дисциплине **«Основы программирования и алгоритмизации»**. **Вариант А23.**

**Выполнил:** Коноваленко Ярослав  
**Группа:** бИЦТ-261  
**Подгруппа:** 1

---

## Постановка задачи

Датчик технологической линии розлива работает непрерывно и формирует последовательность показаний расхода жидкости:

$$X(1), X(2), \dots, X(n)$$

Для оценки текущего состояния технологического процесса каждое измерение $X(i)$ преобразуется в индикатор технологического процесса $Q(i)$ с помощью индивидуальной кусочной функции:

$$Q(i) = f(X(i))$$

В процессе обработки показаний выполняется оперативный контроль по заданному пороговому уровню $Q_0$. Программа проверяет отклонения показателя от порога, определяет состояние процесса и подсчитывает максимальную серию последовательных значений ниже $Q_0$.

Для подтверждения корректности реализации алгоритма преобразования показаний выполняется проверка на основе контрольных и граничных примеров с ручным расчётом.

---

## Описание входных данных

В качестве входного параметра используется показание датчика расхода жидкости на линии розлива.

| Параметр | Значение |
| :--- | :---: |
| Название | Расход жидкости |
| Обозначение | $X$ |
| Единица измерения | мл/с |
| Ограничение области значений | $X \geq 0$ (конечное значение) |
| Порог контроля | $Q_0$ |

Отрицательные значения расхода и неконечные значения (`NaN`, `inf`) физически недопустимы для датчика расхода жидкости. При поступлении таких значений программа фиксирует ошибку.

Пороговое значение $Q_0$ задаётся пользователем (`Q_0 > 0.0`). Значение по умолчанию — `100.0`.

---

## Математическая модель

Преобразование показания выполняется по индивидуальной кусочной функции при условии $X \geq 0$:

$$
Q(X) = 
\begin{cases} 1.5 \cdot X + 5.0, & 0 \leq X < 50, \\ 
X + 30.0, & 50 \leq X < 100, \\ 
0.6 \cdot X + 70.0, & X \geq 100. \end{cases}
$$

**Правило базового контроля:** проверка того, находится ли рассчитанное значение $Q$ ниже заданного порога $Q_0$:

$$Q < Q_0$$

Если условие выполняется, значение считается находящимся ниже порога.

---

## Ручная проверка математической модели

Для проверки правильности заданной функции выполним расчёты для значений $X$, принадлежащих разным участкам определения и границам:

- **Пример 1: $X = 3.00$** (первый участок, $0 \leq X < 50$):

  $$Q(3.00) = 1.5 \cdot 3.00 + 5.0 = 4.50 + 5.0 = \boxed{9.50}$$

- **Пример 2: $X = 50.00$** (граница перехода ко второму участку, $50 \leq X < 100$):

  $$Q(50.00) = 50.00 + 30.0 = \boxed{80.00}$$

- **Пример 3: $X = 120.00$** (третий участок, $X \geq 100$):

  $$Q(120.00) = 0.6 \cdot 120.00 + 70.0 = 72.00 + 70.0 = \boxed{142.00}$$

Полученные результаты подтверждают корректность вычислений на всех интервалах определения функции.

---

## Цепочка преобразования данных

Полная цепочка обработки данных в программе:

```math
$$X \rightarrow \mathrm{read\_value}() / \mathrm{read\_stream\_value}() \rightarrow \mathrm{calc\_Q}() \rightarrow Q \rightarrow \mathrm{check\_control}() \rightarrow \mathrm{get\_state}() \rightarrow \mathrm{STATE}$$
```

При потоковой обработке файла или `stdin` данные считываются с помощью `fscanf()` в функции `read_stream_value()`, проверяются на допустимость значения и отсутствие лишних символов на строке, после чего передаются на обработку.

---

## КТ1: Модель и каркас программы

### Алгоритм

1. Начало.
2. Вывод краткого приветствия и назначения программы в функции `main()`.
3. Вызов функции `calc_Q(double X)` для вычисления индикатора по формуле варианта:
   - если $0 \leq X < 50.0$, возвращается `1.5 * X + 5.0`;
   - если $50.0 \leq X < 100.0$, возвращается `X + 30.0`;
   - иначе ($X \geq 100.0$) возвращается `0.6 * X + 70.0`.
4. Считывание входного значения $X$ и проверка корректности ввода (`X >= 0.0` и конечность значения):
   - если данные корректны — вызов `calc_Q(X)` и вывод результата;
   - если нет — вывод сообщения об ошибке.
5. Конец.

---

## КТ2: Расчёт показателя Q и базовый контроль

### Входные данные и ограничения

- **$X$** — расход жидкости на линии розлива (мл/с), вещественное число типа `double`.
- **Ограничение области определения:** $X \geq 0$ и конечное значение. При $X < 0$ или неконечном значении программа фиксирует ошибку ввода.
- **$Q_0$** — пороговое значение индикатора, задаваемое пользователем (`Q_0 > 0.0`). Значение по умолчанию — `100.0`.

### Правило контроля

**Базовый контроль (`check_control`):** проверяет условие $Q < Q_0$:
- `1` — значение ниже порога;
- `0` — значение выше или равно порогу.

**Определение состояния процесса (`get_state`):** определяется по трём условиям (возвращает значение `State` и переводится в текст через `state_to_string`):
- **ТРЕВОГА** — если $Q < 0.8 \cdot Q_0$;
- **ПРЕДУПРЕЖДЕНИЕ** — если $0.8 \cdot Q_0 \leq Q < Q_0$;
- **НОРМА** — если $Q \geq Q_0$.

### Ручная проверка и тестовые случаи

Для проверки используется порог $Q_0 = 100.0$:

| Случай | $X$ | Формула | Ручной расчёт $Q$ | Контроль ($Q < Q_0$) | Состояние |
| :--- | :---: | :--- | :---: | :---: | :--- |
| Обычное значение (1-я ветвь) | `3.00` | $1.5 \cdot 3.00 + 5.0$ | `9.50` | ДА | ТРЕВОГА |
| Граница перехода (2-я ветвь) | `50.00` | $50.00 + 30.0$ | `80.00` | ДА | ПРЕДУПРЕЖДЕНИЕ |
| Граница перехода (3-я ветвь) | `100.00` | $0.6 \cdot 100.00 + 70.0$ | `130.00` | НЕТ | НОРМА |
| Значение выше порога | `120.00` | $0.6 \cdot 120.00 + 70.0$ | `142.00` | НЕТ | НОРМА |
| Нарушение ограничения ($X < 0$) | `-5.00` | — | Не вычисляется | — | Ошибка ввода |

---

## КТ3: Чтение файла, потоковая обработка и интерфейс

Модуль мониторинга линии розлива по показаниям расхода жидкости $X$ (мл/с) с переходом от ручного ввода к потоковой обработке записей из текстового файла и интерактивным меню управления.

### 1. Интерактивное меню (`do ... while` + `switch`)

- `1` — ручной ввод данных и полный расчёт по каждому измерению;
- `2` — чтение из файла и вывод всех корректных записей;
- `3` — чтение из файла и вывод только записей с $Q < Q_0$;
- `4` — чтение данных из стандартного потока ввода (`stdin`);
- `5` — выбор файла (по умолчанию `data.txt` или указание собственного) и настройка порога $Q_0$;
- `0` — выход из программы.

### 2. Ручной ввод данных (`run_manual`)

- запрашивает количество измерений;
- проверяет допустимый диапазон (`1...MAX_N`);
- запрашивает пороговое значение $Q_0$ через `read_value` и проверяет $Q_0 > 0.0$;
- считывает показания расхода последовательно через `read_value` без использования массивов;
- вычисляет значение $Q$ для каждого измерения;
- выполняет проверку порога и определяет состояние процесса;
- выводит результаты обработки через `print_measurement` и подсчитывает максимальную серию последовательных значений ниже $Q_0$ через `update_streak`.

### 3. Потоковое чтение и обработка (`read_stream_value` + `run_file_stream`)

- чтение из файла или `stdin` выполняется потоково через `fscanf()` в функции `read_stream_value`;
- проверяется отсутствие лишних непробельных символов на текущей строке до `\n` и допустимость значения через `is_valid_value`;
- некорректные записи и отрицательные/неконечные значения расхода пропускаются с выводом сообщения об ошибке;
- для каждой корректной записи последовательно выполняется: считывание $X \rightarrow$ вычисление $Q \rightarrow$ проверка порога $\rightarrow$ определение состояния $\rightarrow$ обновление серий $\rightarrow$ вывод результата;
- подсчитывается максимальная серия последовательных значений ниже $Q_0$.

### 4. Подсчёт максимальной серии значений ниже порога

- `current_streak` — текущая серия последовательных значений ниже $Q_0$;
- `max_streak` — максимальная обнаруженная серия.

Если очередное значение $Q$ ниже порога, `current_streak` увеличивается на `1` (через `update_streak`), иначе обнуляется. В конце выводится `max_streak`.

### 5. Обработка ошибок и граничных случаев

- невозможность открыть файл (`fopen` вернул `NULL`);
- некорректная запись, отрицательное или неконечное значение расхода, либо лишние символы после числа;
- некорректный ввод количества измерений или порога $Q_0 \leq 0.0$;
- неправильный выбор пункта меню;
- достижение конца файла (`EOF`) и ошибки чтения потока (`ferror`);
- отсутствие корректных записей в файле (`processed == 0`).

### 6. Чтение из стандартного потока

Ввод показаний через `stdin` с выбором режима вывода (все корректные записи или только записи с $Q < Q_0$).

---

## Блок-схемы
### Алгоритм расчёта:

<img width="480" height="782" alt="{CE539B40-6067-412C-8F7F-1D9EE7A5AA7B}" src="https://github.com/user-attachments/assets/38ab6288-15e3-4e36-98d0-b4b419ffb18c" />

[Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

### Алгоритм контроля и определения состояния:

<img width="525" height="805" alt="{4EA24312-4452-4461-A835-9EE02FD5616F}" src="https://github.com/user-attachments/assets/2be18101-cca5-415b-8654-8348dbfaa65e" />

[Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

### Алгоритм потоковой обработки файла:

<img width="659" height="793" alt="{15C0AF63-F273-4E49-998D-41FBCE2BE3A2}" src="https://github.com/user-attachments/assets/f00e8b7c-f8d4-4b95-92f0-4593357b5210" />

[Алгоритм потоковой обработки файла](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

---

## Пример работы программы

### Главное меню 
```text
Мониторинг: Линия розлива - расход жидкости (Вариант 23)

Выберите действие:
1 - Ручной ввод и полный расчёт
2 - Чтение из файла: вывести все записи
3 - Чтение из файла: вывести только ниже порога Q0
4 - Чтение из стандартного потока
5 - Настроить файл и порог Q0
0 - Выход
```

### Ручной ввод и полный расчёт
```text
Ваш выбор: 1
Введите количество тестовых значений (1-100): 5
Введите порог Q0 (например, 100,0): 83

Потоковый расчёт и контроль:
Введите расход X[1] (мл/с): 4
Измерение 1: X = 4,00 мл/с -> Q = 11,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
Введите расход X[2] (мл/с): 355
Измерение 2: X = 355,00 мл/с -> Q = 283,00 | Ниже Q0: НЕТ | Состояние: НОРМА
Введите расход X[3] (мл/с): 12
Измерение 3: X = 12,00 мл/с -> Q = 23,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
Введите расход X[4] (мл/с): 34
Измерение 4: X = 34,00 мл/с -> Q = 56,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
Введите расход X[5] (мл/с): 82
Измерение 5: X = 82,00 мл/с -> Q = 112,00 | Ниже Q0: НЕТ | Состояние: НОРМА

Максимальная серия подряд ниже Q0: 2
```


### Чтение из файла: вывести все записи
```text
Ваш выбор: 2

Потоковая обработка 'data.txt' (Q0 = 100,00):
X = 10,00 мл/с -> Q = 20,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
X = 25,50 мл/с -> Q = 43,25 | Ниже Q0: ДА | Состояние: ТРЕВОГА
X = 49,90 мл/с -> Q = 79,85 | Ниже Q0: ДА | Состояние: ТРЕВОГА
X = 50,00 мл/с -> Q = 80,00 | Ниже Q0: ДА | Состояние: ПРЕДУПРЕЖДЕНИЕ
X = 75,00 мл/с -> Q = 105,00 | Ниже Q0: НЕТ | Состояние: НОРМА
X = 99,50 мл/с -> Q = 129,50 | Ниже Q0: НЕТ | Состояние: НОРМА
X = 100,00 мл/с -> Q = 130,00 | Ниже Q0: НЕТ | Состояние: НОРМА
X = 140,00 мл/с -> Q = 154,00 | Ниже Q0: НЕТ | Состояние: НОРМА
Ошибка: некорректная запись в потоке 'data.txt' (пропущена).
Ошибка: некорректная запись в потоке 'data.txt' (пропущена).
Ошибка: некорректная запись в потоке 'data.txt' (пропущена).
Максимальная серия подряд ниже Q0: 4
Конец обработки.
```


### Чтение из файла: вывести только ниже порога Q0
```text
Ваш выбор: 3

Потоковая обработка 'data.txt' (Q0 = 100,00):
X = 10,00 мл/с -> Q = 20,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
X = 25,50 мл/с -> Q = 43,25 | Ниже Q0: ДА | Состояние: ТРЕВОГА
X = 49,90 мл/с -> Q = 79,85 | Ниже Q0: ДА | Состояние: ТРЕВОГА
X = 50,00 мл/с -> Q = 80,00 | Ниже Q0: ДА | Состояние: ПРЕДУПРЕЖДЕНИЕ
Ошибка: некорректная запись в потоке 'data.txt' (пропущена).
Ошибка: некорректная запись в потоке 'data.txt' (пропущена).
Ошибка: некорректная запись в потоке 'data.txt' (пропущена).
Максимальная серия подряд ниже Q0: 4
Конец обработки.
```


### Чтение из стандартного поток
```text
Ваш выбор: 4

Выберите режим вывода:
1 - Вывести все записи
2 - Вывести только записи ниже Q0
Ваш выбор: 1

Введите показания расхода, каждое с новой строки.
Для завершения ввода нажмите Ctrl+Z (Windows) или Ctrl+D (Linux).

Потоковая обработка 'stdin' (Q0 = 100,00):
53
X = 53,00 мл/с -> Q = 83,00 | Ниже Q0: ДА | Состояние: ПРЕДУПРЕЖДЕНИЕ
234
X = 234,00 мл/с -> Q = 210,40 | Ниже Q0: НЕТ | Состояние: НОРМА
123
X = 123,00 мл/с -> Q = 143,80 | Ниже Q0: НЕТ | Состояние: НОРМА
-9
Ошибка: некорректная запись в потоке 'stdin' (пропущена).
6
X = 6,00 мл/с -> Q = 14,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
34
X = 34,00 мл/с -> Q = 56,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
664
X = 664,00 мл/с -> Q = 468,40 | Ниже Q0: НЕТ | Состояние: НОРМА
234
X = 234,00 мл/с -> Q = 210,40 | Ниже Q0: НЕТ | Состояние: НОРМА
```
```text
Выберите режим вывода:
1 - Вывести все записи
2 - Вывести только записи ниже Q0
Ваш выбор: 2

Введите показания расхода, каждое с новой строки.
Для завершения ввода нажмите Ctrl+Z (Windows) или Ctrl+D (Linux).

Потоковая обработка 'stdin' (Q0 = 100,00):
44
X = 44,00 мл/с -> Q = 71,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
123
412
124
32
X = 32,00 мл/с -> Q = 53,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
7
X = 7,00 мл/с -> Q = 15,50 | Ниже Q0: ДА | Состояние: ТРЕВОГА
77
55
X = 55,00 мл/с -> Q = 85,00 | Ниже Q0: ДА | Состояние: ПРЕДУПРЕЖДЕНИЕ
44
X = 44,00 мл/с -> Q = 71,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
3
X = 3,00 мл/с -> Q = 9,50 | Ниже Q0: ДА | Состояние: ТРЕВОГА
34
X = 34,00 мл/с -> Q = 56,00 | Ниже Q0: ДА | Состояние: ТРЕВОГА
56
X = 56,00 мл/с -> Q = 86,00 | Ниже Q0: ДА | Состояние: ПРЕДУПРЕЖДЕНИЕ
```

### Настроить файл и порог Q0
```text
Ваш выбор: 5
Файл: 1 - data.txt, 2 - указать свой: 1

Порог Q0: 1 - по умолчанию (100,0), 2 - ввести свой: 2
Введите порог Q0: 66
Новый порог Q0 установлен: 66,00
```
