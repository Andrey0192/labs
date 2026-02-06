#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <omp.h>

#define EPSILON 1e-5
#define MAX_ITER 1000

void matrix_vector_multiply(const double * matrix_a,const  double * vector_b,double* vector_c, int N){
    // result = A*x
    int j;
    #pragma omp parallel for private(j)
    for (int i = 0; i < N; ++i) {
        double sum = 0.0;
        for (j = 0; j < N; ++j) {
            sum += matrix_a[i*N+j]*vector_b[j];
        }
        vector_c[i] = sum;
    }
};

double scalar_multiply(const double *vector_a,const double *vector_b, int N){
    double sum=0.0;
    #pragma omp parallel for reduction(+:sum)
    for (int i = 0; i < N; ++i) {
        sum+=vector_a[i]*vector_b[i];
    }
    return sum ;
}

double norma (const double *vector_b, int N){
    double sum=0.0;
    #pragma omp parallel for
    for (int i = 0; i < N; ++i) {
        sum+= vector_b[i] * vector_b[i];
    }
    return sqrt(sum);

}

int main(int argc,char *argv[ ]) {
    int N = 1000;         
    int num_threads = 4; 

    if (argc > 1) {
        N = atoi(argv[1]);
    }
    if (argc > 2) {
        num_threads = atoi(argv[2]);
    }
    omp_set_num_threads(num_threads);

	double* matrix_a = (double*)calloc(N*N,sizeof(double));
    double* vector_b = (double*)calloc(N,sizeof(double));
    double * vector_x = (double*)calloc(N,sizeof(double));
	double* Y = (double*)calloc(N,sizeof(double));
	double* AY = (double*)calloc(N,sizeof(double));

    if (!matrix_a || !vector_b || !vector_x || !Y || !AY) {
        fprintf(stderr, "Error: cannot allocate memory.\n");
        return 1;
    }
    srand(time(NULL));
    // for (int i = 0; i < N; ++i) {
    //     for (int j = 0; j < N; ++j) {
    //         if (i == j) {
    //             matrix_a[i*N + j] = 2.0 ;
    //         } else {
    //             matrix_a[i*N + j] =  1.0;
    //         }
    //     }
    // }
    // for (int i = 0; i < N; ++i) {
    //     vector_b[i] = N+1;
    // }
    // for (int i = 0; i < N; ++i) {
    //     vector_x[i] = 0;
    // }




    for (int i = 0; i < N; ++i) {
        for (int j = 0; j < N; ++j) {
            if (i == j){
                matrix_a[i * N + j] = 2.0*i*6;
            }
            else {
                matrix_a[i * N + j] = 1.0;
            }
        }
    }
    for (int i = 0; i < N; ++i) {
        vector_b[i] = N + 1 *i *i;
        vector_x[i] = i;
    }


    int iter = 0;
    double residual_rel = 1.0;
    double norm_b =norma(vector_b,N);
    if (norm_b < 1e-10){
        fprintf(stderr, "Error: b-vector is zero or very small.\n");
        free(matrix_a );
        free(vector_b );
        free( vector_x);
        free(Y);
        free(AY);
        return 1;
    }

   
    double t_start = omp_get_wtime();

    while (residual_rel > EPSILON && iter < MAX_ITER){
        // y^n = A*x^n - b
        matrix_vector_multiply(matrix_a,vector_x,Y,N);
        #pragma omp parallel for
        for (int i = 0; i < N; i++) {
            Y[i] -= vector_b[i];
        }
        // Ay = A*y^n
        matrix_vector_multiply(matrix_a,Y,AY,N);
        // tau^n = (y, Ay) / (Ay, Ay)
        double T = scalar_multiply(Y,AY,N)/ scalar_multiply(AY,AY,N);
        // x^(n+1) = x^n - tau^n * y^n
        #pragma omp parallel for
        for (int i = 0; i < N; i++) {
            vector_x[i] = vector_x[i] - T * Y[i];
        }

        matrix_vector_multiply(matrix_a,vector_x,Y,N);
        #pragma omp parallel for
        for (int i = 0; i < N; i++) {
            Y[i] -= vector_b[i];
        }

        double norma_r= norma(Y,N);
        residual_rel =norma_r / norm_b;
        iter++;

    } 
    double t_end = omp_get_wtime();
    double total_time = (double)(t_end - t_start) / CLOCKS_PER_SEC;

    FILE* file =fopen("data2.txt","a+");
    if(file==NULL)
    {
        perror("Erro while opening data28.txt");
        return 1;
    }
    // fprintf(file,"time:%0.10f;iterations:%d;eplsilon:%f;THREADS:%d\n",total_time,iter,EPSILON,num_threads);
    fprintf(file, "%d,%.10f\n", num_threads, total_time);
    // for (int i = 0; i < N; ++i) {
    //     printf("x[%d] = %f\n", i, vector_x[i]);
    // }
    fclose(file);

    free(matrix_a );
    free(vector_b );
    free( vector_x);
    free(Y);
    free(AY);
    
    
    return 0;
}
