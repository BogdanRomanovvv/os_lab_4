// Подключаем стандартную библиотеку ввода-вывода (printf, fgets)
#include <stdio.h>

// Подключаем стандартную библиотеку работы с памятью (malloc, free)
#include <stdlib.h>

// Библиотека для работы со строками (strcpy, strlen, strcmp)
#include <string.h>

// Подключаем библиотеку динамической загрузки (dlopen, dlsym, dlclose)
#include <dlfcn.h>

// Подключаем библиотеку математики (sinf, cosf, fabsf)
#include <math.h>

// Максимальная длина пользовательского ввода
#define MAX_INPUT 256

// Определяем тип функции Derivative: принимает float, float, возвращает float
typedef float (*DerivativeFunc)(float, float);

// Определяем тип функции Pi: принимает int, возвращает float
typedef float (*PiFunc)(int);

// Структура, представляющая загруженную библиотеку и её функции
typedef struct
{
    // handle — указатель на загруженный .so через dlopen
    void *handle;

    // Указатель на функцию Derivative в библиотеке
    DerivativeFunc Derivative;

    // Указатель на функцию Pi в библиотеке
    PiFunc Pi;

    // Человекочитаемое имя библиотеки
    char name[128];

} Library;

// Функция загрузки библиотеки .so
int loadLibrary(Library *lib, const char *soPath, const char *name)
{
    // Пытаемся загрузить .so с "ленивой" линковкой
    lib->handle = dlopen(soPath, RTLD_LAZY);

    // Если dlopen вернул NULL — библиотека не загрузилась
    if (!lib->handle)
    {
        // Сообщаем путь библиотеки
        printf("Ошибка: не удалось загрузить библиотеку %s\n", soPath);

        // Выводим текст ошибки из dlerror()
        printf("Ошибка dlopen: %s\n", dlerror());
        return 0;
    }

    // Сбрасываем возможные предыдущие ошибки dlsym
    dlerror();

    // Получаем адрес функции Derivative из библиотеки
    lib->Derivative = (DerivativeFunc)dlsym(lib->handle, "Derivative");

    // Проверяем, произошла ли ошибка при dlsym
    char *error = dlerror();
    if (error != NULL)
    {
        // Сообщаем, что функция не найдена
        printf("Ошибка: не удалось найти функцию Derivative в %s\n", soPath);

        // Печатаем текст ошибки
        printf("Ошибка dlsym: %s\n", error);

        // Закрываем библиотеку
        dlclose(lib->handle);
        return 0;
    }

    // Получаем адрес функции Pi из библиотеки
    lib->Pi = (PiFunc)dlsym(lib->handle, "Pi");

    // Опять проверяем ошибку
    error = dlerror();
    if (error != NULL)
    {
        printf("Ошибка: не удалось найти функцию Pi в %s\n", soPath);
        printf("Ошибка dlsym: %s\n", error);

        dlclose(lib->handle);
        return 0;
    }

    // Копируем имя библиотеки в структуру
    strncpy(lib->name, name, sizeof(lib->name) - 1);

    // Гарантируем, что строка закончена нулём
    lib->name[sizeof(lib->name) - 1] = '\0';

    // Сообщаем, что всё прошло успешно
    printf("Успешно загружена библиотека: %s\n", name);

    return 1;
}

// Функция выгрузки библиотеки
void unloadLibrary(Library *lib)
{
    // Проверяем, загружена ли библиотека
    if (lib->handle)
    {
        // Закрываем библиотеку
        dlclose(lib->handle);

        // Обнуляем handle, чтобы не использовать мусор
        lib->handle = NULL;

        // Также обнуляем указатели на функции
        lib->Derivative = NULL;
        lib->Pi = NULL;
    }
}

int main()
{
    // Создаём две структуры для двух библиотек
    Library lib1, lib2;

    // Указатель на текущую библиотеку
    Library *currentLib = NULL;

    // Буфер ввода
    char input[MAX_INPUT];

    // Команда пользователя
    int command;

    // Аргументы для производной
    float arg1, arg2;

    // Аргумент для функции Pi
    int argInt;

    // Приветственный текст
    printf("=== Программа #2: Динамическая загрузка библиотек ===\n\n");

    // Пытаемся загрузить первую библиотеку
    if (!loadLibrary(&lib1, "./implementation1.so", "Implementation 1 (Ряд Лейбница, односторонняя производная)"))
    {
        return 1;
    }

    // Пытаемся загрузить вторую библиотеку
    if (!loadLibrary(&lib2, "./implementation2.so", "Implementation 2 (Формула Валлиса, центральная производная)"))
    {
        // Если вторая не загрузилась — выгружаем первую
        unloadLibrary(&lib1);
        return 1;
    }

    // По умолчанию активна первая библиотека
    currentLib = &lib1;

    printf("\nТекущая библиотека: %s\n\n", currentLib->name);

    // Печатаем список доступных команд
    printf("Доступные команды:\n");
    printf("  0              - Переключить библиотеку\n");
    printf("  1 <A> <deltaX> - Вычислить производную cos(x) в точке A\n");
    printf("  2 <K>          - Вычислить значение Pi используя K итераций\n");
    printf("  exit           - Выход из программы\n\n");

    // Основной цикл программы
    while (1)
    {
        printf("Введите команду: ");

        // Читаем строку
        if (!fgets(input, MAX_INPUT, stdin))
        {
            break;
        }

        // Удаляем символы \r и \n
        input[strcspn(input, "\r\n")] = 0;

        // Убираем начальные пробелы
        char *trimmed = input;
        while (*trimmed == ' ' || *trimmed == '\t')
            trimmed++;

        // Если строка пустая — пропускаем
        if (strlen(trimmed) == 0)
        {
            continue;
        }

        // Проверка на выход
        if (strcmp(trimmed, "exit") == 0)
        {
            printf("Выход из программы.\n");
            break;
        }

        // Пытаемся считать только команду
        if (sscanf(trimmed, "%d", &command) != 1)
        {
            printf("Ошибка: неверный формат команды\n");
            continue;
        }

        // Обрабатываем команду
        switch (command)
        {
        case 0:
            // Переключаем библиотеку
            if (currentLib == &lib1)
            {
                currentLib = &lib2;
            }
            else
            {
                currentLib = &lib1;
            }
            printf("Переключено на: %s\n", currentLib->name);
            break;

        case 1:
            // Чтение двух чисел после команды
            if (sscanf(trimmed, "%d %f %f", &command, &arg1, &arg2) != 3)
            {
                printf("Ошибка: необходимо указать два аргумента (A и deltaX)\n");
                printf("Пример: 1 1.5708 0.001\n");
            }
            else
            {
                // Проверка deltaX ≠ 0
                if (arg2 == 0)
                {
                    printf("Ошибка: deltaX не может быть равен 0\n");
                }
                else
                {
                    // Вызываем загруженную функцию Derivative
                    float result = currentLib->Derivative(arg1, arg2);

                    printf("Результат [%s]: Derivative(%.6f, %.6f) = %.6f\n",
                           currentLib->name, arg1, arg2, result);

                    // Выводим теоретическое значение
                    printf("(Теоретическое значение -sin(%.6f) = %.6f)\n",
                           arg1, -sinf(arg1));
                }
            }
            break;

        case 2:
            // Чтение одного числа после команды
            if (sscanf(trimmed, "%d %d", &command, &argInt) != 2)
            {
                printf("Ошибка: необходимо указать один аргумент (K)\n");
                printf("Пример: 2 1000\n");
            }
            else
            {
                if (argInt <= 0)
                {
                    printf("Ошибка: K должно быть положительным числом\n");
                }
                else
                {
                    // Вызываем загруженную функцию Pi
                    float result = currentLib->Pi(argInt);

                    printf("Результат [%s]: Pi(%d) = %.10f\n",
                           currentLib->name, argInt, result);

                    printf("(Точное значение Pi = %.10f, погрешность = %.10f)\n",
                           3.14159265358979323846f,
                           fabsf(result - 3.14159265358979323846f));
                }
            }
            break;

        default:
            printf("Ошибка: неизвестная команда %d\n", command);
            printf("Доступные команды: 0 (переключить), 1 (Derivative) и 2 (Pi)\n");
            break;
        }

        // Пустая строка для красоты
        printf("\n");
    }

    // Выгружаем обе библиотеки перед выходом
    unloadLibrary(&lib1);
    unloadLibrary(&lib2);

    return 0;
}
