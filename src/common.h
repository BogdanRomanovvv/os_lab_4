#ifndef COMMON_H
#define COMMON_H

#ifdef _WIN32
#ifdef BUILD_DLL
#define DLL_EXPORT __declspec(dllexport)
#else
#define DLL_EXPORT __declspec(dllimport)
#endif
#else
#define DLL_EXPORT
#endif

#ifdef __cplusplus
extern "C"
{
#endif

    // Контракт 1: Расчет производной функции cos(x) в точке A с приращением deltaX
    DLL_EXPORT float Derivative(float A, float deltaX);

    // Контракт 2: Расчет значения числа Пи при заданной длине ряда (K)
    DLL_EXPORT float Pi(int K);

#ifdef __cplusplus
}
#endif

#endif // COMMON_H
