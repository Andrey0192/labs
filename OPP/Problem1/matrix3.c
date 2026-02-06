// #include <stdio.h>
// #include <stdbool.h>
// #include <stdlib.h>
// #include <time.h>
// #include <math.h>
// #include <omp.h>

// #define EPSILON 1e-14
// #define MAX_ITER 1000

// void matrix_vector_multiply(const double * matrix_a,const  double * vector_b,double* vector_c, int N){
//     // result = A*x
    
//     int j;
//     #pragma omp for private(j)
//     for (int i = 0; i < N; ++i) {
//         double sum = 0.0;
//         for (j = 0; j < N; ++j) {
//             sum += matrix_a[i*N+j]*vector_b[j];
//         }
//         vector_c[i] = sum;
//     }
// };

// void scalar_multiply(const double *vector_a,const double *vector_b, int N,double *sum){
//     #pragma omp for reduction(+:*sum)
//     for (int i = 0; i < N; ++i) {
//         *sum+=vector_a[i]*vector_b[i];
//     }

// }

// double norma (const double *vector_b, int N){
//     double sum=0.0;
//     #pragma omp for
//     for (int i = 0; i < N; ++i) {
//         sum+= vector_b[i] * vector_b[i];
//     }
//     return sqrt(sum);

// }
// double norma1 (const double *vector_b, int N){
//     double sum=0.0;
//     for (int i = 0; i < N; ++i) {
//         sum+= vector_b[i] * vector_b[i];
//     }
//     return sqrt(sum);

// }

// int main(int argc,char *argv[ ]) {
//     int N = 1000;

//     int i, j;
//     int iter = 0;
//     double residual_rel = 1.0;
//     double tau, norm_b, norm_r;
//     // double dot_yAy, dot_AyAy;
//     int done = 0;

//     if (argc > 1) {
//         N = atoi(argv[1]);
//     }

//     double* matrix_a = (double*)calloc(N*N,sizeof(double));
//     double* vector_b = (double*)calloc(N,sizeof(double));
//     double * vector_x = (double*)calloc(N,sizeof(double));
//     double* Y = (double*)calloc(N,sizeof(double));
//     double* AY = (double*)calloc(N,sizeof(double));
//     if (!matrix_a || !vector_b || !vector_x || !Y || !AY) {
//         fprintf(stderr, "Error: cannot allocate memory.\n");
//         return 1;
//     }
//     srand(time(NULL));
//     for (int i = 0; i < N; ++i) {
//         for (int j = 0; j < N; ++j) {
//             if (i == j) {
//                 matrix_a[i*N + j] = 2.0 ;
//             } else {
//                 matrix_a[i*N + j] =  1.0;
//             }
//         }
//     }
//     for (int i = 0; i < N; ++i) {
//         vector_b[i] = N + 1;
//     }
//     for (int i = 0; i < N; ++i) {
//         vector_x[i] = i;
//     }

//     norm_b =norma1(vector_b,N);
//     if (norm_b < 1e-14){
//         fprintf(stderr, "Error: b-vector is zero or very small.\n");
//         free(matrix_a );
//         free(vector_b );
//         free( vector_x);
//         free(Y);
//         free(AY);
//         return 1;
//     }

//     double t_start = omp_get_wtime();
//     double T;
//     double yay;
//     double ayay;
//     #pragma omp parallel shared(done, iter, residual_rel,T,yay,ayay,matrix_a, vector_b, vector_x,Y,AY,tau, norm_b, norm_r)
//     {
//     while (!done){
//         // y^n = A*x^n - b
//         matrix_vector_multiply(matrix_a,vector_x,Y,N);
//         #pragma omp  for
//         for (i = 0; i < N; i++) {
//             Y[i] -= vector_b[i];
//         }
//         // Ay = A*y^n
//         matrix_vector_multiply(matrix_a,Y,AY,N);
//         // tau^n = (y, Ay) / (Ay, Ay)
//          scalar_multiply(Y,AY,N,&yay);

//          scalar_multiply(AY,AY,N,&ayay );

//         #pragma omp single 
//         {
//              T = yay / ayay;
//         }
//         #pragma omp barrier
//         // x^(n+1) = x^n - tau^n * y^n
//         #pragma omp for
//         for ( i = 0; i < N; i++) {
//             vector_x[i] = vector_x[i] - T * Y[i];
//         }

//         matrix_vector_multiply(matrix_a,vector_x,Y,N);
//         #pragma omp  for
//         for ( i = 0; i < N; i++) {
//             Y[i] -= vector_b[i];
//         }



//         double local_norm_r = 0.0;
//         #pragma omp for reduction(+:local_norm_r)
//         for (i = 0; i < N; i++) {
//             local_norm_r += Y[i] * Y[i];
//             }

//         #pragma omp single
//         {
//             norm_r = sqrt(local_norm_r);
//             residual_rel = norm_r / norm_b;
//             iter++;
//             if (residual_rel <= EPSILON || iter >= MAX_ITER)
//                 done = 1;
//         }
//         #pragma omp barrier
//         } 
//     } 



//     double t_end = omp_get_wtime();
//     double total_time = (double)(t_end - t_start) / CLOCKS_PER_SEC;

//     FILE* file =fopen("data3.txt","a+");
//     if(file==NULL)
//     {
//         perror("Error occured while opening data28.txt");
//         return 1;
//     }
//     fprintf(file,"time:%0.10f;iterations:%d;eplsilon:%fn",total_time,iter,EPSILON);

//     fclose(file);

//     free(matrix_a );
//     free(vector_b );
//     free( vector_x);
//     free(Y);
//     free(AY);

//     return 0;
// }

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <omp.h>

#define EPSILON 1e-5
#define MAX_ITER 1000

double norma (const double *vector_b, int N){
    double sum=0.0;
    for (int i = 0; i < N; ++i) {
        sum+= vector_b[i] * vector_b[i];
    }
    return sqrt(sum);

}


int main(int argc, char *argv[]) {
    int N = 1000;         
    int num_threads = 4; 
    int iter = 0;
    double residual_rel = 1.0;
    double norm_r = 0.0;
    int done = 0;
    
    if (argc > 1) {
        N = atoi(argv[1]);
    }
    if (argc > 2) {
        num_threads = atoi(argv[2]);
    }

    double *matrix_a = (double*)calloc(N * N, sizeof(double));
    double *vector_b = (double*)calloc(N, sizeof(double));
    double *vector_x = (double*)calloc(N, sizeof(double));
    double *Y = (double*)calloc(N, sizeof(double));
    double *AY = (double*)calloc(N, sizeof(double));
    if (!matrix_a || !vector_b || !vector_x || !Y || !AY) {
        fprintf(stderr, "Error: cannot allocate memory.\n");
        return 1;
    }

    srand(time(NULL));
    // for (int i = 0; i < N; i++) {
    //     for (int j = 0; j < N; j++) {
    //         if (i == j)
    //             matrix_a[i * N + j] = 2.0;
    //         else
    //             matrix_a[i * N + j] = 1.0;
    //     }
    // }
    // for (int i = 0; i < N; i++) {
    //     vector_b[i] = N + 1;
    //     vector_x[i] = 0;
    // }
    
    // for (int i = 0; i < N; i++) {
    //     norm_b += vector_b[i] * vector_b[i];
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


    // printf("%f",norm_b);
    

    double norm_b =norma(vector_b,N);
    if (norm_b < 1e-15) {
        printf("%f",norm_b);
        fprintf(stderr, "Error: b-vector is zero or very small.\n");
        free(matrix_a); free(vector_b); free(vector_x); free(Y); free(AY);
        return 1;
    }
    
    double dotYAY = 0.0, dotAYAY = 0.0;
    double local_norm = 0.0;
    
    omp_set_num_threads(num_threads);
    double t_start = omp_get_wtime();
    #pragma omp parallel shared(done, iter, residual_rel, matrix_a, vector_b, vector_x, Y, AY, norm_b, N,dotYAY,dotAYAY,local_norm)
    {
        int a = omp_get_num_threads();
        int b = omp_get_thread_num();

        printf("hello all %d this %d\n",a,b);
        while (!done) {
            //  Y = A * vector_x
            #pragma omp for 
            for (int i = 0; i < N; i++) {
                double sum = 0.0;
                for (int j = 0; j < N; j++) {
                    sum += matrix_a[i * N + j] * vector_x[j];
                }
                Y[i] = sum;
            }
            //  Y = Y - vector_b
            #pragma omp for 
            for (int i = 0; i < N; i++) {
                Y[i] -= vector_b[i];
            }
            //  AY = A * Y
            #pragma omp for
            for (int i = 0; i < N; i++) {
                double sum = 0.0;
                for (int j = 0; j < N; j++) {
                    sum += matrix_a[i * N + j] * Y[j];
                }
                AY[i] = sum;
            }
            //T = (Y, AY) / (AY, AY)
            {

                #pragma omp for reduction(+:dotAYAY) 
                for (int i = 0; i < N; i++) {
                    dotAYAY += AY[i] * AY[i];
                }

                #pragma omp for reduction(+:dotYAY) 
                for (int i = 0; i < N; i++) {
                    dotYAY  += Y[i] * AY[i];
                }
                
                double T;
                #pragma omp single
                {
                    if (fabs(dotAYAY) < 1e-20) {
                        printf("Method breakdown at iter = %d\n", iter);
                        dotAYAY = 1e-20;
                    }
                    T = dotYAY / dotAYAY;
                    // vector_x = vector_x - T * Y

                }
                
                #pragma omp for 
                for (int i = 0; i < N; i++) {
                    vector_x[i] = vector_x[i] - T * Y[i];
                }
            }
            //  Y = A * vector_x - vector_b
            #pragma omp for 
            for (int i = 0; i < N; i++) {
                double sum = 0.0;
                for (int j = 0; j < N; j++) {
                    sum += matrix_a[i * N + j] * vector_x[j];
                }
                Y[i] = sum - vector_b[i];
            }
            // local_norm = ||Y||^2
            {
                #pragma omp for reduction(+:local_norm)
                for (int i = 0; i < N; i++) {
                    local_norm += Y[i] * Y[i];
                }
                #pragma omp single
                {
                    norm_r = sqrt(local_norm);
                    residual_rel = norm_r / norm_b;
                    iter++;
                    if (residual_rel <= EPSILON || iter >= MAX_ITER)
                        done = 1;
                    local_norm =0;
                }
            }
            #pragma omp barrier
        } 
    } 
    
    double t_end = omp_get_wtime();
    double total_time = t_end - t_start;  
    
    FILE *file = fopen("data3.txt", "a+");
    if (file == NULL) {
        perror("Error occurred while opening data2.txt");
        return 1;
    }
    fprintf(file, "%d,%.10f\n", num_threads, total_time);
    // for (int i = 0; i < N; ++i) {
    //     fprintf(file,"x[%d] = %f;", i, vector_x[i]);
    // }
    fclose(file);
    
    
    free(matrix_a);
    free(vector_b);
    free(vector_x);
    free(Y);
    free(AY);
    
    return 0;
}
