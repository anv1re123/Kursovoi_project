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
| Ограничение области значений | $X \geq 0$ |
| Порог контроля | $Q_0$ |

Отрицательные значения расхода физически недопустимы для датчика расхода жидкости. При поступлении такого значения программа фиксирует ошибку.

Пороговое значение $Q_0$ задаётся пользователем. Значение по умолчанию — `100.0`.

---

## Математическая модель

Преобразование показания выполняется по индивидуальной кусочной функции при условии $X \geq 0$:

```math
Q(X) =
\begin{cases}
1.5 \cdot X + 5.0, & 0 \leq X < 50, \\
X + 30.0, & 50 \leq X < 100, \\
0.6 \cdot X + 70.0, & X \geq 100.
\end{cases}
```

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
X \rightarrow \mathrm{read\_data}() \rightarrow \mathrm{calc\_Q}() \rightarrow Q \rightarrow \mathrm{check\_control}() \rightarrow \mathrm{get\_state}() \rightarrow \mathrm{STATE}
```

При файловой обработке данные предварительно считываются построчно с помощью `fgets()`, после чего проходят проверку и передаются на обработку.

---

## КТ1: Модель и каркас программы

### Алгоритм

1. Начало.
2. Вывод краткого приветствия и назначения программы в функции `main()`.
3. Вызов функции `calc_Q(double X)` для вычисления индикатора по формуле варианта:
   - если $0 \leq X < 50.0$, возвращается `1.5 * X + 5.0`;
   - если $50.0 \leq X < 100.0$, возвращается `X + 30.0`;
   - иначе ($X \geq 100.0$) возвращается `0.6 * X + 70.0`.
4. Считывание входного значения $X$ и проверка корректности ввода (`scanf("%lf", &X) == 1` и $X \geq 0.0$):
   - если данные корректны — вызов `calc_Q(X)` и вывод результата;
   - если нет — вывод сообщения об ошибке.
5. Конец.

---

## КТ2: Расчёт показателя Q и базовый контроль

### Входные данные и ограничения

- **$X$** — расход жидкости на линии розлива (мл/с), вещественное число типа `double`.
- **Ограничение области определения:** $X \geq 0$. При $X < 0$ программа фиксирует ошибку ввода.
- **$Q_0$** — пороговое значение индикатора, задаваемое пользователем. Значение по умолчанию — `100.0`.

### Правило контроля

**Базовый контроль (`check_control`):** проверяет условие $Q < Q_0$:
- `1` — значение ниже порога;
- `0` — значение выше или равно порогу.

**Определение состояния процесса (`get_state`):** определяется по трём условиям:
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
- проверяет допустимый размер массива;
- запрашивает пороговое значение $Q_0$;
- считывает показания расхода с помощью функции `read_data`;
- вычисляет значение $Q$ для каждого измерения;
- выполняет проверку порога и определяет состояние процесса;
- выводит результаты обработки и подсчитывает максимальную серию последовательных значений ниже $Q_0$.

### 3. Построчное чтение и потоковая обработка (`fgets` + `run_file_stream`)

- каждая строка считывается с помощью `fgets`;
- удаляются символы переноса строки `\n` и `\r`;
- выполняется проверка корректности записи с помощью `sscanf(line, " %lf %c", &x, &extra)`;
- некорректные строки и отрицательные значения расхода пропускаются с выводом сообщения об ошибке;
- для каждой корректной записи последовательно выполняется: считывание $X \rightarrow$ вычисление $Q \rightarrow$ проверка порога $\rightarrow$ определение состояния $\rightarrow$ вывод результата;
- подсчитывается максимальная серия последовательных значений ниже $Q_0$.

### 4. Подсчёт максимальной серии значений ниже порога

- `current_streak` — текущая серия последовательных значений ниже $Q_0$;
- `max_streak` — максимальная обнаруженная серия.

Если очередное значение $Q$ ниже порога, `current_streak` увеличивается на `1`, иначе обнуляется. В конце выводится `max_streak`.

### 5. Обработка ошибок и граничных случаев

- невозможность открыть файл (`fopen` вернул `NULL`);
- некорректная строка или наличие лишних символов после числа;
- отрицательное значение расхода $X < 0.0$;
- некорректный ввод количества измерений;
- неправильный выбор пункта меню;
- достижение конца файла (`EOF`);
- отсутствие корректных записей в файле.

### 6. Чтение из стандартного потока

Ввод показаний через `stdin` с выбором режима вывода (все корректные записи или только записи с $Q < Q_0$). Ввод завершается нажатием `Ctrl+Z` в Windows или `Ctrl+D` в Linux.

---

## Блок-схемы
### Алгоритм рассчета:

<img width="480" height="782" alt="{CE539B40-6067-412C-8F7F-1D9EE7A5AA7B}" src="https://github.com/user-attachments/assets/38ab6288-15e3-4e36-98d0-b4b419ffb18c" />

[Ссылка](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

### Алгоритм контроля и определения состояния:

<img width="525" height="805" alt="{4EA24312-4452-4461-A835-9EE02FD5616F}" src="https://github.com/user-attachments/assets/2be18101-cca5-415b-8654-8348dbfaa65e" />

[Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

### Алгоритм потоковой обработки файла:

<img width="702" height="808" alt="{2FCA462E-004B-42CF-A90B-D35B47E18BAC}" src="https://github.com/user-attachments/assets/29e98984-f3c6-4614-907e-4ae3aeabddff" />

 [Ссылка на блок-схему](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)


## Формат входного файла (`data.txt`)

Каждое значение расхода $X$ записывается с новой строки:

```text
10,0
25,5
49,9
50,0
75,0
99,5
100,0
140,0
-5,0
abc
56abc
```
