#define _CRT_SECURE_NO_WARNINGS
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <windows.h>

// Виділення пам'яті та введення матриці
double** createMatrix(int rows, int cols) {

    int i, j;

    double** a =
        (double**)malloc(rows * sizeof(double*));

    for (i = 0; i < rows; i++) {

        a[i] =
            (double*)malloc(cols * sizeof(double));
    }

    printf("Введіть елементи матриці:\n");

    for (i = 0; i < rows; i++) {

        for (j = 0; j < cols; j++) {

            printf("a[%d][%d] = ", i, j);

            scanf("%lf", &a[i][j]);
        }
    }

    return a;
}

// Звільнення пам'яті
void freeMatrix(double** a, int rows) {

    int i;

    for (i = 0; i < rows; i++) {

        free(a[i]);
    }

    free(a);
}

// Виведення матриці
void printMatrix(double** a, int rows, int cols) {

    int i, j;

    printf("\nМатриця:\n");

    for (i = 0; i < rows; i++) {

        for (j = 0; j < cols; j++) {

            printf("%8.2lf ", a[i][j]);
        }

        printf("\n");
    }
}

// Детермінант (метод Гауса)
double determinant(double** a, int n) {

    int i, j, k;
    double det = 1;

    // Копія матриці
    double** b =
        (double**)malloc(n * sizeof(double*));

    for (i = 0; i < n; i++) {

        b[i] =
            (double*)malloc(n * sizeof(double));

        for (j = 0; j < n; j++) {

            b[i][j] = a[i][j];
        }
    }

    for (i = 0; i < n; i++) {

        if (fabs(b[i][i]) < 1e-9) {

            det = 0;
            break;
        }

        for (j = i + 1; j < n; j++) {

            double factor =
                b[j][i] / b[i][i];

            for (k = i; k < n; k++) {

                b[j][k] -=
                    factor * b[i][k];
            }
        }

        det *= b[i][i];
    }

    for (i = 0; i < n; i++) {

        free(b[i]);
    }

    free(b);

    return det;
}

// Ранг матриці
int rankMatrix(double** a, int rows, int cols) {

    int rank = cols;
    int i, j, k;

    // Копія матриці
    double** b =
        (double**)malloc(rows * sizeof(double*));

    for (i = 0; i < rows; i++) {

        b[i] =
            (double*)malloc(cols * sizeof(double));

        for (j = 0; j < cols; j++) {

            b[i][j] = a[i][j];
        }
    }

    for (i = 0; i < rank; i++) {

        if (fabs(b[i][i]) > 1e-9) {

            for (j = 0; j < rows; j++) {

                if (j != i) {

                    double factor =
                        b[j][i] / b[i][i];

                    for (k = 0; k < rank; k++) {

                        b[j][k] -=
                            factor * b[i][k];
                    }
                }
            }
        }
        else {

            int reduce = 1;

            for (j = i + 1; j < rows; j++) {

                if (fabs(b[j][i]) > 1e-9) {

                    double* temp = b[i];
                    b[i] = b[j];
                    b[j] = temp;

                    reduce = 0;
                    break;
                }
            }

            if (reduce) {

                rank--;

                for (j = 0; j < rows; j++) {

                    b[j][i] =
                        b[j][rank];
                }

                i--;
            }
        }
    }

    for (i = 0; i < rows; i++) {

        free(b[i]);
    }

    free(b);

    return rank;
}

int main() {

    SetConsoleOutputCP(65001);
    SetConsoleCP(65001);

    int rows, cols;

    printf("Введіть кількість рядків: ");
    scanf("%d", &rows);

    printf("Введіть кількість стовпців: ");
    scanf("%d", &cols);

    double** a =
        createMatrix(rows, cols);

    printMatrix(a, rows, cols);

    // Детермінант лише для квадратної матриці
    if (rows == cols) {

        double det =
            determinant(a, rows);

        printf("\nДетермінант = %lf\n", det);
    }
    else {

        printf("\nДетермінант існує лише "
            "для квадратної матриці.\n");
    }

    int rank =
        rankMatrix(a, rows, cols);

    printf("Ранг матриці = %d\n", rank);

    freeMatrix(a, rows);

    return 0;
}