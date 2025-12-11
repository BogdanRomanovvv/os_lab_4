#include "common.h"
#include <math.h>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// Реализация 2: f'(x) = (f(A + deltaX) – f(A - deltaX))/(2*deltaX)
float Derivative(float A, float deltaX)
{
    float f_A_plus_deltaX = cosf(A + deltaX);
    float f_A_minus_deltaX = cosf(A - deltaX);
    return (f_A_plus_deltaX - f_A_minus_deltaX) / (2.0f * deltaX);
}

// Реализация 2: Формула Валлиса
// Pi/2 = (2*2)/(1*3) * (4*4)/(3*5) * (6*6)/(5*7) * ...
float Pi(int K)
{
    if (K <= 0)
        return 0.0f;

    float product = 1.0f;
    for (int i = 1; i <= K; i++)
    {
        float numerator = (2.0f * i) * (2.0f * i);
        float denominator = (2.0f * i - 1.0f) * (2.0f * i + 1.0f);
        product *= (numerator / denominator);
    }
    return product * 2.0f;
}
