#define _USE_MATH_DEFINES 
#include <stdio.h>
#include <locale.h>
#include <math.h>

float perevod(float x);
float poick(double start1, double end1, double y);
float proiz(float x);
float table(float start, float end, float step);
float integral(double a, double b, int n);

int main()
{
    setlocale(LC_ALL, "RUS");
    int vibor;
    do
    {
        printf("+++++++++++++++++++++++ ФУНКЦИЯ  +++++++++++++++++++++\n");
        printf("+             ___                                    + \n");
        printf("+            |                                       + \n");
        printf("+            |   |x| - 1,      x < -3                + \n");
        printf("+            |                                       + \n");
        printf("+            |                                       + \n");
        printf("+            |   cos(x) - 1,                         + \n");
        printf("+            |   ----------     -3 <= x < -1         + \n");
        printf("+            |       x^2                             + \n");
        printf("+            |                                       + \n");
        printf("+            |                                       + \n");
        printf("+            |   x^3 + 1                             + \n");
        printf("+            |   -------,       -1 <= x < 2          + \n");
        printf("+    f(x) =  |    x + 1                              + \n");
        printf("+            |                                       + \n");
        printf("+            |                                       + \n");
        printf("+            |     __5                               +\n");
        printf("+            |     \\     ___x^n___                   +\n");
        printf("+            |     /      e^x - 1      x >= 2        +\n");
        printf("+            |     -- n=0                            +\n");
        printf("+            |___                                    +\n");
        printf("+                                                    +\n");
        printf("++++++++++++++++++++++++++++++++++++++++++++++++++++++\n");

        printf("\n=========================== МЕНЮ ===========================\n");
        printf("+  Выберете нуный пункт и нажмите соответствующую цифру    +\n");
        printf("+  1. Значение f(x) в точке x                              +\n");
        printf("+  2. Таблица на интервале                                 +\n");
        printf("+  3. Интеграл методом прямоугольников                     +\n");
        printf("+  4. Поиск x - найти x: f(x) равен Y                     +\n");
        printf("+  5. Производная в точке                                  +\n");
        printf("+  6. Выход                                                +\n");
        printf("============================================================\n");
        scanf("%d", &vibor);

        switch (vibor)
        {
        case 1:
        {
            float x;
            printf("Введите значение аргумента: ");
            scanf("%f", &x);
            float rezylt = perevod(x);
            if (isnan(rezylt)) {
                printf("Невозможно\n");
            }
            else {
                printf("Результат от введенного f(x): %.5f\n", rezylt);
            }
            break;
        }
        case 2:
        {
            float start, end, step;
            printf("Введите начало интервала: ");
            scanf("%f", &start);
            printf("Введите конец интервала: ");
            scanf("%f", &end);
            printf("Введите шаг: ");
            scanf("%f", &step);

            printf("\n");
            printf("++++++++++++++++++++++++++++++\n");
            printf("+     x       |     F(x)     +\n");
            printf("++++++++++++++++++++++++++++++\n");

            for (float x = start; x <= end; x += step)
            {
                float y = perevod(x);
                if (isnan(y)) {
                    printf("+ %10.6f  +   невозможно   +\n", x);
                }
                else {
                    printf("+ %10.6f  + %12.6f +\n", x, y);
                }
            }
            printf("++++++++++++++++++++++++++++++\n");
            break;
        }
        case 3:
        {
            double a, b;
            int n;
            printf("Введите начало интервала: ");
            scanf("%lf", &a);
            printf("Введите конец интервала: ");
            scanf("%lf", &b);
            printf("Введите точность вычисления (целое число): ");
            scanf("%d", &n);
            float result = integral(a, b, n);
            if (isnan(result)) {
                printf("Невозможно\n");
            }
            else {
                printf("Интеграл равен: %.f\n", result);
            }
            break;
        }
        case 4:
        {
            double start1, end1, y;
            printf("Введите начало интервала поиска: ");
            scanf("%lf", &start1);
            printf("Введите конец интервала поиска: ");
            scanf("%lf", &end1);
            printf("Введите значение y: ");
            scanf("%lf", &y);
            float result = poick(start1, end1, y);
            if (result == -9999) {
                printf("X не найден, попробуйте другое значение\n");
            }
            else {
                printf("Значение функции F(x) равно %.1f\n", result);
            }
            break;
        }
        case 5:
        {
            float x;
            printf("Введите значение аргумента (x): ");
            scanf("%f", &x);
            float result = proiz(x);
            if (isnan(result)) {
                printf("Невозможно\n");
            }
            else {
                printf("Производная в точке равна %.f\n", result);
            }
            break;
        }
        default: {
            if (vibor != 6) {
                printf("Вы выбрали неверный пункт меню!\n");
            }
            break;
        }
        }
    } while (vibor != 6);

    return 0;
}

float perevod(float x)
{
    if (x < -3)
    {
        return fabs(x) - 1;
    }
    else if (x >= -3 && x < -1)
    {
        
        if (fabs(x) < 0.0001) 
            return NAN; 
        return (cos(x) - 1) / (x * x);
    }
    else if (-1 <= x && x < 2)
    {
        
        if (fabs(x + 1) < 0.0001) 
            return NAN; 
        return (x * x * x + 1) / (x + 1);
    }
    else
    {
        
        if (fabs(exp(x) - 1) < 0.0001) 
            return NAN; 

        double sum = 0;
        for (int n = 0; n <= 5; n++)
        {
            sum = sum + pow(x, n) / (exp(x) - 1);
        }
        return (float)sum;
    }
}

float poick(double start1, double end1, double y)
{
    double shag = 0.01;
    for (double x = start1; x <= end1; x += shag)
    {
        if ((fabs(perevod(x) - y)) <= 0.01)
        {
            return (float)x;
        }
    }
    return -9999;
}

float proiz(float x)
{
    float h = 0.0001;
    float lp = perevod(x + h);
    float lr = perevod(x - h);

    
    if (isnan(lp) || isnan(lr)) {
        return NAN;
    }

    return (lp - lr) / (2 * h);
}

float table(float start, float end, float step)
{
    for (float x = start; x <= end; x += step)
    {
        float y = perevod(x);
    }
    return 0;
}

float integral(double a, double b, int n)
{
    double sum = 0;
    double shirina = (b - a) / n;
    for (int i = 0; i < n; i++)
    {
        double x = a + i * shirina;
        double y = perevod(x);

        
        if (isnan(y)) {
            return NAN;
        }

        sum = sum + (shirina * y);
    }
    return (float)sum;
}