#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include "common.h"

#define MAX_INPUT 256

int main()
{
    char input[MAX_INPUT];
    int command;
    float arg1, arg2;
    int argInt;

    printf("=== Программа #1: Статическая линковка с библиотекой ===\n");
    printf("Используется: implementation1.dll (скомпилирована на этапе линковки)\n\n");
    printf("Доступные команды:\n");
    printf("  1 <A> <deltaX> - Вычислить производную cos(x) в точке A\n");
    printf("  2 <K>          - Вычислить значение Pi используя K итераций\n");
    printf("  exit           - Выход из программы\n\n");

    while (1)
    {
        printf("Введите команду: ");
        if (!fgets(input, MAX_INPUT, stdin))
        {
            break;
        }

        // Удаление символа новой строки и возврата каретки
        input[strcspn(input, "\r\n")] = 0;

        // Удаление начальных и конечных пробелов
        char *trimmed = input;
        while (*trimmed == ' ' || *trimmed == '\t')
            trimmed++;

        // Пропуск пустых строк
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

        // Парсинг команды
        if (sscanf(trimmed, "%d", &command) != 1)
        {
            printf("Ошибка: неверный формат команды\n");
            continue;
        }

        switch (command)
        {
        case 1:
            if (sscanf(trimmed, "%d %f %f", &command, &arg1, &arg2) != 3)
            {
                printf("Ошибка: необходимо указать два аргумента (A и deltaX)\n");
                printf("Пример: 1 1.5708 0.001\n");
            }
            else
            {
                if (arg2 == 0)
                {
                    printf("Ошибка: deltaX не может быть равен 0\n");
                }
                else
                {
                    float result = Derivative(arg1, arg2);
                    printf("Результат: Derivative(%.6f, %.6f) = %.6f\n", arg1, arg2, result);
                    printf("(Теоретическое значение -sin(%.6f) = %.6f)\n",
                           arg1, -sinf(arg1));
                }
            }
            break;

        case 2:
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
                    float result = Pi(argInt);
                    printf("Результат: Pi(%d) = %.10f\n", argInt, result);
                    printf("(Точное значение Pi = %.10f, погрешность = %.10f)\n",
                           3.14159265358979323846f,
                           fabsf(result - 3.14159265358979323846f));
                }
            }
            break;

        default:
            printf("Ошибка: неизвестная команда %d\n", command);
            printf("Доступные команды: 1 (Derivative) и 2 (Pi)\n");
            break;
        }

        printf("\n");
    }

    return 0;
}
