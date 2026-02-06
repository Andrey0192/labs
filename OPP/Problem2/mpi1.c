#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <mpi.h>

#define EPSILON 1e-5
#define MAX_ITER 1000

void local_matrix_vector_multiply(const double* local_A, const double* x, double* y, int local_rows, int N) {
    for (int i = 0; i < local_rows; i++) {
        double sum = 0.0;
        for (int j = 0; j < N; j++) {
            sum += local_A[i * N + j] * x[j];
        }
        y[i] = sum;
    }
}

double local_scalar_product(const double* a, const double* b, int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += a[i] * b[i];
    }
    return sum;
}

int main(int argc, char* argv[]) {
    int rank, size;
    MPI_Init(&argc, &argv); 
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);

    int N = 1000;
    if (argc > 1) {
        N = atoi(argv[1]);
    }

    int *sendcounts = malloc(size * sizeof(int));
    int *displs = malloc(size * sizeof(int));
    int base_rows = N / size;
    int remainder = N % size;
    for (int i = 0; i < size; i++) {
        sendcounts[i] = base_rows + (i < remainder ? 1 : 0);
    }
    displs[0] = 0;
    for (int i = 1; i < size; i++) {
        displs[i] = displs[i-1] + sendcounts[i-1];
    }
    int local_rows = sendcounts[rank];

    double* local_A = malloc(local_rows * N * sizeof(double));
    for (int i = 0; i < local_rows; i++) {
        int global_row = displs[rank] + i;
        for (int j = 0; j < N; j++) {
            local_A[i * N + j] = (global_row == j) ? 2.0 : 1.0;
        }
    }

    double* x = malloc(N * sizeof(double));
    double* b = malloc(N * sizeof(double));
    if (rank == 0) {
        for (int i = 0; i < N; i++) {
            x[i] = 0.0;
            b[i] = N + 1.0;
        }
    }
    MPI_Bcast(x, N, MPI_DOUBLE, 0, MPI_COMM_WORLD);
    MPI_Bcast(b, N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

    double* local_Y  = malloc(local_rows * sizeof(double));
    double* local_AY = malloc(local_rows * sizeof(double));

    double local_norm_b = 0.0;
    for (int i = 0; i < local_rows; i++) {
        int global_index = displs[rank] + i;
        local_norm_b += b[global_index] * b[global_index];
    }
    double norm_b;
    MPI_Allreduce(&local_norm_b, &norm_b, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
    norm_b = sqrt(norm_b);

    int iter = 0;
    double residual_rel = 1.0;
    double t_start = MPI_Wtime();

    while (residual_rel > EPSILON && iter < MAX_ITER) {
        local_matrix_vector_multiply(local_A, x, local_Y, local_rows, N);
        for (int i = 0; i < local_rows; i++) {
            int global_index = displs[rank] + i;
            local_Y[i] -= b[global_index];
        }
        double* global_Y = malloc(N * sizeof(double));
        MPI_Allgatherv(local_Y, local_rows, MPI_DOUBLE, global_Y, sendcounts, displs, MPI_DOUBLE, MPI_COMM_WORLD);
        local_matrix_vector_multiply(local_A, global_Y, local_AY, local_rows, N);
        free(global_Y);

        double local_num = local_scalar_product(local_Y, local_AY, local_rows);
        double local_den = local_scalar_product(local_AY, local_AY, local_rows);
        double global_num, global_den;
        MPI_Allreduce(&local_num, &global_num, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
        MPI_Allreduce(&local_den, &global_den, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
        double T = global_num / global_den;

        for (int i = 0; i < local_rows; i++) {
            int global_index = displs[rank] + i;
            x[global_index] -= T * local_Y[i];
        }
        MPI_Bcast(x, N, MPI_DOUBLE, 0, MPI_COMM_WORLD);

        local_matrix_vector_multiply(local_A, x, local_Y, local_rows, N);
        for (int i = 0; i < local_rows; i++) {
            int global_index = displs[rank] + i;
            local_Y[i] -= b[global_index];
        }

        double local_res_sq = local_scalar_product(local_Y, local_Y, local_rows);
        double global_res_sq;
        MPI_Allreduce(&local_res_sq, &global_res_sq, 1, MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);
        double res_norm = sqrt(global_res_sq);
        residual_rel = res_norm / norm_b;
        iter++;
    }
    double t_end = MPI_Wtime();
    double total_time = t_end - t_start;

    if (rank == 0) {
        FILE* file = fopen("data1.txt", "a+");
        fprintf(file, "Variant1: time:%f; iterations:%d; epsilon:%f\n", total_time, iter, EPSILON);
        fclose(file);
    }

    if (rank == 0) {
        for (int i = 0; i < N; i++) {
            printf("x[%d] = %f\n", i, x[i]);
        }
    }

    free(local_A);
    free(sendcounts);
    free(displs);
    free(x);
    free(b);
    free(local_Y);
    free(local_AY);
    MPI_Finalize();
    return 0;
}
