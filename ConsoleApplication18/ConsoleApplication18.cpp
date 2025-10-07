#include <iostream>
#include <cmath>
#include <vector>
#include <limits>
const float PI = 3.14;
using namespace std;

int NOD(int A, int B) {
    if (B == 0)
        return A;
    return NOD(B, A % B);
}
int C(int n, int m) {
    if (m == 0 || m == n) {
        return 1; 
    }

    return C(n - 1, m - 1) + C(n - 1, m);
}
long long factorial(int x) {
    long long res = 1;
    for (int i = 2; i <= x; i++) {
        res *= i;
    }
    return res;
}

double power(double x, int n) {
    if (n == 0) {
        return 1.0;
    }
    else if (n < 0) {
        return 1.0 / power(x, -n);
    }
    else { // n > 0
        return x * power(x, n - 1);
    }
}
struct Result {
    int count;
    double sum;
};

Result processSequence() {
    double num;
    cin >> num;
    if (num < 0) {
        return { 0, 0 };
    }
    else {
        Result nextResult = processSequence();
        nextResult.count += 1;
        nextResult.sum += num;
        return nextResult;
    }
}
int K(int n) {
    if (n < 10) {
        return 1; 
    }
    else {
        return 1 + K(n / 10);
    }
}
int S(int n) {
    if (n < 10) {
        return n;
    }
    else {
        return (n % 10) + S(n / 10);
    }
}
double findMinRecursive(const vector<double>& X, int n) {
    if (n == 1) {
        return X[0];
    }
    else {
        double minPrev = findMinRecursive(X, n - 1);
        return (X[n - 1] < minPrev) ? X[n - 1] : minPrev;
    }
}
int Cen(int m, int n) {
    if (m == 0 && n > 0) {
        return 1;
    }
    else if (m == n && n >= 0) {
        return 1;
    }
    else if (m > n && n > 0) {
        return 0;
    }
    else {
        return Cen(m - 1, n - 1) + C(n - 1, m);
    }
}
/*unsigned long long Ackermann(int m, int n) {
    if (m == 0) {
        return n + 1; 
    }
    else if (n == 0) {
        return Ackermann(m - 1, 1);
    }
    else {
        return Ackermann(m - 1, Ackermann(m, n - 1)); 
    }
}*/
double integral(double a, double b, int n, double a_param) {
    double A2N = a_param * a_param + n * n;

    if (n == 0) {
        return (exp(a_param * b) - exp(a_param * a)) / a_param;
    }
    if (n == 1) {
        double numerator = -exp(a_param * b) * (sin(b) + a_param * cos(b));
        double denominator = a_param * a_param + 1;
        return (numerator - (-exp(a_param * a) * (sin(a) + a_param * cos(a)))) / denominator;
    }

    double term = (exp(a_param * b) * pow(cos(b), n - 1) * (a_param * cos(b) + n * sin(b))
        - exp(a_param * a) * pow(cos(a), n - 1) * (a_param * cos(a) + n * sin(a))) / A2N;

    double coefficient = n * (n - 1) / A2N;
    double recursive_part = integral(a, b, n - 2, a_param);

    return term + coefficient * recursive_part;
}
double integral_cos_pow(double a, double b, int n) {
    if (n == 1) {
        return sin(b) - sin(a);
    }
    else if (n == 2) {
        auto F = [](double x) {
            return (cos(x) * sin(x)) / 2.0 + (sin(2 * x)) / 4.0;
            };
        return F(b) - F(a);
    }
    else if (n > 2) {
        double term = (pow(cos(b), n - 1) * sin(b) - pow(cos(a), n - 1) * sin(a)) / n;
        double recursive_integral = integral_cos_pow(a, b, n - 2);
        return term + ((double)(n - 1) / n) * recursive_integral;
    }
    else {
        return 0.0;
    }
}
double integral_sin_pow(double x, int n) {
    if (n == 1) {
        return -cos(x);
    }
    else if (n == 2) {
        return -(sin(x) * sin(x) * cos(x)) / 2.0 + (sin(2 * x)) / 4.0;
    }
    else if (n > 2) {
        double term = -(pow(sin(x), n - 1) * cos(x)) / n;
        double prev = integral_sin_pow(x, n - 2);
        return term + ((double)(n - 1) / n) * prev;
    }
    else {
        return 0.0;
    }
}
int multiply(int a, int b) {
    if (b == 0) {
        return 0;
    }
    else {
        return a + multiply(a, b - 1);
    }
}
/*double f(double x) {
    return tan(x); 
}

double integrate(double a, double b, int n) {
    if (n == 0) {
        
        return 0;
    }
    else if (n == 1) {
        return -(cos(a) / sin(a) - cos(b) / sin(b));
    }
    else if (n >= 2) {
        double term_a = -(1.0 / (n - 1)) * (cos(a) / pow(sin(a), n - 1));
        double term_b = -(1.0 / (n - 1)) * (cos(b) / pow(sin(b), n - 1));
        double first_part = term_b - term_a;

        double recursive_part = (double)(n - 2) / (n - 1) * integrate(a, b, n - 2);
        return first_part + recursive_part;
    }
    else {
        return 0;
    }
}*/
//double f(double x) {
//    return tan(PI / 4 + x / 2);
//}
//
//double numerical_integration(double a, double b, int steps = 1000) {
//    double h = (b - a) / steps;
//    double sum = 0;
//    for (int i = 0; i <= steps; ++i) {
//        double x = a + i * h;
//        double fx = f(x);
//        if (i == 0 || i == steps)
//            sum += fx / 2;
//        else
//            sum += fx;
//    }
//    return sum * h;
//}
//
//double integrate(double a, double b, int n) {
//    if (n == 0) {
//        return numerical_integration(a, b);
//    }
//    else if (n == 1) {
//        double val_a = -tan(a);
//        double val_b = -tan(b);
//        return val_b - val_a;
//    }
//    else if (n >= 2) {
//        double term_a = -(1.0 / (n - 1)) * (sin(a) / pow(cos(a), n - 1));
//        double term_b = -(1.0 / (n - 1)) * (sin(b) / pow(cos(b), n - 1));
//
//        double boundary_part = term_b - term_a;
//        double recursive_part = (double)(n - 2) / (n - 1) * integrate(a, b, n - 2);
//        return boundary_part + recursive_part;
//    }
//    else {
//        return 0;
//    }
//}
//double I1(double x, double a) {
//    return (pow(x, 1) * exp(a * x) / (a * a)) * (a * x - 1);
//}
//
//double I(double x, double a, int n) {
//    if (n == 1) {
//        return I1(x, a);
//    }
//    else if (n > 1) {
//        double term1 = pow(x, n) * exp(a * x) / a;
//        double recursive = (double)n / a * I(x, a, n - 1);
//        return term1 - recursive;
//    }
//    else {
//        return 0;
//    }
//}
//double I1(double a, double b) {
//    return (b * log(b) - b) - (a * log(a) - a);
//}
//
//double I(double a, double b, int n) {
//    if (n == 1) {
//        return I1(a, b);
//    }
//    else if (n > 1) {
//        double term_b = b * pow(log(b), n);
//        double term_a = a * pow(log(a), n);
//        return (term_b - term_a) - n * I(a, b, n - 1);
//    }
//    else {
//        return 0;
//    }
//}
double param_a;

double I(int m, double x);

double J(int m, double x);

//double I(int m, double x) {
//    if (m == 0) {
//        return -cos(param_a * x) / param_a;
//    }
//    else {
//        return (-pow(x, m) * cos(param_a * x) / param_a) + (m / param_a) * J(m - 1, x);
//    }
//}
//
//double J(int m, double x) {
//    if (m == 0) {
//        return sin(param_a * x) / param_a;
//    }
//    else {
//        return (pow(x, m) * sin(param_a * x) / param_a) - (m / param_a) * I(m - 1, x);
//    }
//}
double I_boundary(int m, double x) {
    return pow(x, m) * sin(param_a * x) / param_a;
}

double J_boundary(int m, double x) {
    return -pow(x, m) * cos(param_a * x) / param_a;
}

double I(int m, double x) {
    if (m == 0) {
        return sin(param_a * x) / param_a;
    }
    else {
        return I_boundary(m, x) + (m / param_a) * J(m - 1, x);
    }
}

double J(int m, double x) {
    if (m == 0) {
        return -cos(param_a * x) / param_a;
    }
    else {
        return J_boundary(m, x) + (m / param_a) * I(m - 1, x);
    }
}
int main()
{
    setlocale(LC_ALL, "Ru");
    /*int A, B, C, D;

    cout << "Введите числа A, B, C, D: ";
    cin >> A >> B >> C >> D;

    int nodAB = NOD(A, B);
    int nodAC = NOD(A, C);
    int nodAD = NOD(A, D);

    cout << "НОД(A, B) = " << nodAB << endl;
    cout << "НОД(A, C) = " << nodAC << endl;
    cout << "НОД(A, D) = " << nodAD << endl;*/
    //задание 2
    /*const int n = 12;
    long long F[n + 1]; 

    F[0] = 1;
    F[1] = 1;

    for (int i = 2; i <= n; i++) {
        F[i] = F[i - 1] + F[i - 2];
    }

    cout << "Числа Фибоначчи для n=0 до " << n << ":" << endl;
    for (int i = 0; i <= n; i++) {
        cout << "F(" << i << ") = " << F[i] << endl;
    }*/
    //задание 3
    /*int n, m;
    cout << "Введите n и m (0 <= m <= n): ";
    cin >> n >> m;

    if (m < 0 || m > n || n < 0) {
        cout << "Некорректные входные данные." << endl;
        return 1;
    }

    int result = C(n, m);
    cout << "C(" << n << ", " << m << ") = " << result << endl;

    long long check = factorial(n) / (factorial(m) * factorial(n - m));
    cout << "Проверка по формуле факториалов: " << check << endl;*/
    //zadanie 4
    /*double x;
    int n;

    cout << "Введите число x: ";
    cin >> x;
    cout << "Введите целое число n: ";
    cin >> n;

    double result = power(x, n);
    cout << "Результат: " << x << "^" << n << " = " << result << endl;*/
    //zadanie 5
  /*  cout << "Введите последовательность положительных чисел, признаком конца служит отрицательное число." << endl;
    Result res = processSequence();
    cout << "Количество чисел: " << res.count << endl;
    cout << "Сумма чисел: " << res.sum << endl;*/
    //задание 6
    //int n;
    //cout << "Введите натуральное число: ";
    //cin >> n;

    //if (n <= 0) {
    //    cout << "Число должно быть натуральным (больше 0)." << endl;
    //    return 1;
    //}

    //int digits = K(n);
    //cout << "Количество цифр в числе " << n << " = " << digits << endl;
    //zadanie 7
    //int n;
    //cout << "Введите натуральное число: ";
    //cin >> n;

    //if (n <= 0) {
    //    cout << "Число должно быть натуральным (больше 0)." << endl;
    //    return 1;
    //}

    //int sumDigits = S(n);
    //cout << "Сумма цифр числа " << n << " = " << sumDigits << endl;
    //zadanie 8
    //int n;
    //cout << "Введите количество элементов в векторе: ";
    //cin >> n;

    //if (n <= 0) {
    //    cout << "Количество элементов должно быть положительным." << endl;
    //    return 1;
    //}

    //vector<double> X(n);
    //cout << "Введите " << n << " вещественных чисел:" << endl;
    //for (int i = 0; i < n; i++) {
    //    cin >> X[i];
    //}

    //double minElement = findMinRecursive(X, n);
    //cout << "Минимальный элемент вектора: " << minElement << endl;
    //задание 9
    /*int m, n;
    cout << "Введите значения m и n (m >= n >= 0): ";
    cin >> m >> n;

    if (m < 0 || n < 0 || m < n) {
        cout << "Некорректные значения. Нужно m >= n >= 0." << endl;
        return 1;
    }

    int result = Cen(m, n);
    cout << "C^" << m << "_" << n << " = " << result << endl;*/
    //zadanie 10
    /*int m, n;
    cout << "Введите неотрицательные целые значения m и n: ";
    cin >> m >> n;

    if (m < 0 || n < 0) {
        cout << "Значения должны быть неотрицательными." << endl;
        return 1;
    }

    try {
        unsigned long long result = Ackermann(m, n);
        cout << "A(" << m << ", " << n << ") = " << result << endl;
    }
    catch (...) {
        cout << "Произошла ошибка или переполнение." << endl;
    }*/
    //zadanie 11
    /*double a, b;
    int n;
    double a_param; 

    cout << "Введите границы интегрирования a и b: ";
    cin >> a >> b;
    cout << "Введите степень n (n >= 0): ";
    cin >> n;
    cout << "Введите параметр a в экспоненте e^{ax}: ";
    cin >> a_param;

    if (n < 0) {
        cout << "Степень n должна быть неотрицательной." << endl;
        return 1;
    }

    double result = integral(a, b, n, a_param);

    cout << "Значение интеграла = " << result << endl;*/
    //задание 12
    /*double a, b;
    int n;

    cout << "Введите границы интегрирования a и b: ";
    cin >> a >> b;
    cout << "Введите степень n (n > 0): ";
    cin >> n;

    if (n <= 0) {
        cout << "Значение n должно быть положительным." << endl;
        return 1;
    }

    double result = integral_cos_pow(a, b, n);
    cout << "Значение определенного интеграла: " << result << endl;*/
    //zadanie 13
   /* double a, b;
    int n;

    cout << "Введите границы интегрирования a и b: ";
    cin >> a >> b;
    cout << "Введите степень n (n > 0): ";
    cin >> n;

    if (n <= 0) {
        std::cout << "Значение n должно быть положительным." << endl;
        return 1;
    }

    double integral_b = integral_sin_pow(b, n);
    double integral_a = integral_sin_pow(a, n);
    double result = integral_b - integral_a;

    cout << "Значение определенного интеграла: " << result << endl;*/
    //zadanie 14
   /* double a, b;
    int n;

    cout << "Введите границы интегрирования a и b: ";
    cin >> a >> b;
    cout << "Введите n (n >= 1): ";
    cin >> n;

    if (n < 1) {
        cout << "n должно быть >= 1." << endl;
        return 1;
    }

    double result = integrate(a, b, n);
    cout << "Значение интеграла: " << result << endl;*/
    //zadanie 15
    //double a, b;
    //int n;

    //cout << "Введите границы интегрирования a и b: ";
    //cin >> a >> b;
    //cout << "Введите n (n >= 0): ";
    //cin >> n;

    //if (n < 0) {
    //    cout << "n должно быть >= 0." << endl;
    //    return 1;
    //}

    //double result = integrate(a, b, n);
    //cout << "Значение интеграла: " << result << endl;
    //zadabie 16
   /* double A, B;
    int n;

    cout << "Введите границы интегрирования a и b: ";
    cin >> A >> B;
    cout << "Введите n (n >= 1): ";
    cin >> n;

    if (n < 1) {
        cout << "n должно быть >= 1." << endl;
        return 1;
    }

    double integral_value = I(B, 1.0, n) - I(A, 1.0, n);
    cout << "Значение определенного интеграла: " << integral_value << endl;*/
    //zadanie 18
    //double a, b;
    //int n;

    //cout << "Введите границы интегрирования a и b: ";
    //cin >> a >> b;
    //cout << "Введите n (n >= 1): ";
    //cin >> n;

    //if (n < 1) {
    //    cout << "n должно быть >= 1." << endl;
    //    return 1;
    //}

    //double result = I(a, b, n);
    //cout << "Значение определенного интеграла: " << result << endl;
    //zadanie 23
    //double lower_bound, upper_bound;
    //int m;

    //cout << "Введите границы интегрирования a и b: ";
    //cin >> lower_bound >> upper_bound;
    //cout << "Введите m (m >= 0): ";
    //cin >> m;
    //cout << "Введите параметр a (а в sin(ax)): ";
    //cin >> param_a;

    //if (m < 0) {
    //    cout << "m должно быть >= 0." << endl;
    //    return 1;
    //}
    //if (param_a == 0) {
    //    cout << "Параметр a не должен быть равен 0." << endl;
    //    return 1;
    //}

    //double integral_value = I(m, upper_bound) - I(m, lower_bound);
    //cout << "Значение определенного интеграла: " << integral_value << endl;
    //zadanie 24
    double a, b;
    int m;

    cout << "Введите границы интегрирования a и b: ";
    cin >> a >> b;
    cout << "Введите m (>= 0): ";
    cin >> m;
    cout << "Введите параметр a (в функцию синуса/косинуса): ";
    cin >> param_a;

    if (m < 0) {
        cerr << "m должно быть >= 0." << endl;
        return 1;
    }
    if (param_a == 0) {
        cerr << "Параметр a не должен быть равен 0." << endl;
        return 1;
    }

    double result = I(m, b) - I(m, a);
    cout << "Значение определенного интеграла: " << result << endl;
    //zadanie 25
   /* int a, b;

    cout << "Введите неотрицательное число a: ";
    cin >> a;

    cout << "Введите число b: ";
    cin >> b;

    if (a < 0) {
        cout << "Число a должно быть неотрицательным." << endl;
        return 1;
    }

    int result = multiply(a, b);
    cout << "Результат: " << result << endl;*/
    return 0;

}

