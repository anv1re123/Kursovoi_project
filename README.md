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

В процессе обработки показаний выполняется оперативный контроль по заданному пороговому уровню $Q_0$. Программа проверяет отклонения показателя от порога, определяет состояние процесса, подсчитывает максимальную серию последовательных значений ниже $Q_0$, а также сохраняет рассчитанные значения индикатора $Q$ в массив `q_values` (до `MAX_N = 100` элементов) для последующего статистического анализа.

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

Пороговое значение $Q_0$ задаётся пользователем (`Q_0 > 0.0`). Значение по умолчанию — `100.0`. В функции `main()` дополнительно задаётся `setlocale(LC_NUMERIC, "C")`, поэтому дробные числа вводятся и выводятся с точкой.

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
$$X \rightarrow \mathrm{read\_value}() / \mathrm{read\_stream\_value}() \rightarrow \mathrm{calc\_Q}() \rightarrow Q \rightarrow \mathrm{check\_control}() \rightarrow \mathrm{get\_state}() \rightarrow \mathrm{STATE} \rightarrow \mathrm{q\_values}[] \rightarrow \mathrm{print\_statistics}()$$
```

При потоковой обработке файла или `stdin` данные считываются с помощью `fscanf()` в функции `read_stream_value()`, проверяются на допустимость значения и отсутствие лишних символов на строке, после чего передаются на обработку, а рассчитанные значения $Q$ сохраняются в массив `q_values`.

---

## КТ1: Модель и каркас программы

### Алгоритм

1. Начало.
2. Настройка локали (`setlocale(LC_ALL, "RUS")` и `setlocale(LC_NUMERIC, "C")`), вывод краткого приветствия и назначения программы в функции `main()`.
3. Вызов функции `calc_Q(double X)` для вычисления индикатора по формуле варианта:
   - если $0 \leq X < 50.0$, возвращается `1.5 * X + 5.0`;
   - если $50.0 \leq X < 100.0$, возвращается `X + 30.0`;
   - иначе ($X \geq 100.0$) возвращается `0.6 * X + 70.0`.
4. Считывание входного значения $X$ и проверка корректности ввода (`X >= 0.0` и конечность значения через `isfinite()`):
   - если данные корректны — вызов `calc_Q(X)` и вывод результата;
   - если нет — вывод сообщения об ошибке.
5. Конец.

### Алгоритм расчёта:

<img width="759" height="720" alt="{F3F9689C-24EF-4A54-8E07-5F484AF24C84}" src="https://github.com/user-attachments/assets/9b6b91be-4c7a-426c-a260-c749ec4384e9" />


[Алгоритм расчёта](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=01_calc_Q.drawio&dark=auto#R7VtLc6M4EP41XKZqUoAQ2MeQx+5hp2pSOezcthRQMDMCeYU8tvfXrwQSTzvGnrEhDqmEQt1SS6i/T91IwQB3yeY1JtgAD4Z5a9im/AV3YYwihhJRiEMD3Bu2HSASfP73c6mwhS5FCa60/zxJad2OtpZs/mBoufhCQ0yEJNwUjSwgK0hD4baQuHOrEERM91sTPMf/qe4s1S5axSHOGhU5pYTHy6YwoGmKA96QIcboulntlZJmr0sU4Y7gWTxsV/p3HPKFHh00K8WfOI4WumvHVJoXFPyIGF2lqkPDBq/5T6FOkDam6mcLFNJ1TdSdZz3bjFK+V1255A4TUvOv6sewH49vW04Dwyn/dXN215zqIeNbPfWiifCyKPjrRczx8xIFUrMWQBOyBU+IKFniVqCb3FFCWd5OzzLwM87oD1zTmPlPqdEOtW6gtEJTvquulCtcWsIpfjHOn4is1DiNe9OY38urbxpiQDNP34urn18fVCPMON7UnvftiauRC9MEc7YV5UUNbBAWdtc1ZALlF9WN46iy4p9WI8WLqLTc15mijvLn0W4HfdwueLCUt6IWIgQTmq9GwF9iFouhYtbWfa0Uh5GywXqRkeVM3c6GR9G3M0HE7ELEaUEEwAZELAsOiBGnD0bYgiYvq2z0S8O3/DldlMhhEZ5XEaHjRjR+PI+/vdnR/rZ1xBrE37CPv8UU8aZjEYmjVNwHolXOfDmRsYjbt0qRxGEom/sMC5ajl9yUdNqSxinPnxT6BryXtlacZrVFoYGNlKb4DSD1gYaly+qBrL1RxFGR4yzQ0BG7Bg2NBNUL8FrIGHQlcCdktPMLmOcX9sXw0Vo54HxM+PB6RQqZgONQeXjc0eIpf1BxZ0pDtvlJ/BURJA8bN2daF3ZlkbOm48uyziI1VgZx/OzqUwTLHDhHgG7L4YMyfT5FgtHkCNBsxgAw6Bul3iaaoDGaJMHTVcYBkB07V9eSJVS5ATAvmRzApsPbW0zl++UwDu+1t/g+HW7eiHeiVlroXdT1rbzQhaNy/bS/uB9FDPMVS4Xs6Uxo6QaGQxtPUOuHQUuvncZ3dQhxqw4b5LWeC7iXWyAOHD+49qALhOoch51Dvy4G6IoFqpbdhYWwoPMxyviCRjRF5KGS+s0IU9X5i9Klgsx3zPlWeVUmkU1AHQccnIa38rhT5rQEZVkcFMLHmJQI7ZlrEvSCiV+eXu4CdTEfHLEIq1kDXUSeBjCGCeLxz6Z/hkGLexpawISWQ2hxrhAt3mlocSa0HEKLd3G09LGtexBTg7Y1O2qD4Cgr1Wi/ytZGGT9trxk/bTDvi+YOsouB9pu2nAjlzJ2TNrOJNmeizezj0sbVaejV0mZ+Gm1mE20O0UbvGH5E3kCrtbkPnevijW1OvDkXb+yPyxuv/V+WV8cb6zTeeBNvDvLm8lsno+FN+/UGuvDKeGOfxhtrx070RJyJOPsStbJ8HHH22zd/i/0RExOcSMzpLGAi5hvEaWeC1xfRnBOJMx2LHCbO+z0Xyevs+S5Ro7P6QrReJ9fqj04LhWpQfbX6Pw== )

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

<img width="867" height="807" alt="{728DECB0-72FA-45E6-B948-F29BD45DA132}" src="https://github.com/user-attachments/assets/bfb99793-79a1-45ce-8322-968fd9c48449" />

[Алгоритм контроля и определения состояния]([https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=02_check_control_get_state.drawio&dark=auto#R7Zz9b+I2GMf/mkjbpFZxnBf4EWh7m9Te7tqTbvupcokLWU2MjLnC/vrZiZ034AjZheRCEELxaxw/n6/9YFsx4GSxeQ0INuCtYY4My5RfOPEDNGNoIQKBb8Abw7JWHHF8lcRbIilECxwnTud4+vY8pSFnlDzPMH+Ossts2Xp17YvNB4aW8wfqYyJi/E1cC3CGZlyzv41jBhDGETOm2wHSiKfgX3V/oMrN1oGPV7mMnFLCg2U+UrQ0xFOei0OM0fd8tldK8nddohneiXiaIrIb+zXw+Vw9heWl8b/jYDbXdwbuME55QdO3GaPrUN3PsKAZfeLkBdJ1qYjVHPn0PRO12826sxml/GByapEJJiRjbnUfw7o7vWzSCwyH/P9XZ+1Wp+6w4lvd86KIMLIIjN/nAcdPSzSVKe+CMxE35wsiQkBcCtjJhBLKRJhIU1z5iL39Ijr8LvoY1iS5/lXkXwmk37AuIZJeo0+Sou0Mri1Zu5DAvrwyXuEKZL64/d8QWav2GzemMbyRv2PTEA0dePpa/I6j31tVCDOON5l++H6HZjSH6QJzthXheQZCx4nrfU+BBdpe6jbQUTJUsoQqGSm5zJKayxpZ5FF2PhkHWAYHoY+lvBS5ECGY0GjUguMlZoFoKmbFtE9pwnGCNliPPTK8ii9la9tK1+fnILqz+dmsCSJzFyK7AJGdhwgAp0GK7DIUsTldvKxXP+2gEpld9ICLFrLBhEeZJATwrh4OvD2DyTEOhk1y4JThQHQRzxscCSuH4noqSkVjhuzIQDgCI5WwCHxfFh8zLMYH9BJVJUeIJQ1CHj2pMzacG1nXmtNVZjjJsRHSEFcArAwy4OA8ZKu5pxZE9NySQQQ6OUIs7QYqQhL3rhFC3J6QQ56KE3kq1tk4KYwkth45WsGJV4aTyMXHvrL0zzmrTDkjUR+IgAnqMb593CkFg/woAc0mrT+4SOvXNEWUsL5jtcn6wwv2Js1rwb75m1GrX6m1niXCzRMBYeFP6qBJv1JPRb3b0CbHsjBl2I0OGmDPOlmPSCs8S8d02gRKqRXQLjgXatdAeRdPX0Zfbp9H96PHh3pA2Ldq5eVJAHqtc6uLNEpCqcXPjjoazS5b2U4eBHvYKAil1i8vbe5o2L2wC7NGMos0g0i/tLkHkVa4F267QCm1wtlV9+Lr6PHjHx8/nM/BGORZgAUHw22WhYtZxdzHwsc/Hx9G942h4NitQqHUkma/0b5ndXQS9ZE6ANXMZnvBW/Wa/dtSan20E0d4RuqojvzN+hpuTSiUOLzjFlDwmkRBNw77OyfpdtmgazZVuaxdXEQNTypIGZ/TGQ0RuU1jx/lpKs1zT+lSofQP5nyrrCqd1Txop4GDQ38kzxBK35mg1SqYxpF3AUnILem7EvSCyTg5E5gpok4Favw4YjOseg3uElkNMIYJ4sG3vH2aoQVUowX2tByjxe4gLVY1WuyelmO0eGenpUzd+g6ia9A2U49aiDiplrS1n2RpI900KnjlFrTK0rxDdtzQct0WCSHpuTplA3vZ1CSbweXKxinstXZPNnY12Xi9bI7JZni5sinONtB1qsjmYP02gD+i/hbL0qkmy0Evy16WB2VTnM16WZ4qS7eaLIe9LI/JUh8PukRdJrvc+lSG1TXdeL1u6tLN+RdMW6Ob4vH57ulmUE03oF86Pi4c93KFYxeE4+gBujPCGfbCqU04F7yM7hYPUndNOPr5ThZOv7V9XDgXvJBe/Ivjdc1VgxU3+bUb0gtHC0f0Ftv+JZ/t2tHBv9WjRoGbTS60VaGzC06hfWVeA6CPRjXzMqGKRwZAv4vTD9rfGbSL3k73Bu2KhwZAv89yXDjn32j5UQNtlOfAGwc1nemrH7N5olT9esk4QRVIX0/5Hw==](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=03_process_file_stream.drawio&dark=auto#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))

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

Модуль мониторинга линии розлива по показаниям расхода жидкости $X$ (мл/с) с поддержкой ручного ввода, потоковой обработки записей из текстового файла или `stdin` и интерактивным меню управления.

### 1. Интерактивное меню (`do ... while` + `switch`)

- `1` — ручной ввод данных и полный расчёт по каждому измерению;
- `2` — чтение из файла и вывод всех корректных записей;
- `3` — чтение из файла и вывод только записей с $Q < Q_0$;
- `4` — чтение данных из стандартного потока ввода (`stdin`);
- `5` — выбор файла (по умолчанию `data.txt` или указание собственного, ввод ограничен `scanf("%127s", filename)`) и настройка порога $Q_0$;
- `0` — выход из программы.

### 2. Ручной ввод данных (`run_manual`)

- принимает массив `q_values[]` и указатель на количество элементов `n`, возвращает `1` при успешном завершении или `0` при ошибке;
- запрашивает количество показаний (`1...MAX_N`);
- запрашивает пороговое значение $Q_0$ через `read_value` и проверяет $Q_0 > 0.0$;
- последовательно считывает показания расхода через `read_value`;
- вычисляет значение $Q$ для каждого измерения, проверяет порог и определяет состояние процесса;
- сохраняет рассчитанные значения $Q$ в массив `q_values` (при `*n < MAX_N`) и увеличивает `*n`;
- выводит результаты обработки через `print_measurement`, подсчитывает максимальную серию ниже $Q_0$ через `update_streak`, а в конце выводит `max_streak` и количество сохранённых значений `Q`.

### 3. Потоковое чтение и обработка (`read_stream_value` + `run_file_stream` + `process_file`)

- функция `process_file()` открывает файл, вызывает `run_file_stream()`, закрывает файл и возвращает `1` при успехе или `0`, если файл не удалось открыть;
- чтение из файла или `stdin` выполняется потоково через `fscanf()` в функции `read_stream_value`;
- проверяется отсутствие лишних непробельных символов на текущей строке до `\n` и допустимость значения через `is_valid_value`;
- некорректные записи и отрицательные/неконечные значения расхода пропускаются с выводом сообщения об ошибке;
- для каждой корректной записи последовательно выполняется: считывание $X \rightarrow$ вычисление $Q \rightarrow$ проверка порога $\rightarrow$ определение состояния $\rightarrow$ обновление серий $\rightarrow$ сохранение $Q$ в `q_values` (при заполнении массива выводится предупреждение через флаг `capacity_message`) $\rightarrow$ вывод результата;
- после завершения чтения выводятся `max_streak` и количество сохранённых значений `Q`.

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
- отсутствие корректных записей в файле (`*n == 0`);
- переполнение массива `q_values` при количестве корректных записей больше `MAX_N` (`100`).

### 6. Чтение из стандартного потока

Ввод показаний через `stdin` с выбором режима вывода (все корректные записи или только записи с $Q < Q_0$). После завершения ввода (`Ctrl+Z` в Windows или `Ctrl+D` в Linux) выполняется статистическая обработка и вызывается `clearerr(stdin)`.

### Алгоритм потоковой обработки файла:

<img width="794" height="854" alt="{2FBD5B19-6AEE-40AF-859D-4A4A22EA2A70}" src="https://github.com/user-attachments/assets/9d0d4b7d-fad0-485e-9dde-e6c731d96d59" />


[Алгоритм потоковой обработки файла](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=03_process_file_stream_compact.drawio&dark=auto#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)

---

## КТ4: Статистическая обработка последовательности

После завершения мониторинга (ручного ввода, чтения файла или `stdin`) в `main()` вызывается функция `print_statistics(q_values, n)`. Все статистические характеристики рассчитываются **по массиву рассчитанных значений индикатора $Q$** (`q_values`), а не по исходным показаниям расхода $X$.

### 1. Статистические характеристики и функции

| Показатель | Функция | Формула / поведение |
| :--- | :--- | :--- |
| Среднее арифметическое | `calc_mean(data, n)` | $\overline{Q} = \frac{1}{n}\sum_{i=1}^{n}Q_i$ (или `NAN`, если `n <= 0`) |
| Минимум | `calc_min(data, n)` | $Q_{\min} = \min(Q_1, \dots, Q_n)$ (или `NAN`, если `n <= 0`) |
| Максимум | `calc_max(data, n)` | $Q_{\max} = \max(Q_1, \dots, Q_n)$ (или `NAN`, если `n <= 0`) |
| Размах | `calc_range(data, n)` | $R = Q_{\max} - Q_{\min}$ (или `NAN`, если `n <= 0`) |
| Дисперсия | `calc_variance(data, n)` | $D = \frac{1}{n}\sum_{i=1}^{n}(Q_i - \overline{Q})^2$ (или `NAN`, если `n <= 0`) |
| Количество смен направления | `count_direction_changes(data, n)` | Число переходов между ростом (`1`) и убыванием (`-1`) (или `-1`, если `n <= 0`) |

Равные соседние значения (`direction = 0`) не считаются сменой направления и не изменяют `previous_direction`.

### 2. Последовательность обработки

1. Считывание и проверка входного значения $X$.
2. Вычисление $Q = \mathrm{calc\_Q}(X)$, проверка порога и определение состояния.
3. Обновление текущей и максимальной серии значений ниже $Q_0$ (`update_streak`).
4. Сохранение значения $Q$ в массив `q_values` (не более `MAX_N = 100` элементов).
5. После завершения мониторинга — вызов `print_statistics(q_values, n)`, который выводит количество элементов, среднее значение, минимум, максимум, размах, дисперсию и количество смен направления.

### 3. Пример расчёта статистики

Пусть в массиве `q_values` сохранены значения:

$$Q = (2,\ 5,\ 8,\ 4,\ 1,\ 3)$$

- Количество значений: $n = 6$
- Среднее арифметическое: $\overline{Q} = \frac{2+5+8+4+1+3}{6} = \frac{23}{6} \approx 3.83$
- Минимум и максимум: $Q_{\min} = 1.00,\ Q_{\max} = 8.00$
- Размах: $R = 8.00 - 1.00 = 7.00$
- Дисперсия: $D = \frac{(2-3.8333)^2 + (5-3.8333)^2 + (8-3.8333)^2 + (4-3.8333)^2 + (1-3.8333)^2 + (3-3.8333)^2}{6} \approx 5.14$
- Смены направления: $(2 \rightarrow 5 \rightarrow 8)$ возрастание, $(8 \rightarrow 4 \rightarrow 1)$ убывание, $(1 \rightarrow 3)$ возрастание — итого `2` смены.

| Статистический показатель | Результат |
| :--- | :---: |
| Количество значений | 6 |
| Среднее арифметическое | 3.83 |
| Минимальное значение | 1.00 |
| Максимальное значение | 8.00 |
| Размах | 7.00 |
| Дисперсия | 5.14 |
| Количество смен направления | 2 |

---

## Пример работы программы

### Главное меню 
<img width="506" height="177" alt="{9E2DEF11-7C64-44A2-A988-F7E330210AAC}" src="https://github.com/user-attachments/assets/11e104d4-2383-4a5d-b3d1-c3a58d8eaa0e" />

### Ручной ввод и полный расчёт

<img width="627" height="326" alt="{8425BB03-5810-4F6D-B8BC-853DADFBE942}" src="https://github.com/user-attachments/assets/2a5333c2-f89d-4307-a0e6-a5a5dd6df2e3" />

### Чтение из файла: вывести все записи

<img width="602" height="398" alt="{F3E37DCD-1819-4D50-831D-C6F1A2CF1BEB}" src="https://github.com/user-attachments/assets/9c8d30e5-05bc-48e3-ab34-ef4621c7c694" />

### Чтение из файла: вывести только ниже порога Q0

<img width="604" height="338" alt="{B480B44A-68F2-49CA-9CD1-1CD7A8758DDF}" src="https://github.com/user-attachments/assets/cf2ebcf2-18ab-4535-af58-1482f536e49e" />

### Чтение из стандартного потока

<img width="606" height="550" alt="{9DE575F0-DC33-43E2-8599-EBA845762B45}" src="https://github.com/user-attachments/assets/4884da33-99a4-4b6b-8e95-fddf3f72f7a6" />
<img width="618" height="596" alt="{0E9F3CC3-4E75-4B7C-A955-C321CEF74719}" src="https://github.com/user-attachments/assets/aa7c65e2-9ccd-457d-827c-f7aca6ce5025" />

### Настроить файл и порог Q0

<img width="508" height="110" alt="{AADC2ECA-F2CA-4363-8C76-ABC60ED2E8F3}" src="https://github.com/user-attachments/assets/5427f92b-c64d-44f6-ab90-150edd131e80" />
