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

<img width="867" height="807" alt="{728DECB0-72FA-45E6-B948-F29BD45DA132}" src="https://github.com/user-attachments/assets/bfb99793-79a1-45ce-8322-968fd9c48449" />

[Алгоритм расчёта](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=03_process_file_stream.drawio&dark=auto#R7Zxbc6M2FIB/DTPZh80gcfVjnEv70O20sw/NPnmIUWwajByMN3Z/fSWQAAnHxmxsEaydDAuSEFj6zoWjA4Z1u9g8RzEyrHvDvDGgSf+s2zAKZmmwIAdRaFh3BoSrLEXB4mtZAUldEixQUbtM8RStVhPa1SRdJ8VOcQ5tW++dX2Ox+S0NlvNvOEQxKQk3RVcQwFHRfbgtSgAATlEyS/ntgKrge/QfuwtgstJ1FKKV0DDDOM6ipVg4xUmCpplQFqQpfhObPeNYvOoymKFGwfdpEDdL/4nCbM7vzjGrit9RNJvzS9smq3kKpi+zFK8TdkEDWs/5v6J6EfDOWPvVPAjxW62oOdB8uFOMs3erqzm5RXFcm3Z2HQM+HH9uOQwpSrJf7w42u2NXWGVbPvTkFDLL5GD8No8y9H0ZTGnNGyGNlM2zRUyOANklgMa3OMZpfh4fZWtMmMUvqFZj5v/KGj6h4NqhveAk29WWljMuAZmUcXGfP4N4ze7TuDON0R3djk2D3JDv8X2yHefbe3YSSjO0qf3e/QNXky6EFyhLt+R4XoPN9ot+32pkcsHhIugzeWMCCNlhwORiVvbcdjJJGzafR0+71Wbac5FB9Ayz91Of5D+U7OXNqRpap/S3FeryRa5dBJt3aqYB+YlRtp0siOqlKqmqPwk5TpMcOBLJASORnJFKcuw25BANuqS7pFUQxyjGuXmzxkuURuRWUSrX/VVVHAZtg7h5oscrtuurh3CVBdl6VRJD8AqZuZ7kra6elwa8zcfWDRb0dxXbzZcTsQUbbFmSVgKSVgK+qRAup5VamuPFExnmvqskgQauYh5OM9Oe27Q/tmR/PFO0P67KmXbbzDQZokyc0iCOZgnZn5KzcmVBBzIiTuINq1hEYUhPH6eIKIbgKe+KTtcSR0mW/1JnbDh3tK91hlc1PSJQkeAE7UGoDRSAH7MfBN51WWzmppwEDWg2lYAjkGFDyTPxVBoYT5MhO7NO7szCs/EhaQ7LFvmwLFchH/6wbcRX0CcjYbkqVcFIq4LeGglLqaPIvViNRm+thG0DlYDsiJPp59Q6NPc5Ln6OTrEF+faG6RkrH2+6X+JV1hbnmnxbr80RrM4q2jzwruoBuQd+adIA5Ntb3uyh1vN9rcTKt6PaFe9OqRV3xWagSL0tPT9bSn1n0Cqc+5nieq8GZNEUoqSnk7+vNl9YnC5L46pujqYvkynpLMXx1WsRZHk1WVPqZFVxvBmiQUFSUm93EnzcHfh4Ij7QlJSmWnxahYUvVGmulyGBhkWNrwr8dsTy5LjzjiZV8PlUcT+7Cd6BmLKjFrxWUeXP8lCX1Kc8zgol9O3mcfJnnx7tXKXxP9Aq1HspDrziZzsoPdu5apWBjg337dlOfvhXDEirEPGn8nKL9cEV4S+hAELmq74WtoMYlHH+dyZnAbji9ANOCJt+T+30DyoC/E6+QT79510v9MVJl+M5ntKoP9Cx4P74Cw43DxwNR6U+4Per0eiNv2BJYQ21BmNXzqQOa+y3P9AEp4HHgk3L44j02FJswue5d2roaRdT/STuBk7i7eSJEPxmCI4GOfBu6Z8QWWUgnMoL4R5HPU5liixAydT4Spcd2+XNXoqpUR21kNNiebxdDRqtQpiXgkYvvBDbkQBRa0daRTwv1AtZpoRl4oIEq3WKFmR8rvJpLNbniv+qFZd89e5USyc71uzkQDonj2OlNB+/XSbtZ3FPnlGa4vTqefnlrKEPS5xhV35VR+lSic6I7ZHT4XNUepEr3S4Z9lLQ6IXT4YE+JQS1S6G9UKejVRocbGak+Xlh8Xppme5WT0fza83KRLf7WuN78RJncmSAK+kyOdnbVokqV6zDcGT4+6gsvNIjZ8bms65mllvFYi/FYvXMmSmTWdWg0SrQeilo9NKZUZslaOn01APOzPueBhRT+ZkDA2pt7BpwRWO3lqAPeQ9HvQBA9sf51uGn73kBoOxkdBrcd6VjS6sNvguvJeJtlVkPlv7awvvEi9/w4B53ciJ3ekeWlJQwUybU9iJJzmoVbv5UX/a5qWmrunl0TzPlLb7p40pLUJ5rq5xyNhAobHxJq8kAXqdT1go2sSA9cBcFp9kcz3ASxPdV6VjMrqza/IHxkiHzL8qyLZtV6leJQB0HDkrCG/oNMermxcFqFU2LwocoLglt6X7FwROKx+UnwXZBXYxHFqQzxLMWmkR2AyxFcZBFP8X5UUOL140WS9NyiBZ7gLT43WixNS2HaHEGSMuoGy2OpuUQLXy9d0i48KiDxuXDcfEHSAvoRouvaTlEC/9qxhlxadM3vwIZm2Bb64fFb4/qpbrbv+jZRvVSA3+c58Fw02qLcwPt4kbbDVsuCeXInVJuYDe5ATvCBlpwVHv8vZUbaLoDkxtL25tT2Rt4drlpw+Wv4WJ3VLM6DHeYlwHG4XjSzdG86EDcYV4GGImzO0b5gQ7FHebFu1w/rlwL58uXI39gflzHBQ8tOC0E5/xxpt4Ijm05Axecjms/QD8BSYJDRivdPtLfxi5ODn+wn5of3G2Eoy0/2kTZI7sduv+j6oIcVSfRA35OU0jhaaN7TBy+mtfA46l6ajykjqtP3PprXvcsP53/ib03il72kHz+fvFxiv7d/i35Wwfd+u+vIeHf+dCG5JcNCTMI5hEGoavxObsSYOJgXltw3xtJvdELstx6nj0wue244ror4VTL7aMgqz9qbl1rR+4s8kccOde3PoMAOtKLjNowHyvgHZeGOYhawPd4zAPM73M6LonqjC2dSnCEngWm/7GK3HPO2v/gUiGcjmvb2k5oud8jNo70mvEImh8qlnL/Wq/0Ta90zIHgyfBar+zxP/nr1BeoWEb8wYYLztCW5pyur3xqwTkoOPzjKIN6cOuYA8GViOalV7z0VtHa/PjDHCDzI/rvsSLvmGPBodOCuUcwz5813B/BdEXBdMyheUAdkz204LQQnAGmT/OP9BzNi0637yMvvVW07gevQcoeUMf++6vI3Y5JBpZOzz4smJ93DTJvk2Kc7WjB6UyD5fwbDpHYS14bRkHxNby8gp3wHFEIaMn/)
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

[Алгоритм контроля и определения состояния](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&title=02_check_control_get_state.drawio&dark=auto#R7Zz9b+I2GMf/mkjbpFZxnBf4EWh7m9Te7tqTbvupcokLWU2MjLnC/vrZiZ034AjZheRCEELxaxw/n6/9YFsx4GSxeQ0INuCtYY4My5RfOPEDNGNoIQKBb8Abw7JWHHF8lcRbIilECxwnTud4+vY8pSFnlDzPMH+Ossts2Xp17YvNB4aW8wfqYyJi/E1cC3CGZlyzv41jBhDGETOm2wHSiKfgX3V/oMrN1oGPV7mMnFLCg2U+UrQ0xFOei0OM0fd8tldK8nddohneiXiaIrIb+zXw+Vw9heWl8b/jYDbXdwbuME55QdO3GaPrUN3PsKAZfeLkBdJ1qYjVHPn0PRO12826sxml/GByapEJJiRjbnUfw7o7vWzSCwyH/P9XZ+1Wp+6w4lvd86KIMLIIjN/nAcdPSzSVKe+CMxE35wsiQkBcCtjJhBLKRJhIU1z5iL39Ijr8LvoY1iS5/lXkXwmk37AuIZJeo0+Sou0Mri1Zu5DAvrwyXuEKZL64/d8QWav2GzemMbyRv2PTEA0dePpa/I6j31tVCDOON5l++H6HZjSH6QJzthXheQZCx4nrfU+BBdpe6jbQUTJUsoQqGSm5zJKayxpZ5FF2PhkHWAYHoY+lvBS5ECGY0GjUguMlZoFoKmbFtE9pwnGCNliPPTK8ii9la9tK1+fnILqz+dmsCSJzFyK7AJGdhwgAp0GK7DIUsTldvKxXP+2gEpld9ICLFrLBhEeZJATwrh4OvD2DyTEOhk1y4JThQHQRzxscCSuH4noqSkVjhuzIQDgCI5WwCHxfFh8zLMYH9BJVJUeIJQ1CHj2pMzacG1nXmtNVZjjJsRHSEFcArAwy4OA8ZKu5pxZE9NySQQQ6OUIs7QYqQhL3rhFC3J6QQ56KE3kq1tk4KYwkth45WsGJV4aTyMXHvrL0zzmrTDkjUR+IgAnqMb593CkFg/woAc0mrT+4SOvXNEWUsL5jtcn6wwv2Js1rwb75m1GrX6m1niXCzRMBYeFP6qBJv1JPRb3b0CbHsjBl2I0OGmDPOlmPSCs8S8d02gRKqRXQLjgXatdAeRdPX0Zfbp9H96PHh3pA2Ldq5eVJAHqtc6uLNEpCqcXPjjoazS5b2U4eBHvYKAil1i8vbe5o2L2wC7NGMos0g0i/tLkHkVa4F267QCm1wtlV9+Lr6PHjHx8/nM/BGORZgAUHw22WhYtZxdzHwsc/Hx9G942h4NitQqHUkma/0b5ndXQS9ZE6ANXMZnvBW/Wa/dtSan20E0d4RuqojvzN+hpuTSiUOLzjFlDwmkRBNw77OyfpdtmgazZVuaxdXEQNTypIGZ/TGQ0RuU1jx/lpKs1zT+lSofQP5nyrrCqd1Txop4GDQ38kzxBK35mg1SqYxpF3AUnILem7EvSCyTg5E5gpok4Favw4YjOseg3uElkNMIYJ4sG3vH2aoQVUowX2tByjxe4gLVY1WuyelmO0eGenpUzd+g6ia9A2U49aiDiplrS1n2RpI900KnjlFrTK0rxDdtzQct0WCSHpuTplA3vZ1CSbweXKxinstXZPNnY12Xi9bI7JZni5sinONtB1qsjmYP02gD+i/hbL0qkmy0Evy16WB2VTnM16WZ4qS7eaLIe9LI/JUh8PukRdJrvc+lSG1TXdeL1u6tLN+RdMW6Ob4vH57ulmUE03oF86Pi4c93KFYxeE4+gBujPCGfbCqU04F7yM7hYPUndNOPr5ThZOv7V9XDgXvJBe/Ivjdc1VgxU3+bUb0gtHC0f0Ftv+JZ/t2tHBv9WjRoGbTS60VaGzC06hfWVeA6CPRjXzMqGKRwZAv4vTD9rfGbSL3k73Bu2KhwZAv89yXDjn32j5UQNtlOfAGwc1nemrH7N5olT9esk4QRVIX0/5Hw==)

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

<img width="646" height="828" alt="{4ECF7E55-37EF-4A35-98B4-E9C8B2D9441A}" src="https://github.com/user-attachments/assets/585e87ad-29ee-4314-8e5d-1583a61e270c" />

[Алгоритм потоковой обработки файла](https://viewer.diagrams.net/?tags=%7B%7D&lightbox=1&viewer-ui=classic&highlight=0000ff&edit=_blank&layers=1&nav=1&dark=auto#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)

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
