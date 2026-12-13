#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <math.h>

double f(double x) {
    return x * x * x + 5.0 * x + 3.0;
}
double integral_F(double x) {
    return (x * x * x * x) / 4.0 + (5.0 * x * x) / 2.0 + 3.0 * x;
}
double find_Ox(void) {
    double left = -2.0, right = 0.0, mid;
    while ((right - left) > 1e-12) {
        mid = (left + right) / 2.0;
        if (f(left) * f(mid) <= 0.0) {
            right = mid;
        } else {
            left = mid;
        }
    }
    return (left + right) / 2.0;
}
void clean_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}
void read_limits(double *a, double *b, bool *ok) {
    printf("--- Ввод пределов интегрирования ---\n");
    printf("Введите нижний предел (a): ");
    if (scanf("%lf", a) != 1) {
        printf("Ошибка: введите корректное вещественное число!\n");
        clean_buffer();
        *ok = false;
        return;
    }
    printf("Введите верхний предел (b): ");
    if (scanf("%lf", b) != 1) {
        printf("Ошибка: введите корректное вещественное число!\n");
        clean_buffer();
        *ok = false;
        return;
    }
    if (*a >= *b) {
        printf("Ошибка: нижний предел (a) должен быть строго меньше верхнего (b)!\n");
        *ok = false;
    } else {
        printf("Пределы установлены: [%.4f; %.4f]\n", *a, *b);
        *ok = true;
    }
}
void read_dx(double a, double b, double *h, bool *ok) {
    printf("--- Ввод шага интегрирования ---\n");
    printf("Введите шаг (h): ");
    if (scanf("%lf", h) != 1) {
        printf("Ошибка: введите корректное вещественное число!\n");
        clean_buffer();
        *ok = false;
        return;
    }
    if (*h <= 0.0 || *h > (b - a)) {
        printf("Ошибка: шаг должен быть больше 0 и не превышать длину отрезка (%.4f)!\n", b - a);
        *ok = false;
    } else {
        printf("Шаг интегрирования установлен: h = %.6f\n", *h);
        *ok = true;
    }
}
void print_info(double Ox) {
    printf("--- Информация о функции (Вариант 5) ---\n");
    printf("Кривая: f(x) = x^3 + 5x + 3\n");
    printf("Первообразная: F(x) = x^4 / 4 + 5x^2 / 2 + 3x\n");
    printf("Корень уравнения f(x) = 0 (пересечение с осью OX): x0 = %.6f\n", Ox);
    printf("Область положительных значений (f(x) > 0): (%.6f; +inf)\n", Ox);
}
double num_integral(double a, double b, double h) {
    double sum = 0.0;
    double x = a;
    double dx = h;
    while (x < b - 1e-11) {
        if (x + dx > b) {
            dx = b - x;
        }
        double y1 = f(x);
        double y2 = f(x + dx);
        if (y1 < 0.0) y1 = 0.0;
        if (y2 < 0.0) y2 = 0.0;
        sum += ((y1 + y2) / 2.0) * dx;
        x += dx;
    }
    return sum;
}
double calc_exact(double a, double b, double Ox) {
    double down_a = (a < Ox) ? Ox : a;
    double up_b = b;

    if (down_a >= up_b) {
        return 0.0;
    }
    return integral_F(up_b) - integral_F(down_a);
}
void show_errors(double s_num, double s_exact) {
    double abs_err = fabs(s_exact - s_num);
    printf("--- Оценка погрешности ---\n");
    printf("Точное значение (Ньютон-Лейбниц): %.6f\n", s_exact);
    printf("Численное значение (трапеции): %.6f\n", s_num);
    printf("Абсолютная погрешность: %.6f\n", abs_err);

    if (fabs(s_exact) > 1e-12) {
        double rel_err = (abs_err / fabs(s_exact)) * 100.0;
        printf("Относительная погрешность: %.4f%%\n", rel_err);
    } else {
        printf("Относительная погрешность: не вычисляется (точная площадь равна 0)\n");
    }
}
int main(void) {
    double a = 0.0, b = 0.0, h = 0.0;
    double s_num = 0.0, s_exact = 0.0;
    double Ox = find_Ox(); 

    bool has_limits = false;
    bool has_step = false;
    bool has_num = false;
    bool has_exact = false;
    int num_mn = -1;

    do {
        printf("\n ------------------------(Меню)-------------------------\n");
        printf("| 1. ввод пределов интегрирования                       |\n");
        printf("| 2. ввод шага интегрирования                           |\n");
        printf("| 3. вывод информации о функции и корне                 |\n");
        printf("| 4. численный расчёт заданным методом                  |\n");
        printf("| 5. расчёт точного значения                            |\n");
        printf("| 6. оценка абсолютной и относительной погрешности      |\n");
        printf("| 0. выход из программы                                 |\n");
        printf(" -------------------------------------------------------\n");
        printf("Выберите пункт из меню: ");

        if (scanf("%d", &num_mn) != 1) {
            printf("Ошибка: введите цифру от 0 до 6!\n");
            clean_buffer();
            continue;
        }
        printf("\n");
        switch (num_mn) {
            case 1:
                read_limits(&a, &b, &has_limits);
                has_step = false;
                has_num = false;
                has_exact = false;
                break;
            case 2:
                if (!has_limits) {
                    printf("Ошибка: сначала введите пределы интегрирования (пункт 1)!\n");
                } else {
                    read_dx(a, b, &h, &has_step);
                    has_num = false;
                }
                break;
            case 3:
                print_info(Ox);
                break;
            case 4:
                if (!has_limits || !has_step) {
                    printf("Ошибка: сначала задайте пределы (п. 1) и шаг (п. 2)!\n");
                } else {
                    s_num = num_integral(a, b, h);
                    has_num = true;
                    printf("Численная площадь (метод трапеций): %.6f\n", s_num);
                }
                break;
            case 5:
                if (!has_limits) {
                    printf("Ошибка: сначала введите пределы интегрирования (пункт 1)!\n");
                } else {
                    s_exact = calc_exact(a, b, Ox);
                    has_exact = true;
                    printf("Точная площадь (формула Ньютона-Лейбница): %.6f\n", s_exact);
                }
                break;
            case 6:
                if (!has_num || !has_exact) {
                    printf("Ошибка: сначала выполните численный (п. 4) и точный (п. 5) расчёты!\n");
                } else {
                    show_errors(s_num, s_exact);
                }
                break;
            case 0:
                printf("Выход из программы.\n");
                break;
            default:
                printf("Ошибка: такого пункта меню нет. Повторите выбор.\n");
                break;
        }
    } while (num_mn != 0);
    return 0;
}
