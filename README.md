# Мониторинг: Линия розлива — расход жидкости

> Курсовой проект по дисциплине «Основы программирования и алгоритмизации». Вариант А23.

## Постановка задачи

Датчик технологической линии розлива работает непрерывно и формирует последовательность показаний расхода жидкости:

\[
X(1), X(2), \dots, X(n)
\]

Для оценки текущего состояния технологического процесса каждое измерение \(X(i)\) преобразуется в индикатор технологического процесса \(Q(i)\) с помощью индивидуальной кусочной функции:

\[
Q(i) = f(X(i))
\]

В процессе обработки показаний выполняется оперативный контроль по заданному пороговому уровню \(Q_0\). Программа проверяет отклонения показателя от порога, определяет состояние процесса и подсчитывает максимальную серию последовательных значений ниже \(Q_0\).

Для подтверждения корректности реализации алгоритма преобразования показаний выполняется проверка на основе контрольных и граничных примеров с ручным расчётом.

## Описание входных данных

В качестве входного параметра используется показание датчика расхода жидкости на линии розлива.

| Параметр | Значение |
|:---|:---:|
| Название | Расход жидкости |
| Обозначение | \(X\) |
| Единица измерения | мл/с |
| Ограничение области значений | \(X \geq 0\) |
| Порог контроля | \(Q_0\) |

Отрицательные значения расхода физически недопустимы для датчика расхода жидкости. При поступлении такого значения программа фиксирует ошибку.

Пороговое значение \(Q_0\) задаётся пользователем. Значение по умолчанию — `100.0`.

## Математическая модель

Преобразование показания выполняется по индивидуальной кусочной функции при условии \(X \geq 0\):

\[
Q(X) =
\begin{cases}
1.5 \cdot X + 5.0, & 0 \leq X < 50,\\
X + 30.0, & 50 \leq X < 100,\\
0.6 \cdot X + 70.0, & X \geq 100.
\end{cases}
\]

Правило базового контроля: проверка того, находится ли рассчитанное значение \(Q\) ниже заданного порога \(Q_0\):

\[
Q < Q_0
\]

Если условие выполняется, значение считается находящимся ниже порога.

## Ручная проверка математической модели

Для проверки правильности заданной функции выполним расчёты для значений \(X\), принадлежащих разным участкам определения и границам.

**Пример 1: \(X = 3.00\)** (первый участок, \(0 \leq X < 50\))

\[
Q(3.00) = 1.5 \cdot 3.00 + 5.0 =
4.50 + 5.0 = \boxed{9.50}
\]

**Пример 2: \(X = 50.00\)** (граница перехода ко второму участку, \(50 \leq X < 100\))

\[
Q(50.00) = 50.00 + 30.0 = \boxed{80.00}
\]

**Пример 3: \(X = 120.00\)** (третий участок, \(X \geq 100\))

\[
Q(120.00) = 0.6 \cdot 120.00 + 70.0 =
72.00 + 70.0 = \boxed{142.00}
\]

Полученные результаты подтверждают корректность вычислений на всех интервалах определения функции.

## Цепочка преобразования данных

Полная цепочка обработки данных в программе:

\[
X \rightarrow read\_data() \rightarrow calc\_Q() \rightarrow
Q \rightarrow check\_control() \rightarrow get\_state() \rightarrow STATE
\]

При файловой обработке данные предварительно считываются построчно с помощью `fgets()`, после чего проходят проверку и передаются на обработку.

---

# КТ1: Модель и каркас программы

## Алгоритм

1. Начало.
2. Вывод краткого приветствия и назначения программы в функции `main()`.
3. Вызов функции `calc_Q(double X)` для вычисления индикатора по формуле варианта:
   - если \(0 \leq X < 50.0\), возвращается `1.5 * X + 5.0`;
   - если \(50.0 \leq X < 100.0\), возвращается `X + 30.0`;
   - иначе (\(X \geq 100.0\)) возвращается `0.6 * X + 70.0`.
4. Считывание входного значения \(X\) и проверка корректности ввода (`scanf("%lf", &X) == 1` и \(X \geq 0.0\)):
   - если данные корректны — вызов `calc_Q(X)` и вывод результата;
   - если нет — вывод сообщения об ошибке.
5. Конец.

---

# КТ2: Расчёт показателя Q и базовый контроль

## Входные данные и ограничения

- **\(X\)** — расход жидкости на линии розлива (мл/с), вещественное число типа `double`.
- **Ограничение области определения:** \(X \geq 0\). При \(X < 0\) программа фиксирует ошибку ввода.
- **\(Q_0\)** — пороговое значение индикатора, задаваемое пользователем. Значение по умолчанию — `100.0`.

## Правило контроля

**Базовый контроль (`check_control`):**

Проверяет условие:

\[
Q < Q_0
\]

Возвращаемые значения:
- `1` — значение ниже порога;
- `0` — значение выше или равно порогу.

**Определение состояния процесса (`get_state`):**

Состояние определяется по трём условиям:

- **ТРЕВОГА** — если \(Q < 0.8 \cdot Q_0\);
- **ПРЕДУПРЕЖДЕНИЕ** — если \(0.8 \cdot Q_0 \leq Q < Q_0\);
- **НОРМА** — если \(Q \geq Q_0\).

## Ручная проверка и тестовые случаи

Для проверки используем порог \(Q_0 = 100.0\).

| Случай | \(X\) | Формула | Ручной расчёт \(Q\) | Контроль (\(Q < Q_0\)) | Состояние |
|:---|:---:|:---|:---:|:---:|:---|
| Обычное значение (1-я ветвь) | `3.00` | \(1.5 \cdot 3.00 + 5.0\) | `9.50` | ДА | ТРЕВОГА |
| Граница перехода (2-я ветвь) | `50.00` | \(50.00 + 30.0\) | `80.00` | ДА | ПРЕДУПРЕЖДЕНИЕ |
| Граница перехода (3-я ветвь) | `100.00` | \(0.6 \cdot 100.00 + 70.0\) | `130.00` | НЕТ | НОРМА |
| Значение выше порога | `120.00` | \(0.6 \cdot 120.00 + 70.0\) | `142.00` | НЕТ | НОРМА |
| Нарушение ограничения (\(X < 0\)) | `-5.00` | — | Не вычисляется | — | Ошибка ввода |

Полученные результаты подтверждают правильность работы кусочной функции, базового контроля и определения состояния технологического процесса.

---

# КТ3: Чтение файла, потоковая обработка и интерфейс

## Описание задачи

Модуль мониторинга линии розлива по показаниям расхода жидкости \(X\) (мл/с) с переходом от ручного ввода к потоковой обработке записей из текстового файла и интерактивным меню управления.

## Реализованные возможности

### 1. Интерактивное меню (`do ... while` + `switch`)

В программе реализовано меню со следующими пунктами:

- `1` — ручной ввод данных и полный расчёт по каждому измерению;
- `2` — чтение из файла и вывод всех корректных записей;
- `3` — чтение из файла и вывод только записей с \(Q < Q_0\);
- `4` — чтение данных из стандартного потока ввода (`stdin`);
- `5` — выбор файла (по умолчанию `data.txt` или указание собственного) и настройка порога \(Q_0\);
- `0` — выход из программы.

### 2. Ручной ввод данных (`run_manual`)

В режиме ручного ввода программа:

- запрашивает количество измерений;
- проверяет допустимый размер массива;
- запрашивает пороговое значение \(Q_0\);
- считывает показания расхода с помощью функции `read_data`;
- вычисляет значение \(Q\) для каждого измерения;
- выполняет проверку порога и определяет состояние процесса;
- выводит результаты обработки;
- подсчитывает максимальную серию последовательных значений ниже \(Q_0\).

### 3. Построчное чтение и потоковая обработка (`fgets` + `run_file_stream`)

- каждая строка считывается с помощью `fgets`;
- удаляются символы переноса строки `\n` и `\r`;
- выполняется проверка корректности записи с помощью `sscanf(line, " %lf %c", &x, &extra)`;
- некорректные строки и отрицательные значения расхода пропускаются с выводом сообщения об ошибке;
- для каждой корректной записи последовательно выполняется: считывание \(X\) → вычисление \(Q\) → проверка порога → определение состояния → вывод результата;
- подсчитывается максимальная серия последовательных значений ниже \(Q_0\).

В файловом режиме некорректные записи пропускаются, а обработка продолжается со следующей строки.

### 4. Подсчёт максимальной серии значений ниже порога

Для определения максимальной серии используются две переменные:

- `current_streak` — текущая серия последовательных значений ниже \(Q_0\);
- `max_streak` — максимальная обнаруженная серия.

Если очередное значение \(Q\) ниже порога, текущая серия увеличивается на единицу. Если значение выше или равно порогу, текущая серия обнуляется.

В конце обработки программа выводит максимальное количество последовательных измерений, для которых выполнялось условие \(Q < Q_0\).

### 5. Обработка ошибок и граничных случаев

В программе предусмотрена обработка следующих ситуаций:

- невозможность открыть файл (`fopen` вернул `NULL`);
- некорректная строка или наличие лишних символов после числа;
- отрицательное значение расхода \(X < 0.0\);
- некорректный ввод количества измерений;
- неправильный выбор пункта меню;
- достижение конца файла (`EOF`);
- отсутствие корректных записей в файле.

При ручном вводе ошибка в показаниях приводит к прекращению обработки текущего массива. При файловой обработке некорректная запись пропускается, после чего программа продолжает чтение следующих строк.

### 6. Чтение из стандартного потока

Дополнительно реализована возможность ввода показаний непосредственно через стандартный поток `stdin`.

Пользователь выбирает режим вывода:
- вывести все корректные записи;
- вывести только записи, для которых \(Q < Q_0\).

Ввод завершается нажатием `Ctrl+Z` в Windows или `Ctrl+D` в Linux.

## Формат входного файла (`data.txt`)

Каждое значение расхода \(X\) записывается с новой строки.

Пример содержимого файла:

```text
3.0
50.0
120.0
-4.5
abc
100.0
```

В данном примере:
- `3.0`, `50.0`, `120.0` и `100.0` — корректные значения;
- `-4.5` — отрицательное значение, которое будет пропущено;
- `abc` — некорректная запись, которая также будет пропущена.

## Структура программы

Программа разделена на три основных файла:

**`main.c`**

Содержит главную функцию `main()`, интерактивное меню, обработку выбора пользователя, настройку имени файла и порогового значения \(Q_0\).

**`monitoring.c`**

Содержит основные функции обработки данных:

- `run_manual()` — ручной ввод и полный расчёт;
- `read_data()` — считывание показаний расхода;
- `run_file_stream()` — потоковая обработка данных;
- `calc_Q()` — вычисление индикатора технологического процесса;
- `check_control()` — проверка значения относительно порога;
- `get_state()` — определение состояния процесса.

**`monitoring.h`**

Содержит объявления функций, константы и общие параметры, используемые в программе.

---

## Блок-схемы

### 1. Алгоритм расчёта

<img width="480" height="782" alt="image" src="https://github.com/user-attachments/assets/66c3bdf1-3b6c-441b-bdfa-c2ac1d29b246" />

[Открыть блок-схему алгоритма расчёта](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

### 2. Алгоритм контроля и определения состояния

<img width="525" height="805" alt="image" src="https://github.com/user-attachments/assets/2831a544-0b88-4647-bf53-11a11eeac4de" />

[Открыть блок-схему контроля и определения состояния](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

### 3. Алгоритм потоковой обработки файла

<img width="464" height="794" alt="image" src="https://github.com/user-attachments/assets/4632e3fc-d9ac-4998-901b-2adf9f875329" />

[Открыть блок-схему потоковой обработки файла](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#R7V1Zc9s4Ev4t+6CqZKvkIsD70bLsndlNMtnKbM1kX1y0RNvcUKJCyYk9v37BAxDZpHVQgAjQSLkUCTwAgujur0+MzKvF830UhyPzemRcjrCR/ZlX8yh4SIMF+bEMFuTgdITxaGqMLtFoikYezj+NrGVSfE7zTy9vd4r2McouwkY0L66PXpzN/7z7YPEHuvzqzv77T+9LnJ1R7Zn2v3j+RxqsHj8m85CcY8yfi1uYjmUVN52/lC2GUbY8pLQjtG34Ev1Vjh4ZZetTNA/XtRM3SRJvolW9cZYsl+FsU2sL0jT5WT/tPonrva6Ch7DR8GUWxM3WP6L55rFo9bC7bf8ljB4eac/I8Ysji4CeXD7J+jGYJz8rTc2JpNOZJsnm1cPbOb8K47jywsp+Rvjm+GvZY6bhcnP67TZfX26uN78//Ovj8nl59Sm9nN7E45Y+yqb15oXON7kPebXkx+TnY7QJv6yCWXbkJ1lepO1xs4jJL0S+kulchb8u12R5lC2ELuKrJE5S8jvOXsl4HqTf3o2weZP/G+Er9v19dodNmnwL268w8n/FFcX37Ir7ZLk55vzi6X4E8VOFJv0ppUNCe26FJif55/UIOzGZnsk8+kG+Pmzy+xRNdylsIW+ndl7eX5huwufKBO9+fRUaDpNFuElfyO/Hypr2ypXwc7v+EV0dZTfsHEbmJQWW1PfA7nzokiLnlKuKz+LDhyy+fE2Rr+SsII7DOMmZqjlZhWlExh+m8Njn7YEu6/U5pBwPdVqPATlpSc6dkWfKx5C9+ogwr8vywCKaz7OHy1fuTbCI4uwF/RLGP8LsvPIAHQPusMSPJbomSZQreb0KlrW34Xx/yrjghKxlctNwlqTBJkqW4zhakhOyFREtH8n8FwvfuAtm3x7S5Gk5H8+K8WSnbNJguaYvfZILgOVmvM4fODvur6rt9+UMFcvNCRbZOyyHcRWsZwGRs+TQx2SZwMMFTdIfWyotTlrerbP/VmkyC9frcJ6vXPKM5XzWz6rQdjEpdZJ/daK4PMKrE8T1NcCJyg7ckvUfBt/01NSnZhE8N2dmx0ycSwL4QAJYdk0CIFs6EWAWXYfzBuJryoTkKZ2F+7FMFbgs55cZ3szYcRys19Gszv/zFx9m48te3zy8D57izYfgLownbF1QRlqA0kmcHf0czOfR8iG/DhPw3EVOhM/R5s/sDhd2+etrOars+/S5HFT+44X+WJKXVbko+/m1emx7Wf6LXldi9CB9CDf75XFNEJy8TumaS8OYUOKP+muuLN5da/OQIWwH8jmJyNJhVGBS4FNSAfZBT8XCKq86jBD2dWnVu2wQXvEqOnRZUiCb63PTq82RXvHg6XWY9IQBPcGexNMTdgZDT+YhOlD6mCzuntZdFJq3qcDck9WwfpdjvuxU4+Pln7cffv10ffvh+lPRcr96Tz7/VoC3T//58GFk3ogBaojKnwpxmtSURvvx7N0LvH+kZlscWT9d9orxflTh/Fs50AtWs20ZhEu5fI0L03bR6yv2GOZPFkHwUrnPKmPq6+Pu8qogsd26IDGx3U1EkfOLgZ4k1yy/PhyLsgVxorQxAx7oUl1R6oyqXofgjnIWo8mndnK4KlMizC7nMXVedLiITMN19Fc5lIy6y9VMbm5PRvaUtJTmiN/D52xsFZGKr5gYLb/m48JXmWnjNwIBok12Us7kJkk6D9OCpdWaCv8IbQKMEl/tYqPlRYx/nsRz+VjprdIyz01Ot/K58p5jwrhN168rcoIwtburl+T+fh2qRoy2xrUCcO2fzAiaGxqNHLRK5pqiAqZqmKRw9hW5Z9JrJIK7Lk+4a2u4exrcpQtIFriLHVcBuOvSaaP40ugEdw+/P1V1+4HTDhyOeDjt4rribkFOpi6c9k6F066G0xpOV+G049gaTnciRsrY9sDpGmbYB6nfJIDO130RelmEduUtEztvYYGZeRgmNsrYr6zRo7GZ5BPln5d5u0lPY+ffVOI6rystZksX2zjQq/zy6gngJqw7EZCdLq8d0WSuAWSrfJDdQTJB9t7pC3Wgr1a5Zk5LUXWi0ILCm3lUJVIzzCbH6E3NIBITGSqoGRZ2LwAM7qZo8FIETGDktsS7qC1zT5fKKgIOPlERcFoCs86tCHRhhqfwunbgMa2ADXw22G27tE0U7FYaWh8WgaGh9aFB46s0HJ093hdG6Faiuif53w6LeD5gkRbxlgAQ365RqQlyNRrSQwJ0zTP+w1Ez/kOiWF1HivgPxWCpTZXYnsI9cJ3KbfH26ZY5gJ2qC0wP8zFrya2U5P6eLwHSu0EmcXb773fP73uW1QgEa5ou3kdTEohr5whxraVwVynsail8vASi5ua+pLBXHw5NLjirFB6Mn9hhVRe0FB6OFJ5t0jhfBbkgfgxn325n5Mo0id99LxIo9ub3VvJp04e7dygju+zC6pf37RDAGLVn0p4VCVDuWmG4GCIB3EACErrFfI0ExCMB+t41EtghBeu04lDB2xcOsAHxOhhMowgkALocjJuIEoDGAYPCAclynS3f2WOQ/j0fTrAJ82WRAQOyUm/zFgoKvhu9i2hYAwNY1h2I9vsX0C7PuBVKhgOW5EMQtHvjB1xYrku8LHKh+FNXFuGDZJHOPuommVpSjeQQVlulNRdPqJIeBcWRVPlQpgXtQw1alEBM8azVRClUMTElUUaUJ4UDmGVE+Z5pK6CDwvR31+41UBEOx6MOaoEFAAAgdgdTAMAtI1Q6Byq6LVEpOmPpLWcsGbRWtuCEpTHMWRpb9Z5UjKx0eRaLOxkw9A7ZB5mPIRUGMT2kQrqECVKpesYgpgOdWO4ZKmQaxr5O1cUhpxYicltyz3TCBD6b1Dctu742RYl9tiSo1HcGIPV1PMgQ/UBPaa0efDWpQpKwTFjtvCFQJDCheQfRhrZLD4hStp2V5GFUdg943T4tgoiQ0aQiRlmvVKL15MtEco8JaNqrV7ZUqdF6pRi9UqJoLU8GxZU/ngS2XV+8ExnuruANxpxMH4QPm/FOZDM9hWVI5O+i+p8ctibLt1UoeI3Mujj3u2VAHn5/3On+vGxZyAHoBXIj/gyQFUqCM6A+A6xv43m8HYtOvvanaX/aqLCsISS4FMlQKwBS8afNakMyFrRsJAjtB+czD1C+vivhCcg6+YKpPa5Raqei9t5JTBnjQKfIOlTTM7Zqx4nGASmSureahmf4CmgaFtijjbemAe/v9Vti0LLrWeQ+3LFLQLw+gj5z3wcxl+rqGqfG7nkSxO5pn7lIZK80eteligaI3gFUN6cFbfbrFadecLbVTiO1BNrEJADtxxQrEr63ZO+UpQxol8k9IIVHj4F27CNPAdCOQChqx/0wX70/5nJ7bt4BG0a6muJROwI2E3MwFR8891TM7mjM3htmNy4MU0P2/QJFQ3a95Q4ncjxyy50xsHg1JIcEwJ1nKJ6naIyMPGFtNOJZChA8JijY8VRICqd0R8WgQbOyeQXJWII7sAxYyqxrF7yg9hjMqXUGoA1nGQ0mo4w+iM4bGK4xUWA91WQZv9wSqUfkaHtd1XwtlkVz8oXpXmV/RLU7oqKOCJTUmrFg1xUZGPSMkHxRCT7PEm9UQ9QGztEbSlmQDdvZJlWNpMZ2MED5DWAvhnvYeMRXuB8y+MI8ebfeVlbz7p54t9R8GlZCewN8uhExJz5ZxQKioZEgqC6X5rk9IZ0l1SyR8rjjfUcGjreNoXXVMESa0EG9xVG8PPLNLliQfz9ssKm/iy8/BRMZEB4OIyzfbmevPOWkOmtPZ+2NitheAzt1cuHDS/dk7Y0R6EfFMAIqCLXpnqvpPjdM51bpwiQtwvjcsrsIjK5lhdyZHJHQ9qwLsg3RXXRcVA0LbbHzT5fGx5DvkzIaZnuJQePQzufosVpoDVSmggYCU75Nd32PpxLaEh2pTYV8TYUdleDulZL3K85SJJ9KrSU3XDrY6TWs3HT9C8czked4lufb1C3GRge3BBWgzkLeiGG4jbrqLM8IQ0XtehLtOoMMKfgTM+w51FohNceyHZi5zd2u1/CfCO+AVf7jluDfsEx27IIXY3cMmDt5DmbeMg82Br0qy85ZQFd386Tf5OHaPCmTebKXZCYT7mYpbKseUMFsbIIwKBWtlMjgGaCoNVe5yyaJgoa4yQ96hIbYQSr4fE3It/rWZi0IwsTvSQiLSCM8mOhBRhXa/K7N7yqb3zF0dUlof0cGz+qPvt4a4g3G6spl4RobF55pq1D/sWGVt7qFlb3eAUxr4N0BhjkMwjuw+7VvNd0GZ9j4EdYcsR2A0hWGejxjkBlw1OJHi58+xQ8Cm1JKKX0aWjR33g2jlLl3APG1Fm+8xZslPg9y0OLtsEBCHcp6fH2syx01qIpQb1bpih2aVGpcuRXjwrS8RFRYLNt3dUdcrAlJz4b5FTIYC3hG6zHqUCy25JgQNtHQhy4sKaCPceFanhLQB0GR4/XqQMCNitPIEV/9ycSA4zgY9Kmw4C3tP51jJhir00ETsgZNnDWni/A2x9q5RRq3cAnk17oZQwiuZLQEFVTapzckn14cLUPCu6KMeWWrYVr0R57A9LPT7Kvaz3Lodyms4NbXzg/QYUcBzasSUQIMjnZAbk1JqlLSXXXrQoUIRL6dURDCPJVUKri0T2H0lnwKlMuqnVS23yNsw64EpFo1jNwwPE5dPRPxjJ5R1SAmU0QttexIYhDzTKxEtpXbTKDpZhI7qgvu+VaNLhzOW6q2ddFvLSgHBhE54jl6I7HNGUwtKIRO3VaVyQRtOZTVcthLutVWFIhOtzJBupUNelLTgHjYfrDalX6cEWSVJrNwvSYIEuf2u9yE168nnKkHr0oXGYwMPPdfZYtbMeAvlSdcrt1MXUz3epQa+FsNJMcZ9lu46dru19nOwsvoeFzIXgQUKIDT7A6m2gxCp+5pynipBsyyAuZzu9oZ8xQMlYGn3QXBS2oCZb0L6wD9g8dnz6JK4Os13RKWtPuNwFevbMFG7WRc3VoWVzoyGy24MiSvMgwWjntNw3RBWu9l5fIpfTryyQbj0vxeFsrrVZ6uuIl/Ti8pleQV8Me2RGcOjwbmcWERJBlUGJ514lRVYWTyXWApfI5MCvsGjaKUWoVxKdAUpcI0OmANwjqwBHfgcc5janbg8e2gxe/SsQtufheYfMbmQJwa2Vwow1Ej6aOdoEbqMneSq5G9+F22Ykx03LYBNuPA1hD0yV2oUOuTWp/U+qRofdL0G+DHl2/TFIQxV32yJf9Kx90OPu5WKh0428iLBQRJrQS3uNmGr4I1UuY98dUqGqFvHsyAUFgFMw9BeuRO0WoddgmxORZCHc/CT9dTStE/j37UoNJlBcpU1RinghWq1wjBCnSpVYNncJ1l2QhSKW7sZS8DVuBa96ttlWqsMHysYMqAFbjbEWxQ2nlL4wLFGqjVhQ3osJJIrOXnpEmmzzbOoL0RafT4MZmH9bvkR4kG/ZAGi/JAeQERTWHR8n8=)

**Выполнил:** Коноваленко Ярослав  
**Группа:** бИЦТ-261  
**Подгруппа:** 1

