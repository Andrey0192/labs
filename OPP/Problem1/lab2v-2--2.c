#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <omp.h>
#include <time.h>

#define EPSILON 1e-5
#define MAX_ITER 1000

int main(int argc, char *argv[]) {
    int N = 1000;         // Размер задачи по умолчанию
    int num_threads = 4;  // Число потоков по умолчанию
    if (argc > 1) {
        N = atoi(argv[1]);
    }
    if (argc > 2) {
        num_threads = atoi(argv[2]);
    }
    omp_set_num_threads(num_threads);

    // Выделяем память для матрицы A и векторов
    double *matrix_a = (double*)calloc(N * N, sizeof(double));
    double *vector_b = (double*)calloc(N, sizeof(double));
    double *vector_x = (double*)calloc(N, sizeof(double));
    double *Y = (double*)calloc(N, sizeof(double));
    if (!matrix_a || !vector_b || !vector_x || !Y) {
        fprintf(stderr, "Error: cannot allocate memory.\n");
        exit(1);
    }

    // Инициализация: матрица A с диагональными элементами = 2.0, вне диагонали = 1.0;
    // vector_b заполняется значением N+1, vector_x = {0,1,2,...}
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        for (int j = 0; j < N; j++) {
            if (i == j)
                matrix_a[i * N + j] = 2.0;
            else
                matrix_a[i * N + j] = 1.0;
        }
    }
    for (int i = 0; i < N; i++) {
        vector_b[i] = N + 1;
        vector_x[i] = i;
    }

    // Вычисляем норму вектора b
    double norm_b = 0.0;
    for (int i = 0; i < N; i++) {
        norm_b += vector_b[i] * vector_b[i];
    }
    norm_b = sqrt(norm_b);
    if (norm_b < 1e-14) {
        fprintf(stderr, "Error: b-vector is zero or very small.\n");
        free(matrix_a); free(vector_b); free(vector_x); free(Y);
        exit(1);
    }

    int iter = 0;
    double residual_rel = 1.0;
    double T = 0.0;
    int done = 0;  // Флаг завершения итерационного процесса

    double t_start = omp_get_wtime();

    // Одна параллельная секция, охватывающая весь итерационный алгоритм.
    // Все переменные, необходимые для синхронизации, перечислены в shared.
    #pragma omp parallel shared(iter, residual_rel, done, matrix_a, vector_b, vector_x, Y, norm_b, N, T, stderr) default(none)
    {
        while (!done) {
            // 1. Вычисляем Y = A * vector_x
            #pragma omp for schedule(runtime) 
            for (int i = 0; i < N; i++) {
                double sum = 0.0;
                for (int j = 0; j < N; j++) {
                    sum += matrix_a[i * N + j] * vector_x[j];
                }
                Y[i] = sum;
            }
            // 2. Вычитаем vector_b: Y = Y - vector_b
            #pragma omp for schedule(runtime) 
            for (int i = 0; i < N; i++) {
                Y[i] -= vector_b[i];
            }
            // 3. Вычисляем AY = A * Y. Выделяем временный массив AY в каждой итерации.
            double *AY = (double*)malloc(N * sizeof(double));
            if (AY == NULL) {
                #pragma omp single {
                    fprintf(stderr, "Error: cannot allocate memory for AY.\n");
                    exit(1);
                }
            }
            #pragma omp for schedule(runtime) 
            for (int i = 0; i < N; i++) {
                double sum = 0.0;
                for (int j = 0; j < N; j++) {
                    sum += matrix_a[i * N + j] * Y[j];
                }
                AY[i] = sum;
            }
            // 4. Вычисляем T = (Y, AY) / (AY, AY)
            double dotYAY = 0.0, dotAYAY = 0.0;
            #pragma omp for reduction(+:dotYAY, dotAYAY) schedule(runtime) 
            for (int i = 0; i < N; i++) {
                dotYAY  += Y[i] * AY[i];
                dotAYAY += AY[i] * AY[i];
            }
            #pragma omp single
            {
                if (fabs(dotAYAY) < 1e-20) {
                    printf("Method breakdown at iter = %d\n", iter);
                    dotAYAY = 1e-20;
                }
                T = dotYAY / dotAYAY;
            }
            #pragma omp barrier  // Синхронизируем потоки после редукции

            // 5. Обновляем решение: vector_x = vector_x - T * Y
            #pragma omp for schedule(runtime) 
            for (int i = 0; i < N; i++) {
                vector_x[i] -= T * Y[i];
            }
            // 6. Пересчитываем невязку: Y = A * vector_x - vector_b
            #pragma omp for schedule(runtime) 
            for (int i = 0; i < N; i++) {
                double sum = 0.0;
                for (int j = 0; j < N; j++) {
                    sum += matrix_a[i * N + j] * vector_x[j];
                }
                Y[i] = sum - vector_b[i];
            }
            // 7. Вычисляем норму невязки: norm_local = ||Y||^2
            double norm_local = 0.0;
            #pragma omp for reduction(+:norm_local) schedule(runtime) 
            for (int i = 0; i < N; i++) {
                norm_local += Y[i] * Y[i];
            }
            #pragma omp single
            {
                double norm_r = sqrt(norm_local);
                residual_rel = norm_r / norm_b;
                iter++;
                if (residual_rel <= EPSILON || iter >= MAX_ITER) {
                    done = 1;
                }
            }
            #pragma omp barrier

            free(AY);
        } // конец while
    } // конец параллельного региона

    double t_end = omp_get_wtime();
    double total_time = t_end - t_start;

    FILE *file = fopen("data2_variant2.txt", "w");
    if (file == NULL) {
        perror("Error occurred while opening data2_variant2.txt");
        free(matrix_a); free(vector_b); free(vector_x); free(Y);
        return 1;
    }
    fprintf(file, "time:%0.10f; iterations:%d; epsilon:%f; residual:%e\n", total_time, iter, EPSILON, residual_rel);
    fclose(file);

    printf("Variant 2 (single parallel region): Iterations = %d, Residual = %e, Time = %f sec\n", iter, residual_rel, total_time);

    free(matrix_a);
    free(vector_b);
    free(vector_x);
    free(Y);

    return 0;
}
