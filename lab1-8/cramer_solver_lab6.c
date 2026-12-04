// akame__zarkova_anna
#include <stdio.h>

#define N 10

// Функция для подсчета определителя методом Гаусса
double determinant(double matrix[N][N], int n) 
{
    double det = 1;

    for (int i = 0; i < n; i++)
    {
        for (int j = i+1; j < n; j++)
        {
            double k = matrix[j][i]/matrix[i][i];

            for(int j2 = i; j2 < n; j2++)
            {
                matrix[j][j2] -= matrix[i][j2] * k;
            }
        }

        det *= matrix[i][i]; 
    }

    return det;
        
}

// копирование одной матрицы в другую, чтобы не портить оригинал
void copy_matrix(double matrix[N][N], double matrix_copy[N][N], int n)
{
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            matrix_copy[i][j] = matrix[i][j];
        }
    }
}

// Функция метода Крамера подставляем столбец результатов
void substitution(double matrix[N][N], double f[N][N], int n, double main_det) 
{
    double matrix_copy[N][N] = {0};
    for (int i = 0; i < n; i++) 
    {
        copy_matrix(matrix, matrix_copy, n);
        for (int j = 0; j < n; j++) 
        {
            matrix_copy[j][i] = f[j][0];
        }

        double det_i = determinant(matrix_copy, n);
        double x = det_i / main_det;
        printf("Переменная %d = %lf\n", i + 1, x);
    }
}



int main() {

    int n = 0;
    printf("N?");
    scanf("%d", &n);

    double variables[N][N];
    double f[N][N];

    // Заполнение матриц
    for (int i = 0; i < n; i++) 
    {
        for (int j = 0; j < n; j++) 
        {
            printf("введите %d строку и столбец %d  ", i+1, j+1);
            scanf("%lf", &variables[i][j]);
        }
        printf("Введите то что стоит за =   ");
        scanf("%lf", &f[i][0]);
    }
       
    // готовые матрицы

    // Делаем копию матрицы, чтобы determinant не испортил оригинал для Крамера
    double variables_copy[N][N];
    copy_matrix(variables, variables_copy, n);
    double main_det = determinant(variables_copy, n);

    // Проверка, можно ли вообще решить систему
    if (main_det == 0) 
    {
        printf("Главный определитель равен 0! Система не имеет единственного решения.\n");
    } 
    else 
    {
        // Запускаем расчет корней
        substitution(variables, f, n, main_det);
    }
    return 0;
}