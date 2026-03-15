#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define EPS 0.000000001

int main(void) {
    int n;
    scanf("%d", &n);

    double** matrix = (double**)malloc(n * sizeof(double*));
    for (int i = 0; i < n; i++) {
        matrix[i] = (double*)malloc(n * sizeof(double));
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%lf", &matrix[i][j]);
        }
    }

    double det = 1.0;
    for (int cur = 0; cur < n; cur++) {
        int maxI = cur;
        for (int i = cur + 1; i < n; i++) {
            if (fabs(matrix[i][cur]) > fabs(matrix[maxI][cur])) {
                maxI = i;
            }
        }
        if (fabs(matrix[maxI][cur]) < EPS) {
            det = 0.0;
            printf("%lf\n", det);
            for (int i = 0; i < n; i++) {
                free(matrix[i]);
            }
            free(matrix);
            return 0;
        }
        if (maxI != cur) {
            det = -det;
            double* tmp = matrix[maxI];
            matrix[maxI] = matrix[cur];
            matrix[cur] = tmp;
        }
        det *= matrix[cur][cur];
        for (int j = cur + 1; j < n; j++) {
            matrix[cur][j] /= matrix[cur][cur];
        }
        matrix[cur][cur] = 1.0;
        for (int i = cur + 1; i < n; i++) {
            for (int j = cur + 1; j < n; j++) {
                matrix[i][j] -= matrix[cur][j] * matrix[i][cur];
            }
            matrix[i][cur] = 0.0;
        }
    }
    printf("%lf\n", det);
    for (int i = 0; i < n; i++) {
        free(matrix[i]);
    }
    free(matrix);

    return 0;
}
