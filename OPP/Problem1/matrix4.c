#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <omp.h>

#define EPSILON 1e-5
#define MAX_ITER 1000

void matrix_vector_multiply(const double *matrix_a, const double *vector_b, double *vector_c, int N) {
    int j;
    #pragma omp parallel for schedule(runtime) private(j)
    for (int i = 0; i < N; ++i) {
        double sum = 0.0;
        for (j = 0; j < N; ++j) {
            sum += matrix_a[i * N + j] * vector_b[j];
        }
        vector_c[i] = sum;
    }
}

double scalar_multiply(const double *vector_a, const double *vector_b, int N) {
    double sum = 0.0;
    #pragma omp parallel for reduction(+:sum) schedule(runtime)
    for (int i = 0; i < N; ++i) {
        sum += vector_a[i] * vector_b[i];
    }
    return sum;
}

double norma(const double *vector_b, int N) {
    double sum = 0.0;
    #pragma omp parallel for reduction(+:sum) schedule(runtime)
    for (int i = 0; i < N; ++i) {
        sum += vector_b[i] * vector_b[i];
    }
    return sqrt(sum);
}

typedef struct {
    int iterations;      
    double residual;    
    double time;         
} ExperimentResult;


	ExperimentResult run_experiment(int N) {
    ExperimentResult res;
    int iter = 0;
    double residual_rel = 1.0;
    double norm_b, norm_r, T;

    double *matrix_a = (double*)calloc(N * N, sizeof(double));
    double *vector_b = (double*)calloc(N, sizeof(double));
    double *vector_x = (double*)calloc(N, sizeof(double));
    double *Y = (double*)calloc(N, sizeof(double));
    double *AY = (double*)calloc(N, sizeof(double));
    if (!matrix_a || !vector_b || !vector_x || !Y || !AY) {
        fprintf(stderr, "Error: cannot allocate memory.\n");
        exit(1);
    }

  
    srand(time(NULL));
    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i == j)
                matrix_a[i * N + j] = 2.0*i*6;
            else
                matrix_a[i * N + j] = 1.0;
        }
    }
    for (int i = 0; i < N; ++i) {
        vector_b[i] = N + 1 *i *i;
        vector_x[i] = i;
    }

    norm_b = norma(vector_b, N);
    if (norm_b < 1e-14) {
        fprintf(stderr, "Error: b-vector is zero or very small.\n");
        free(matrix_a); free(vector_b); free(vector_x); free(Y); free(AY);
        exit(1);
    }

    double t_start = omp_get_wtime();

 
    while (residual_rel > EPSILON && iter < MAX_ITER) {
        // Y = A*x
        matrix_vector_multiply(matrix_a, vector_x, Y, N);
        // Y = Y - b
        #pragma omp parallel for schedule(runtime)
        for (int i = 0; i < N; i++) {
            Y[i] -= vector_b[i];
        }
        // AY = A*Y
        matrix_vector_multiply(matrix_a, Y, AY, N);
        // T = (Y, AY) / (AY, AY)
        T = scalar_multiply(Y, AY, N) / scalar_multiply(AY, AY, N);
        // x = x - T * Y
        #pragma omp parallel for schedule(runtime)
        for (int i = 0; i < N; i++) {
            vector_x[i] = vector_x[i] - T * Y[i];
        }
        // Пересчёт невязки: Y = A*x - b
        matrix_vector_multiply(matrix_a, vector_x, Y, N);
        #pragma omp parallel for schedule(runtime)
        for (int i = 0; i < N; i++) {
            Y[i] -= vector_b[i];
        }
        norm_r = norma(Y, N);
        residual_rel = norm_r / norm_b;
        iter++;
    }
    double t_end = omp_get_wtime();
    double total_time = t_end - t_start;

    res.iterations = iter;
    res.residual = residual_rel;
    res.time = total_time;

    // for (int i = 0; i < N; ++i) {
    //     printf( "x[%d] = %f\n",i ,vector_x[i]);
    // }

    free(matrix_a);
    free(vector_b);
    free(vector_x);
    free(Y);
    free(AY);
    return res;
}

int main(int argc, char *argv[]) {
    int N = 1000;        
    int num_threads = 4;   
    if (argc > 1) {
        N = atoi(argv[1]);
    }
    if (argc > 2) {
        num_threads = atoi(argv[2]);
    }
    omp_set_num_threads(num_threads);

    
    FILE* file = fopen("data4.txt", "a+");
    if (file == NULL) {
        perror("Error opening data4.txt");
        return 1;
    }
    fprintf(file, "Schedule_Type\tChunk_Size\tIterations\tResidual\tTime\n");


    omp_sched_t sched_types[3] = { omp_sched_static, omp_sched_dynamic, omp_sched_guided };

    const char* sched_names[3] = { "static", "dynamic", "guided" };

    int chunk_sizes[] = { 1, 10, 50, 100, 1000 };
    
    int num_chunk = sizeof(chunk_sizes) / sizeof(chunk_sizes[0]);

    // printf("Эксперимент: N = %d, потоков = %d\n", N, num_threads);

    for (int s = 0; s < 3; s++) {
        for (int c = 0; c < num_chunk; c++) {

            omp_set_schedule(sched_types[s], chunk_sizes[c]);

            ExperimentResult res = run_experiment(N);

            // printf("Schedule: %-8s, Chunk: %4d -> Iterations: %4d, Residual: %e, Time: %f sec\n",
            //        sched_names[s], chunk_sizes[c], res.iterations, res.residual, res.time);

            fprintf(file, "%s\t%d\t%d\t%e\t%f\n", sched_names[s], chunk_sizes[c], res.iterations, res.residual, res.time);
        }
    }
    fclose(file);
    return 0;
}




