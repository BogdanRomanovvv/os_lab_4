#include "common.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Реализация 1: f'(x) = (f(A + deltaX) – f(A))/deltaX
float Derivative(float A, float deltaX)
{
    float f_A_plus_deltaX = cosf(A + deltaX);
    float f_A = cosf(A);
    return (f_A_plus_deltaX - f_A) / deltaX;
}

// Реализация 1: Ряд Лейбница
// Pi/4 = 1 - 1/3 + 1/5 - 1/7 + 1/9 - ...
float Pi(int K)
{
    if (K <= 0)
        return 0.0f;

    float sum = 0.0f;
    for (int i = 0; i < K; i++)
    {
        float term = 1.0f / (2 * i + 1);
        if (i % 2 == 0)
        {
            sum += term;
        }
        else
        {
            sum -= term;
        }
    }
    return sum * 4.0f;
}
