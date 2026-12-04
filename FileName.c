#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <locale.h>
#include <math.h>

#define PI 3.1415926535

int param_ok(double s, double a);
double area_triangle(double s, double a);
void print_definition();
double vx(int k, double s, double a);
double vy(int k, double s, double a);
char f_char(double x, double y, double s, double a, char sym);
double fa(double x);
double fb(double x);
double asin_n(double x, int N);
double asin_eps(double x, double eps);
int main()
{
    setlocale(LC_ALL, "ru_RU.UTF-8");
    puts("Задание 1:");
    double x;
    printf("Введите x: ");
    scanf("%lf", &x);
    double Fa = fa(x);
    double Fb = fb(x);
    printf("fa(x)=%.4lf , fb(x)=%.4lf\n", Fa, Fb);
    int choice;
    while (1) {
        printf("\nВыберите операцию:\n");
        printf("1 - произведение Fa*Fb\n");
        printf("2 - разность квадратов Fa^2(x) - fb^2(x)\n");
        printf("3 - удвоенная сумма 2*Fa + 2*Fb\n");
        printf("0 - вывести все сразу\n");
        printf("-1 - выход\n");
        printf("Ваш выбор: ");
        scanf("%d", &choice);
        if (choice == -1) {
            printf("Выход.\n");
            break;
        }
        switch (choice) {
        case 1:
            printf("Произведение: %lf\n", Fa * Fb);
            break;
        case 2:
            printf("Разность квадратов: %lf\n", Fa * Fa - Fb * Fb);
            break;
        case 3:
            printf("Удвоенная сумма: %lf\n", 2 * Fa + 2 * Fb);
            break;
        case 0:
            printf("%lf (произведение), %lf (разность квадратов), %lf (удвоенная сумма)\n",
                Fa * Fb, Fa * Fa - Fb * Fb, 2 * Fa + 2 * Fb);
            break;
        default:
            printf("Неверный выбор! Попробуйте снова.\n");
        }
    }
    puts("\nЗадание 2");
    double x_asin;
    printf("Введите x (|x| < 1) для arcsin: ");
    scanf("%lf", &x_asin);
    if (fabs(x_asin) >= 1.0) {
        puts("Ошибка: |x| должен быть < 1.");
        return 1;
    }
    int N;
    printf("Введите N (количество членов ряда): ");
    scanf("%d", &N);
    if (N < 1) {
        puts("Ошибка: N должен быть >= 1.");
        return 1;
    }
    double exact = asin(x_asin);
    printf("\n%3s | %10s | %15s\n", "N", "sin_N", "отклонение");
    printf("----+------------+----------------\n");
    for (int k = 1; k <= N; k++) {
        double approx = asin_n(x_asin, k);
        printf("%3d | %10.4lf | %+15.4e\n", k, approx, approx - exact);
    }
    double eps;
    printf("\nВведите eps для asin_eps: ");
    scanf("%lf", &eps);
    if (eps <= 0) {
        puts("Ошибка: eps должен быть > 0.");
        return 1;
    }
    double approx_eps = asin_eps(x_asin, eps);
    printf("\nasin_eps(%.4lf, %g) = %.10lf\n", x_asin, eps, approx_eps);
    printf("Точное значение asin(%.4lf) = %.10lf\n", x_asin, exact);
    printf("Отклонение: %+.4e\n", approx_eps - exact);
    puts("\nЗадание 3");
    double s, a;
    printf("Введите длину основания s (например, 20): ");
    scanf("%lf", &s);
    printf("Введите угол a при основании (от 46 до 89 градусов): ");
    scanf("%lf", &a);
    if (!param_ok(s, a)) {
        printf("Ошибка: s должно быть > 0, а угол a должен быть от 45 до 90 (чтобы треугольник был остроугольным).\n");
        return 1;
    }
    int op;
    while (1) {
        printf("\n--- Меню для треугольника ---\n");
        printf("1 - рассчитать площадь\n");
        printf("2 - вывести определение фигуры\n");
        printf("3 - нарисовать фигуру\n");
        printf("0 - выход\n");
        printf("Ваш выбор: ");
        scanf("%d", &op);
        if (op == 0) {
            break;
        }
        switch (op) {
        case 1: {
            printf("Площадь треугольника S = %.2lf\n", area_triangle(s, a));
            break;
        }
        case 2:
            print_definition();
            break;
        case 3: {
            char sym;
            printf("Введите символ, из которого будет строиться фигура: ");
            scanf(" %c", &sym);
            double ymax = vy(3, s, a);
            double ymin = 0;
            double xmax = s;
            double xmin = 0;
            printf("\n");
            for (int r = (int)ceil(ymax); r >= (int)floor(ymin); r--) {
                for (int cx = (int)floor(xmin * 2); cx <= (int)ceil(xmax * 2); cx++) {
                    putchar(f_char(cx * 0.5, (double)r, s, a, sym));
                }
                putchar('\n');
            }
            break;
        }
        default:
            printf("Неверный выбор! Попробуйте снова.\n");
        }
    }
    return 0;
}
double fa(double x)
{
    if (x <= 3) {
        return x * x - 3 * x + 9;
    }
    else {
        return 1.0 / (x * x * x + 3);
    }
}
double fb(double x)
{
    return x * exp(sin(pow(x, 2)));
}
double asin_n(double x, int N) {
    double sum = x;
    for (int n = 1; n < N; n++) {
        double num = 1.0;
        double den = 1.0;
        for (int i = 1; i <= n; i++) {
            num *= (2.0 * i - 1);
            den *= (2.0 * i);
        }
        double term = (num / den) * pow(x, 2 * n + 1) / (2.0 * n + 1);
        sum += term;
    }
    return sum;
}
double asin_eps(double x, double eps) {
    double sum = x;
    int n = 1;
    double term = 1.0;
    while (fabs(term) > eps) {
        double num = 1.0;
        double den = 1.0;
        for (int i = 1; i <= n; i++) {
            num *= (2.0 * i - 1);
            den *= (2.0 * i);
        }
        term = (num / den) * pow(x, 2 * n + 1) / (2.0 * n + 1);
        sum += term;
        n++;
    }
    return sum;
}
int param_ok(double s, double a) {
    if (s <= 0 || a <= 45.0 || a >= 90.0) {
        return 0;
    }
    return 1;
}
double area_triangle(double s, double a) {
    double rad = a * PI / 180.0;
    double h = (s / 2.0) * tan(rad);
    return 0.5 * s * h;
}
void print_definition() {
    printf("Остроугольный треугольник — это треугольник, у которого все три угла острые (меньше 90 градусов).\n");
}
double vx(int k, double s, double a) {
    switch (k) {
    case 1: return 0.0;
    case 2: return s;
    case 3: return s / 2.0;
    default: return 0;
    }
}
double vy(int k, double s, double a) {
    double rad = a * PI / 180.0;
    switch (k) {
    case 1: return 0.0;
    case 2: return 0.0;
    case 3: return (s / 2.0) * tan(rad);
    default: return 0;
    }
}
char f_char(double x, double y, double s, double a, char sym) {
    for (int k = 1; k <= 3; k++) {
        int next = (k == 3) ? 1 : k + 1;
        double x1 = vx(k, s, a);
        double y1 = vy(k, s, a);
        double x2 = vx(next, s, a);
        double y2 = vy(next, s, a);
        double sx = x2 - x1;
        double sy = y2 - y1;
        double ddx = x - x1;
        double ddy = y - y1;
        double t = (ddx * sx + ddy * sy) / (sx * sx + sy * sy);
        if (t < 0) t = 0;
        else if (t > 1) t = 1;
        double ex = ddx - t * sx;
        double ey = ddy - t * sy;
        if (sqrt(ex * ex + ey * ey) < 0.5) {
            return sym;
        }
    }
    return ' ';
}