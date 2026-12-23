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
\begin{cases} 1.5 \cdot X + 5.0 & 0 \leq X < 50 \\ 
X + 30.0 & 50 \leq X < 100 \\ 
0.6 \cdot X + 70.0 & X \geq 100. \end{cases}
$$

**Правило базового контроля:** проверка того, находится ли рассчитанное значение $Q$ ниже заданного порога $Q_0$:

$$Q < Q_0$$

Если условие выполняется, значение считается находящимся ниже порога.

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

### Алгоритм расчёта:

<img width="480" height="782" alt="{CE539B40-6067-412C-8F7F-1D9EE7A5AA7B}" src="https://github.com/user-attachments/assets/38ab6288-15e3-4e36-98d0-b4b419ffb18c" />

[Алгоритм расчёта](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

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

### Алгоритм контроля и определения состояния:

<img width="525" height="805" alt="{4EA24312-4452-4461-A835-9EE02FD5616F}" src="https://github.com/user-attachments/assets/2be18101-cca5-415b-8654-8348dbfaa65e" />

[Алгоритм контроля и определения состояния](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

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

### Алгоритм потоковой обработки файла:

<img width="646" height="828" alt="{4ECF7E55-37EF-4A35-98B4-E9C8B2D9441A}" src="https://github.com/user-attachments/assets/585e87ad-29ee-4314-8e5d-1583a61e270c" />

[Алгоритм потоковой обработки файла](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

---
## КТ4: Статистическая обработка последовательности

Статистическая обработка реализована в функциях `run_manual()` и `run_file_stream()`. Расчёты выполняются последовательно, по одному показанию за раз, без сохранения всей последовательности в массив.

Все статистические характеристики рассчитываются по исходным значениям расхода ($X$).

### 1. Рассчитываемые статистические характеристики

**Среднее арифметическое**

Среднее значение последовательности определяется по формуле:

$$
\overline{X} = \frac{1}{n}\sum_{i=1}^{n}X_i
$$

В программе среднее обновляется после поступления каждого нового показания. Для этого используются переменные `mean`, `delta` и количество обработанных значений (`count` в ручном режиме и `processed` при потоковой обработке).

**Размах**

Размах показывает разницу между максимальным и минимальным значениями последовательности:

$$
R = X_{\max} - X_{\min}
$$

Минимальное и максимальное значения хранятся в переменных `min` и `max`. При поступлении нового показания программа сравнивает его с текущими границами последовательности и при необходимости обновляет их.

**Дисперсия**

Дисперсия характеризует степень разброса значений относительно среднего:

$$
D = \frac{1}{n}\sum_{i=1}^{n}(X_i-\overline{X})^2
$$

Для потокового вычисления используется накопительная переменная `m2`. После поступления каждого нового значения обновляются среднее и сумма квадратов отклонений:

- `delta = x - mean` — отклонение нового значения от предыдущего среднего;
- `mean = mean + delta / count` — обновление среднего;
- `delta2 = x - mean` — отклонение нового значения от обновлённого среднего;
- `m2 = m2 + delta * delta2` — накопление суммы для расчёта дисперсии.

В конце обработки дисперсия определяется делением `m2` на количество обработанных значений.

В программе рассчитывается дисперсия всей обработанной последовательности, поэтому используется деление на \(n\), а не на \(n-1\).

**Количество смен направления изменения последовательности**

Направление изменения определяется сравнением текущего показания с предыдущим:

- `1` — последовательность возрастает;
- `-1` — последовательность убывает;
- `0` — соседние значения равны.

Для определения смен направления используются переменные `direction` и `previous_direction`.

Если текущее ненулевое направление отличается от предыдущего ненулевого направления, счётчик `changes` увеличивается на единицу.

Равные соседние значения не считаются сменой направления и не изменяют последнее сохранённое ненулевое направление.

### 2. Переменные статистической обработки

| Переменная | Назначение |
| :--- | :--- |
| `count` / `processed` | Количество корректно обработанных показаний |
| `mean` | Текущее среднее значение последовательности |
| `min` | Минимальное значение |
| `max` | Максимальное значение |
| `m2` | Накопленная сумма для расчёта дисперсии |
| `delta`, `delta2` | Вспомогательные переменные для расчёта среднего и дисперсии |
| `previous_x` | Предыдущее показание расхода |
| `direction` | Направление текущего изменения |
| `previous_direction` | Последнее ненулевое направление |
| `changes` | Количество смен направления |

### 3. Последовательность статистической обработки

Для каждого корректного показания \(X\) выполняются следующие действия:

1. Считывание и проверка входного значения.
2. Увеличение счётчика обработанных показаний.
3. Инициализация статистических переменных при обработке первого значения.
4. Обновление минимального и максимального значений.
5. Пересчёт среднего значения.
6. Накопление суммы квадратов отклонений для расчёта дисперсии.
7. Определение направления изменения последовательности.
8. Проверка смены направления и обновление счётчика `changes`.
9. Сохранение текущего показания в `previous_x` для последующего сравнения.

После завершения обработки вызывается функция `print_statistics()`, которая выводит рассчитанные статистические характеристики.

### 4. Особенности реализации

- Статистика рассчитывается по всем корректным показаниям расхода \(X\).
- Некорректные записи, отрицательные и неконечные значения не участвуют в статистической обработке.
- В режиме вывода только значений с \(Q < Q_0\) статистика рассчитывается по всей последовательности корректных показаний. Параметр `only_below` влияет только на отображение отдельных измерений.
- При ручном вводе ошибка во время обработки очередного показания приводит к завершению функции `run_manual()`.
- Если поток не содержит корректных записей, программа сообщает об отсутствии данных и не выполняет расчёт среднего и дисперсии.
- Дополнительный массив для хранения последовательности не используется. Для вычислений достаточно текущего и предыдущего показаний и нескольких накопительных переменных.

### 5. Пример расчёта статистики

Для проверки статистической обработки рассмотрим последовательность показаний:

\[
X = (2,\ 5,\ 8,\ 4,\ 1,\ 3)
\]

Количество значений:

\[
n = 6
\]

Среднее арифметическое:

\[
\overline{X} = \frac{2+5+8+4+1+3}{6}
= \frac{23}{6} \approx 3.83
\]

Минимальное и максимальное значения:

\[
X_{\min}=1,\qquad X_{\max}=8
\]

Размах:

\[
R=8-1=7
\]

Дисперсия:

\[
D=\frac{
(2-3.8333)^2+
(5-3.8333)^2+
(8-3.8333)^2+
(4-3.8333)^2+
(1-3.8333)^2+
(3-3.8333)^2
}{6}
\]

\[
D \approx 5.81
\]

Количество смен направления:

- \(2 \rightarrow 5 \rightarrow 8\) — возрастание;
- \(8 \rightarrow 4 \rightarrow 1\) — смена на убывание;
- \(1 \rightarrow 3\) — смена на возрастание.

Итого — две смены направления.

| Статистический показатель | Результат |
| :--- | :---: |
| Количество значений | 6 |
| Среднее арифметическое | 3.83 |
| Минимальное значение | 1.00 |
| Максимальное значение | 8.00 |
| Размах | 7.00 |
| Дисперсия | 5.81 |
| Количество смен направления | 2 |

### 6. Алгоритм статистической обработки

Статистические показатели рассчитываются непосредственно во время обработки последовательности. После завершения чтения файла программа выводит максимальную серию значений ниже порога и итоговые статистические характеристики.

Открытие и закрытие файла выполняется в функции `process_file()`, а чтение, обработка показаний и расчёт статистики — в функции `run_file_stream()`.


## Пример работы программы

### Главное меню 
<img width="506" height="177" alt="{9E2DEF11-7C64-44A2-A988-F7E330210AAC}" src="https://github.com/user-attachments/assets/11e104d4-2383-4a5d-b3d1-c3a58d8eaa0e" />


### Ручной ввод и полный расчёт



### Чтение из файла: вывести все записи



### Чтение из файла: вывести только ниже порога Q0




### Чтение из стандартного поток


### Настроить файл и порог Q0


