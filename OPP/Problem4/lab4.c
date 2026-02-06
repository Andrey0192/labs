// // // // // // // #include <mpi.h>
// // // // // // // #include <stdio.h>
// // // // // // // #include <stdlib.h>
// // // // // // // #include <string.h>

// // // // // // // #define ALIVE 1
// // // // // // // #define DEAD 0

// // // // // // // // Подсчёт количества живых соседей с периодическими границами
// // // // // // // int count_neighbors(int **board, int x, int y, int rows, int cols) {
// // // // // // //     int count = 0;
// // // // // // //     for (int i = -1; i <= 1; i++) {
// // // // // // //         for (int j = -1; j <= 1; j++) {
// // // // // // //             if (i == 0 && j == 0) continue;
// // // // // // //             int row = (x + i + rows) % rows;
// // // // // // //             int col = (y + j + cols) % cols;
// // // // // // //             count += board[row][col];
// // // // // // //         }
// // // // // // //     }
// // // // // // //     return count;
// // // // // // // }

// // // // // // // // Проверка совпадения двух массивов
// // // // // // // int is_equal(int **a, int **b, int rows, int cols) {
// // // // // // //     for (int i = 0; i < rows; i++)
// // // // // // //         if (memcmp(a[i], b[i], cols * sizeof(int))) return 0;
// // // // // // //     return 1;
// // // // // // // }

// // // // // // // int main(int argc, char *argv[]) {
// // // // // // //     MPI_Init(&argc, &argv);

// // // // // // //     int rank, size;
// // // // // // //     MPI_Comm_rank(MPI_COMM_WORLD, &rank);
// // // // // // //     MPI_Comm_size(MPI_COMM_WORLD, &size);

// // // // // // //     const int X = 100, Y = 100;

// // // // // // //     int rows_per_proc = (X + size - 1) / size;
// // // // // // //     int start_row = rank * rows_per_proc;
// // // // // // //     int end_row = (rank + 1) * rows_per_proc < X ? (rank + 1) * rows_per_proc : X;
// // // // // // //     rows_per_proc = end_row - start_row;

// // // // // // //     int **board = malloc((rows_per_proc + 2) * sizeof(int*));
// // // // // // //     int **new_board = malloc((rows_per_proc + 2) * sizeof(int*));
// // // // // // //     for (int i = 0; i < rows_per_proc + 2; i++) {
// // // // // // //         board[i] = calloc(Y, sizeof(int));
// // // // // // //         new_board[i] = calloc(Y, sizeof(int));
// // // // // // //     }

// // // // // // //     if (rank == 0) {
// // // // // // //         board[1][2] = board[2][3] = board[3][1] = board[3][2] = board[3][3] = ALIVE;
// // // // // // //     }

// // // // // // //     int iteration = 0;
// // // // // // //     int finished = 0;
// // // // // // //     MPI_Request requests[4];

// // // // // // //     while (!finished) {
// // // // // // //         iteration++;

// // // // // // //         MPI_Isend(board[1], Y, MPI_INT, (rank - 1 + size) % size, 0, MPI_COMM_WORLD, &requests[0]);
// // // // // // //         MPI_Isend(board[rows_per_proc], Y, MPI_INT, (rank + 1) % size, 1, MPI_COMM_WORLD, &requests[1]);
// // // // // // //         MPI_Irecv(board[0], Y, MPI_INT, (rank - 1 + size) % size, 1, MPI_COMM_WORLD, &requests[2]);
// // // // // // //         MPI_Irecv(board[rows_per_proc + 1], Y, MPI_INT, (rank + 1) % size, 0, MPI_COMM_WORLD, &requests[3]);

// // // // // // //         for (int i = 2; i < rows_per_proc; i++) {
// // // // // // //             for (int j = 0; j < Y; j++) {
// // // // // // //                 int neighbors = count_neighbors(board, i, j, rows_per_proc + 2, Y);
// // // // // // //                 new_board[i][j] = (board[i][j] == ALIVE && (neighbors == 2 || neighbors == 3)) ||
// // // // // // //                                   (board[i][j] == DEAD && neighbors == 3) ? ALIVE : DEAD;
// // // // // // //             }
// // // // // // //         }

// // // // // // //         MPI_Waitall(4, requests, MPI_STATUSES_IGNORE);

// // // // // // //         for (int i = 1; i <= rows_per_proc; i += (i == 1 ? rows_per_proc - 1 : 1)) {
// // // // // // //             for (int j = 0; j < Y; j++) {
// // // // // // //                 int neighbors = count_neighbors(board, i, j, rows_per_proc + 2, Y);
// // // // // // //                 new_board[i][j] = (board[i][j] == ALIVE && (neighbors == 2 || neighbors == 3)) ||
// // // // // // //                                   (board[i][j] == DEAD && neighbors == 3) ? ALIVE : DEAD;
// // // // // // //             }
// // // // // // //         }

// // // // // // //         int local_finished = is_equal(board, new_board, rows_per_proc + 2, Y);
// // // // // // //         int global_finished;
// // // // // // //         MPI_Allreduce(&local_finished, &global_finished, 1, MPI_INT, MPI_LAND, MPI_COMM_WORLD);

// // // // // // //         finished = global_finished;

// // // // // // //         int **temp = board;
// // // // // // //         board = new_board;
// // // // // // //         new_board = temp;
// // // // // // //     }

// // // // // // //     if (rank == 0) printf("Simulation completed in %d iterations\n", iteration);

// // // // // // //     for (int i = 0; i < rows_per_proc + 2; i++) {
// // // // // // //         free(board[i]);
// // // // // // //         free(new_board[i]);
// // // // // // //     }
// // // // // // //     free(board);
// // // // // // //     free(new_board);

// // // // // // //     MPI_Finalize();
// // // // // // //     return 0;
// // // // // // // }










// // // // // // /* life_mpi.c */
// // // // // // #include <mpi.h>
// // // // // // #include <stdio.h>
// // // // // // #include <stdlib.h>
// // // // // // #include <string.h>

// // // // // // /* Получить индекс ячейки (i,j) в массиве с шириной Y */
// // // // // // static inline int idx(int i, int j, int Y) {
// // // // // //     return i * Y + j;
// // // // // // }

// // // // // // int main(int argc, char *argv[]) {
// // // // // //     MPI_Init(&argc, &argv);

// // // // // //     int rank, size;
// // // // // //     MPI_Comm_rank(MPI_COMM_WORLD, &rank);
// // // // // //     MPI_Comm_size(MPI_COMM_WORLD, &size);

// // // // // //     if (argc < 3) {
// // // // // //         if (rank == 0)
// // // // // //             fprintf(stderr, "Использование: %s X Y\n", argv[0]);
// // // // // //         MPI_Finalize();
// // // // // //         return 1;
// // // // // //     }

// // // // // //     int X = atoi(argv[1]);  /* число строк всего массива */
// // // // // //     int Y = atoi(argv[2]);  /* число столбцов */
// // // // // //     if (X % size != 0) {
// // // // // //         if (rank == 0)
// // // // // //             fprintf(stderr, "Ошибка: X (%d) должно делиться на число процессов (%d)\n", X, size);
// // // // // //         MPI_Finalize();
// // // // // //         return 1;
// // // // // //     }

// // // // // //     int local_rows = X / size;      /* число строк на процесс */
// // // // // //     int rows = local_rows + 2;      /* +2 для двух «призрачных» границ */
// // // // // //     int cells = rows * Y;

// // // // // //     /* Выделяем массивы */
// // // // // //     int *curr    = calloc(cells, sizeof(int));
// // // // // //     int *next    = calloc(cells, sizeof(int));
// // // // // //     int *initial = calloc(cells, sizeof(int));
// // // // // //     if (!curr || !next || !initial) {
// // // // // //         fprintf(stderr, "Ошибка выделения памяти\n");
// // // // // //         MPI_Abort(MPI_COMM_WORLD, 1);
// // // // // //     }

// // // // // //     /* Инициализируем «клейдер» в глобальных координатах:
// // // // // //        (1,2), (2,3), (3,1), (3,2), (3,3) */
// // // // // //     int glider[5][2] = {{1,2},{2,3},{3,1},{3,2},{3,3}};
// // // // // //     for (int k = 0; k < 5; k++) {
// // // // // //         int gi = glider[k][0], gj = glider[k][1];
// // // // // //         int owner = gi / local_rows;
// // // // // //         if (owner == rank) {
// // // // // //             int local_i = (gi % local_rows) + 1;
// // // // // //             curr[idx(local_i, gj, Y)] = 1;
// // // // // //         }
// // // // // //     }
// // // // // //     /* Сохраняем исходное состояние для проверки повтора */
// // // // // //     memcpy(initial, curr, cells * sizeof(int));

// // // // // //     int up   = (rank - 1 + size) % size;
// // // // // //     int down = (rank + 1) % size;
// // // // // //     MPI_Request reqs[4];
// // // // // //     MPI_Status  stats[4];

// // // // // //     int iteration = 0;
// // // // // //     while (1) {
// // // // // //         iteration++;

// // // // // //         /* Обмен «призрачными» строками (неблокирующие) */
// // // // // //         MPI_Irecv(curr + idx(0,    0, Y), Y, MPI_INT, up,   0, MPI_COMM_WORLD, &reqs[0]);
// // // // // //         MPI_Irecv(curr + idx(rows-1,0, Y), Y, MPI_INT, down, 1, MPI_COMM_WORLD, &reqs[1]);
// // // // // //         MPI_Isend(curr + idx(1,    0, Y), Y, MPI_INT, up,   1, MPI_COMM_WORLD, &reqs[2]);
// // // // // //         MPI_Isend(curr + idx(local_rows,0, Y), Y, MPI_INT, down, 0, MPI_COMM_WORLD, &reqs[3]);

// // // // // //         /* Считаем внутренние строки, не затрагивая первую и последнюю */
// // // // // //         for (int i = 2; i <= local_rows-1; i++) {
// // // // // //             for (int j = 0; j < Y; j++) {
// // // // // //                 int sum = 0;
// // // // // //                 /* суммируем 8 соседей с учётом циклических столбцов */
// // // // // //                 for (int di = -1; di <= 1; di++)
// // // // // //                     for (int dj = -1; dj <= 1; dj++) {
// // // // // //                         if (di==0 && dj==0) continue;
// // // // // //                         int ni = i + di;
// // // // // //                         int nj = (j + dj + Y) % Y;
// // // // // //                         sum += curr[idx(ni, nj, Y)];
// // // // // //                     }
// // // // // //                 int cur = curr[idx(i, j, Y)];
// // // // // //                 next[idx(i, j, Y)] = (sum==3 || (cur==1 && sum==2)) ? 1 : 0;
// // // // // //             }
// // // // // //         }

// // // // // //         /* Ждём приёма граничных строк, чтобы посчитать крайние локальные строки */
// // // // // //         MPI_Waitall(2, reqs, stats);

// // // // // //         for (int i_edge = 1; i_edge <= local_rows; i_edge += (local_rows-1)) {
// // // // // //             for (int j = 0; j < Y; j++) {
// // // // // //                 int sum = 0;
// // // // // //                 for (int di = -1; di <= 1; di++)
// // // // // //                     for (int dj = -1; dj <= 1; dj++) {
// // // // // //                         if (di==0 && dj==0) continue;
// // // // // //                         int ni = i_edge + di;
// // // // // //                         int nj = (j + dj + Y) % Y;
// // // // // //                         sum += curr[idx(ni, nj, Y)];
// // // // // //                     }
// // // // // //                 int cur = curr[idx(i_edge, j, Y)];
// // // // // //                 next[idx(i_edge, j, Y)] = (sum==3 || (cur==1 && sum==2)) ? 1 : 0;
// // // // // //             }
// // // // // //         }

// // // // // //         /* Ждём завершения отправок, затем меняем указатели */
// // // // // //         MPI_Waitall(4, reqs, stats);
// // // // // //         int *tmp = curr; curr = next; next = tmp;

// // // // // //         /* Проверка: совпало ли состояние со стартовым */
// // // // // //         int local_same = 1;
// // // // // //         for (int i = 1; i <= local_rows && local_same; i++)
// // // // // //             for (int j = 0; j < Y; j++)
// // // // // //                 if (curr[idx(i,j,Y)] != initial[idx(i,j,Y)]) {
// // // // // //                     local_same = 0;
// // // // // //                     break;
// // // // // //                 }
// // // // // //         int global_same;
// // // // // //         MPI_Allreduce(&local_same, &global_same, 1, MPI_INT, MPI_LAND, MPI_COMM_WORLD);

// // // // // //         if (global_same) {
// // // // // //             if (rank == 0)
// // // // // //                 printf("Состояние повторилось на итерации %d. Завершение.\n", iteration);
// // // // // //             break;
// // // // // //         }
// // // // // //     }

// // // // // //     free(curr);
// // // // // //     free(next);
// // // // // //     free(initial);
// // // // // //     MPI_Finalize();
// // // // // //     return 0;
// // // // // // }










// // // // // /* lab4.c — Параллельная «Игра Жизнь» с 1-D декомпозицией по строкам и циклическими границами.
// // // // //  * Завершение при повторе состояния всего массива, обмен флагов — MPI_Ialltoall.
// // // // //  *
// // // // //  * Сборка: mpicc -O2 -std=c11 lab4.c -o lab4
// // // // //  * Запуск:   mpirun --oversubscribe -np <P> ./lab4 X Y
// // // // //  */

// // // // // #include <mpi.h>
// // // // // #include <stdio.h>
// // // // // #include <stdlib.h>

// // // // // #define ALIVE 1
// // // // // #define DEAD  0
// // // // // #define MAX_ITERS 10000

// // // // // static inline int idx(int i, int j, int cols) {
// // // // //     return i * cols + j;
// // // // // }

// // // // // /* FNV-1a-хэш для блока */
// // // // // static unsigned long long hash_block(const unsigned char *b, int rows, int cols) {
// // // // //     unsigned long long h = 14695981039346656037ULL;
// // // // //     for (int i = 1; i <= rows; ++i)
// // // // //         for (int j = 0; j < cols; ++j)
// // // // //             h = (h ^ b[idx(i, j, cols)]) * 1099511628211ULL;
// // // // //     return h;
// // // // // }

// // // // // /* Счёт соседей (тороидальное по горизонтали) */
// // // // // static inline int count_neighbors(const unsigned char *b, int i, int j, int rows, int cols) {
// // // // //     int jp = (j - 1 + cols) % cols;
// // // // //     int jn = (j + 1) % cols;
// // // // //     return
// // // // //         b[idx(i-1, jp, cols)] + b[idx(i-1, j,  cols)] + b[idx(i-1, jn, cols)] +
// // // // //         b[idx(i,   jp, cols)]                         +    b[idx(i,   jn, cols)] +
// // // // //         b[idx(i+1, jp, cols)] + b[idx(i+1, j,  cols)] + b[idx(i+1, jn, cols)];
// // // // // }

// // // // // int main(int argc, char **argv) {
// // // // //     MPI_Init(&argc,&argv);
// // // // //     int rank, size;
// // // // //     MPI_Comm_rank(MPI_COMM_WORLD,&rank);
// // // // //     MPI_Comm_size(MPI_COMM_WORLD,&size);

// // // // //     if (argc!=3) {
// // // // //         if(rank==0) fprintf(stderr,"Usage: %s X Y\n",argv[0]);
// // // // //         MPI_Abort(MPI_COMM_WORLD,1);
// // // // //     }
// // // // //     int X = atoi(argv[1]), Y = atoi(argv[2]);
// // // // //     if (X<4||Y<4) {
// // // // //         if(rank==0) fprintf(stderr,"Grid must be at least 4×4\n");
// // // // //         MPI_Abort(MPI_COMM_WORLD,1);
// // // // //     }

// // // // //     /* 1-D декомпозиция по строкам */
// // // // //     int base = X/size, extra = X%size;
// // // // //     int local_rows = base + (rank<extra);
// // // // //     int offset = rank*base + (rank<extra?rank:extra);

// // // // //     /* Поля + «ореолы» */
// // // // //     unsigned char *curr = calloc((local_rows+2)*Y,1);
// // // // //     unsigned char *next = calloc((local_rows+2)*Y,1);

// // // // //     /* Инициализация глайдера на rank 0 */
// // // // //     if(rank==0){
// // // // //         int glider[5][2]={{1,2},{2,3},{3,1},{3,2},{3,3}};
// // // // //         for(int k=0;k<5;++k){
// // // // //             int gx=glider[k][0], gy=glider[k][1];
// // // // //             int owner = (gx < extra*(base+1)) ? gx/(base+1) : (gx-extra)/base;
// // // // //             if(owner==0){
// // // // //                 int li = gx - offset + 1;
// // // // //                 curr[idx(li,gy,Y)] = ALIVE;
// // // // //             }
// // // // //         }
// // // // //     }
// // // // //     MPI_Barrier(MPI_COMM_WORLD);

// // // // //     /* Хэш исходного состояния */
// // // // //     unsigned long long first_hash = hash_block(curr,local_rows,Y);

// // // // //     int up    = (rank-1+size)%size;
// // // // //     int down  = (rank+1)%size;
// // // // //     unsigned char stop_flag, *all_flags = malloc(size);
// // // // //     MPI_Request req_s_up, req_s_dn, req_r_up, req_r_dn, req_flags;

// // // // //     int iter;
// // // // //     for(iter=1; iter<=MAX_ITERS; ++iter){
// // // // //         /* 1. Отправка первой строки вверх */
// // // // //         MPI_Isend(&curr[idx(1,0,Y)],       Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &req_s_up);
// // // // //         /* 2. Отправка последней строки вниз */
// // // // //         MPI_Isend(&curr[idx(local_rows,0,Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &req_s_dn);
// // // // //         /* 3. Приём «ореола» последней строки от вверх */
// // // // //         MPI_Irecv(&curr[idx(0,0,Y)],       Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &req_r_up);
// // // // //         /* 4. Приём «ореола» первой строки от вниз */
// // // // //         MPI_Irecv(&curr[idx(local_rows+1,0,Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &req_r_dn);

// // // // //         /* 7. Вычисление внутренних строк */
// // // // //         for(int i=2;i<=local_rows-1;++i)
// // // // //             for(int j=0;j<Y;++j){
// // // // //                 int n = count_neighbors(curr,i,j,local_rows,Y);
// // // // //                 next[idx(i,j,Y)] = (n==3 || (n==2 && curr[idx(i,j,Y)]));
// // // // //             }

// // // // //         /* 8–9. Ждать отправки/приёма сверху */
// // // // //         MPI_Wait(&req_s_up, MPI_STATUS_IGNORE);
// // // // //         MPI_Wait(&req_r_up, MPI_STATUS_IGNORE);
// // // // //         /* 10. Расчёт строки i=1 */
// // // // //         for(int j=0;j<Y;++j){
// // // // //             int n = count_neighbors(curr,1,j,local_rows,Y);
// // // // //             next[idx(1,j,Y)] = (n==3 || (n==2 && curr[idx(1,j,Y)]));
// // // // //         }

// // // // //         /* 11–12. Ждать отправки/приёма снизу */
// // // // //         MPI_Wait(&req_s_dn, MPI_STATUS_IGNORE);
// // // // //         MPI_Wait(&req_r_dn, MPI_STATUS_IGNORE);
// // // // //         /* 13. Расчёт строки i=local_rows */
// // // // //         for(int j=0;j<Y;++j){
// // // // //             int n = count_neighbors(curr,local_rows,j,local_rows,Y);
// // // // //             next[idx(local_rows,j,Y)] = (n==3 || (n==2 && curr[idx(local_rows,j,Y)]));
// // // // //         }

// // // // //         /* swap буферов */
// // // // //         unsigned char *tmp = curr; curr = next; next = tmp;

// // // // //         /* 5. Проверка повторения */
// // // // //         stop_flag = (hash_block(curr, local_rows, Y) == first_hash);

// // // // //         /* 6 & 14. Обмен флагами со всеми через MPI_Ialltoall */
// // // // //         MPI_Ialltoall(&stop_flag, 1, MPI_UNSIGNED_CHAR,
// // // // //                       all_flags, 1, MPI_UNSIGNED_CHAR,
// // // // //                       MPI_COMM_WORLD, &req_flags);
// // // // //         MPI_Wait(&req_flags, MPI_STATUS_IGNORE);

// // // // //         /* 15. Остановка, если все флаги == 1 */
// // // // //         int all_stop = 1;
// // // // //         for(int p=0;p<size;++p) all_stop &= all_flags[p];
// // // // //         MPI_Bcast(&all_stop,1,MPI_INT,0,MPI_COMM_WORLD);
// // // // //         if(all_stop){
// // // // //             if(rank==0) printf("Detected repetition at iteration %d\n", iter);
// // // // //             break;
// // // // //         }
// // // // //     }

// // // // //     /* Сбор и сохранение финального поля */
// // // // //     int *rcv=NULL,*disp=NULL;
// // // // //     if(rank==0){
// // // // //         rcv  = malloc(size*sizeof(int));
// // // // //         disp = malloc(size*sizeof(int));
// // // // //     }
// // // // //     int sb = local_rows*Y;
// // // // //     MPI_Gather(&sb,1,MPI_INT, rcv,1,MPI_INT,0,MPI_COMM_WORLD);
// // // // //     if(rank==0){
// // // // //         disp[0]=0;
// // // // //         for(int p=1;p<size;++p) disp[p]=disp[p-1]+rcv[p-1];
// // // // //     }
// // // // //     unsigned char *all=NULL;
// // // // //     if(rank==0) all=malloc(X*Y);
// // // // //     MPI_Gatherv(&curr[idx(1,0,Y)], sb, MPI_UNSIGNED_CHAR,
// // // // //                 all, rcv, disp, MPI_UNSIGNED_CHAR,
// // // // //                 0,MPI_COMM_WORLD);
// // // // //     if(rank==0){
// // // // //         FILE *f=fopen("output.txt","w");
// // // // //         for(int i=0;i<X;++i){
// // // // //             for(int j=0;j<Y;++j) fputc(all[idx(i,j,Y)]? 'O':'.',f);
// // // // //             fputc('\n',f);
// // // // //         }
// // // // //         fclose(f);
// // // // //     }

// // // // //     free(curr); free(next); free(all_flags);
// // // // //     if(rank==0){ free(rcv); free(disp); free(all); }
// // // // //     MPI_Finalize();
// // // // //     return 0;
// // // // // }


// // // // /* lab4.c — MPI-реализация «Игры Жизнь» с одномерной декомпозицией по строкам и циклическими границами.
// // // //  * Порядок в каждой итерации строго соответствует шагам 1–15 из методички.
// // // //  * Стоп-флаг пропускается на первой итерации, чтобы не ловить исходное состояние.
// // // //  *
// // // //  * Сборка: mpicc -O2 -std=c11 lab4.c -o lab4
// // // //  * Запуск:  mpirun --oversubscribe -np <P> ./lab4 X Y
// // // //  */

// // // // #include <mpi.h>
// // // // #include <stdio.h>
// // // // #include <stdlib.h>

// // // // #define ALIVE 1
// // // // #define DEAD  0
// // // // #define MAX_ITERS 10000

// // // // static inline int idx(int i, int j, int cols) {
// // // //     return i * cols + j;
// // // // }

// // // // /* FNV-1a-хэш без «ореолов» */
// // // // static unsigned long long hash_block(const unsigned char *b, int rows, int cols) {
// // // //     unsigned long long h = 14695981039346656037ULL;
// // // //     for (int i = 1; i <= rows; ++i)
// // // //         for (int j = 0; j < cols; ++j)
// // // //             h = (h ^ b[idx(i, j, cols)]) * 1099511628211ULL;
// // // //     return h;
// // // // }

// // // // /* Соседи: тороидально по горизонтали */
// // // // static inline int count_neighbors(const unsigned char *b, int i, int j, int rows, int cols) {
// // // //     int jp = (j - 1 + cols) % cols;
// // // //     int jn = (j + 1) % cols;
// // // //     return
// // // //         b[idx(i-1, jp, cols)] + b[idx(i-1, j,   cols)] + b[idx(i-1, jn, cols)] +
// // // //         b[idx(i,   jp, cols)]                         +    b[idx(i,   jn, cols)] +
// // // //         b[idx(i+1, jp, cols)] + b[idx(i+1, j,   cols)] + b[idx(i+1, jn, cols)];
// // // // }

// // // // int main(int argc, char **argv) {
// // // //     MPI_Init(&argc, &argv);
// // // //     int rank, size;
// // // //     MPI_Comm_rank(MPI_COMM_WORLD, &rank);
// // // //     MPI_Comm_size(MPI_COMM_WORLD, &size);

// // // //     if (argc != 3) {
// // // //         if (rank == 0) fprintf(stderr, "Usage: %s X Y\n", argv[0]);
// // // //         MPI_Abort(MPI_COMM_WORLD, 1);
// // // //     }
// // // //     int X = atoi(argv[1]), Y = atoi(argv[2]);
// // // //     if (X < 4 || Y < 4) {
// // // //         if (rank == 0) fprintf(stderr, "Grid must be at least 4×4\n");
// // // //         MPI_Abort(MPI_COMM_WORLD, 1);
// // // //     }

// // // //     /* 1-D декомпозиция по строкам */
// // // //     int base = X / size, extra = X % size;
// // // //     int local_rows = base + (rank < extra);
// // // //     int offset = rank * base + (rank < extra ? rank : extra);

// // // //     /* Поля с двумя «ореолами» */
// // // //     unsigned char *curr = calloc((local_rows + 2) * Y, 1);
// // // //     unsigned char *next = calloc((local_rows + 2) * Y, 1);

// // // //     /* Инициализация глайдера на rank 0 */
// // // //     if (rank == 0) {
// // // //         int glider[5][2] = {{1,2},{2,3},{3,1},{3,2},{3,3}};
// // // //         for (int k = 0; k < 5; ++k) {
// // // //             int gx = glider[k][0], gy = glider[k][1];
// // // //             int owner = (gx < extra * (base + 1))
// // // //                       ? gx / (base + 1)
// // // //                       : (gx - extra) / base;
// // // //             if (owner == 0) {
// // // //                 int li = gx - offset + 1;  /* +1 из-за верхнего ореола */
// // // //                 curr[idx(li, gy, Y)] = ALIVE;
// // // //             }
// // // //         }
// // // //     }
// // // //     MPI_Barrier(MPI_COMM_WORLD);

// // // //     /* Хэш исходного состояния */
// // // //     unsigned long long first_hash = hash_block(curr, local_rows, Y);

// // // //     int up   = (rank - 1 + size) % size;
// // // //     int down = (rank + 1) % size;
// // // //     unsigned char stop_flag, *all_flags = malloc(size);
// // // //     MPI_Request req_s_up, req_s_dn, req_r_up, req_r_dn, req_flags;

// // // //     for (int iter = 1; iter <= MAX_ITERS; ++iter) {
// // // //         /* 1. MPI_Isend первой реальной строки вверх */
// // // //         MPI_Isend(&curr[idx(1, 0, Y)],         Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &req_s_up);
// // // //         /* 2. MPI_Isend последней реальной строки вниз */
// // // //         MPI_Isend(&curr[idx(local_rows, 0, Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &req_s_dn);
// // // //         /* 3. MPI_Irecv «ореола» последней строки от вверх */
// // // //         MPI_Irecv(&curr[idx(0, 0, Y)],         Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &req_r_up);
// // // //         /* 4. MPI_Irecv «ореола» первой строки от вниз */
// // // //         MPI_Irecv(&curr[idx(local_rows+1, 0, Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &req_r_dn);

// // // //         /* 5. Вычислить флаг останова (пропустить на первой итерации) */
// // // //         if (iter == 1) {
// // // //             stop_flag = 0;
// // // //         } else {
// // // //             stop_flag = (hash_block(curr, local_rows, Y) == first_hash) ? 1 : 0;
// // // //         }

// // // //         /* 6. MPI_Ialltoall обмен флагами */
// // // //         MPI_Ialltoall(&stop_flag, 1, MPI_UNSIGNED_CHAR,
// // // //                       all_flags, 1, MPI_UNSIGNED_CHAR,
// // // //                       MPI_COMM_WORLD, &req_flags);

// // // //         /* 7. Вычислить внутренние строки (i = 2 … local_rows-1) */
// // // //         for (int i = 2; i <= local_rows - 1; ++i) {
// // // //             for (int j = 0; j < Y; ++j) {
// // // //                 int n = count_neighbors(curr, i, j, local_rows, Y);
// // // //                 next[idx(i, j, Y)] = (n == 3 || (n == 2 && curr[idx(i, j, Y)]));
// // // //             }
// // // //         }

// // // //         /* 8. MPI_Wait на отправку вверх */
// // // //         MPI_Wait(&req_s_up, MPI_STATUS_IGNORE);
// // // //         /* 9. MPI_Wait на приём «ореола» сверху */
// // // //         MPI_Wait(&req_r_up, MPI_STATUS_IGNORE);

// // // //         /* 10. Вычислить первую реальную строку (i = 1) */
// // // //         for (int j = 0; j < Y; ++j) {
// // // //             int n = count_neighbors(curr, 1, j, local_rows, Y);
// // // //             next[idx(1, j, Y)] = (n == 3 || (n == 2 && curr[idx(1, j, Y)]));
// // // //         }

// // // //         /* 11. MPI_Wait на отправку вниз */
// // // //         MPI_Wait(&req_s_dn, MPI_STATUS_IGNORE);
// // // //         /* 12. MPI_Wait на приём «ореола» снизу */
// // // //         MPI_Wait(&req_r_dn, MPI_STATUS_IGNORE);

// // // //         /* 13. Вычислить последнюю реальную строку (i = local_rows) */
// // // //         for (int j = 0; j < Y; ++j) {
// // // //             int n = count_neighbors(curr, local_rows, j, local_rows, Y);
// // // //             next[idx(local_rows, j, Y)] = (n == 3 || (n == 2 && curr[idx(local_rows, j, Y)]));
// // // //         }

// // // //         /* 14. MPI_Wait на обмен флагами */
// // // //         MPI_Wait(&req_flags, MPI_STATUS_IGNORE);

// // // //         /* 15. Проверить: если все флаги == 1, остановиться */
// // // //         int all_stop = 1;
// // // //         for (int p = 0; p < size; ++p) all_stop &= all_flags[p];
// // // //         MPI_Bcast(&all_stop, 1, MPI_INT, 0, MPI_COMM_WORLD);
// // // //         if (all_stop) {
// // // //             if (rank == 0) printf("Detected repetition at iteration %d\n", iter);
// // // //             break;
// // // //         }

// // // //         /* Подготовка к следующей итерации: swap */
// // // //         unsigned char *tmp = curr;
// // // //         curr = next;
// // // //         next = tmp;
// // // //     }

// // // //     /* Сбор финального поля на rank 0 и запись в output.txt */
// // // //     int *rcv = NULL, *disp = NULL;
// // // //     if (rank == 0) {
// // // //         rcv  = malloc(size * sizeof(int));
// // // //         disp = malloc(size * sizeof(int));
// // // //     }
// // // //     int sendcnt = local_rows * Y;
// // // //     MPI_Gather(&sendcnt, 1, MPI_INT, rcv, 1, MPI_INT, 0, MPI_COMM_WORLD);
// // // //     if (rank == 0) {
// // // //         disp[0] = 0;
// // // //         for (int p = 1; p < size; ++p)
// // // //             disp[p] = disp[p-1] + rcv[p-1];
// // // //     }
// // // //     unsigned char *whole = NULL;
// // // //     if (rank == 0) whole = malloc(X * Y);
// // // //     MPI_Gatherv(&curr[idx(1, 0, Y)], sendcnt, MPI_UNSIGNED_CHAR,
// // // //                 whole, rcv, disp, MPI_UNSIGNED_CHAR,
// // // //                 0, MPI_COMM_WORLD);
// // // //     if (rank == 0) {
// // // //         FILE *f = fopen("output.txt", "w");
// // // //         for (int i = 0; i < X; ++i) {
// // // //             for (int j = 0; j < Y; ++j)
// // // //                 fputc(whole[idx(i, j, Y)] ? 'O' : '.', f);
// // // //             fputc('\n', f);
// // // //         }
// // // //         fclose(f);
// // // //     }

// // // //     free(curr);
// // // //     free(next);
// // // //     free(all_flags);
// // // //     if (rank == 0) {
// // // //         free(rcv);
// // // //         free(disp);
// // // //         free(whole);
// // // //     }
// // // //     MPI_Finalize();
// // // //     return 0;
// // // // }




// // // /* lab4.c — MPI-реализация «Игры Жизнь» с 1-D декомпозицией по строкам и циклическими границами.
// // //  * Запись полного поля в отдельный файл на каждой итерации: field_iter_<N>.txt
// // //  *
// // //  * Сборка: mpicc -O2 -std=c11 lab4.c -o lab4
// // //  * Запуск:  mpirun --oversubscribe -np <P> ./lab4 X Y
// // //  */

// // // #include <mpi.h>
// // // #include <stdio.h>
// // // #include <stdlib.h>

// // // #define ALIVE 1
// // // #define DEAD  0
// // // #define MAX_ITERS 10000

// // // static inline int idx(int i, int j, int cols) {
// // //     return i * cols + j;
// // // }

// // // /* FNV-1a-хэш без «ореолов» */
// // // static unsigned long long hash_block(const unsigned char *b, int rows, int cols) {
// // //     unsigned long long h = 14695981039346656037ULL;
// // //     for (int i = 1; i <= rows; ++i)
// // //         for (int j = 0; j < cols; ++j)
// // //             h = (h ^ b[idx(i, j, cols)]) * 1099511628211ULL;
// // //     return h;
// // // }

// // // /* Подсчёт живых соседей (горизонтально тороидально) */
// // // static inline int count_neighbors(const unsigned char *b, int i, int j, int rows, int cols) {
// // //     int jp = (j - 1 + cols) % cols;
// // //     int jn = (j + 1) % cols;
// // //     return
// // //         b[idx(i-1, jp, cols)] + b[idx(i-1, j,   cols)] + b[idx(i-1, jn, cols)] +
// // //         b[idx(i,   jp, cols)]                         +    b[idx(i,   jn, cols)] +
// // //         b[idx(i+1, jp, cols)] + b[idx(i+1, j,   cols)] + b[idx(i+1, jn, cols)];
// // // }

// // // /* Записать полное поле размером X×Y из массива whole (flattened) */
// // // void write_field(int X, int Y, unsigned char *whole, int iter) {
// // //     char fname[64];
// // //     snprintf(fname, sizeof(fname), "field_iter_%04d.txt", iter);
// // //     FILE *f = fopen(fname, "w");
// // //     for (int i = 0; i < X; ++i) {
// // //         for (int j = 0; j < Y; ++j) {
// // //             fputc( whole[idx(i, j, Y)] ? 'O' : '.', f );
// // //         }
// // //         fputc('\n', f);
// // //     }
// // //     fclose(f);
// // // }

// // // int main(int argc, char **argv) {
// // //     MPI_Init(&argc, &argv);
// // //     int rank, size;
// // //     MPI_Comm_rank(MPI_COMM_WORLD,&rank);
// // //     MPI_Comm_size(MPI_COMM_WORLD,&size);

// // //     if (argc != 3) {
// // //         if (rank == 0) fprintf(stderr,"Usage: %s X Y\n",argv[0]);
// // //         MPI_Abort(MPI_COMM_WORLD,1);
// // //     }
// // //     int X = atoi(argv[1]), Y = atoi(argv[2]);
// // //     if (X < 4 || Y < 4) {
// // //         if (rank == 0) fprintf(stderr,"Grid must be at least 4×4\n");
// // //         MPI_Abort(MPI_COMM_WORLD,1);
// // //     }

// // //     /* 1-D декомпозиция по строкам */
// // //     int base = X/size, extra = X%size;
// // //     int local_rows = base + (rank < extra);
// // //     int offset = rank*base + (rank<extra ? rank : extra);

// // //     /* Поля с «ореолами» */
// // //     unsigned char *curr = calloc((local_rows+2)*Y,1);
// // //     unsigned char *next = calloc((local_rows+2)*Y,1);

// // //     /* Инициализация глайдера на rank 0 */
// // //     if (rank==0) {
// // //         int glider[5][2] = {{1,2},{2,3},{3,1},{3,2},{3,3}};
// // //         for (int k=0; k<5; ++k) {
// // //             int gx=glider[k][0], gy=glider[k][1];
// // //             int owner = (gx < extra*(base+1)) ? gx/(base+1) : (gx-extra)/base;
// // //             if (owner==0) {
// // //                 int li = gx - offset + 1;
// // //                 curr[idx(li,gy,Y)] = ALIVE;
// // //             }
// // //         }
// // //     }
// // //     MPI_Barrier(MPI_COMM_WORLD);

// // //     /* Подготовка для сборки поля */
// // //     int *rcvcounts = NULL, *displs = NULL;
// // //     if (rank==0) {
// // //         rcvcounts = malloc(size*sizeof(int));
// // //         displs    = malloc(size*sizeof(int));
// // //     }
// // //     int sendcnt = local_rows * Y;
// // //     MPI_Gather(&sendcnt,1,MPI_INT, rcvcounts,1,MPI_INT, 0, MPI_COMM_WORLD);
// // //     if (rank==0) {
// // //         displs[0]=0;
// // //         for (int p=1; p<size; ++p)
// // //             displs[p]=displs[p-1]+rcvcounts[p-1];
// // //     }
// // //     unsigned char *whole = NULL;
// // //     if (rank==0) whole = malloc(X*Y);

// // //     /* Хэш исходного состояния */
// // //     unsigned long long first_hash = hash_block(curr,local_rows,Y);

// // //     int up    = (rank-1+size)%size;
// // //     int down  = (rank+1)%size;
// // //     unsigned char stop_flag, *all_flags = malloc(size);
// // //     MPI_Request req_s_up, req_s_dn, req_r_up, req_r_dn, req_flags;

// // //     for (int iter=1; iter<=MAX_ITERS; ++iter) {
// // //         /* 1. Отправка первой строки вверх */
// // //         MPI_Isend(&curr[idx(1,0,Y)],       Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &req_s_up);
// // //         /* 2. Отправка последней строки вниз */
// // //         MPI_Isend(&curr[idx(local_rows,0,Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &req_s_dn);
// // //         /* 3. Приём «ореола» последней строки от вверх */
// // //         MPI_Irecv(&curr[idx(0,0,Y)],       Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &req_r_up);
// // //         /* 4. Приём «ореола» первой строки от вниз */
// // //         MPI_Irecv(&curr[idx(local_rows+1,0,Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &req_r_dn);

// // //         /* 5. Вычислить локальный флаг (пропустить первую итерацию) */
// // //         if (iter==1) stop_flag = 0;
// // //         else         stop_flag = (hash_block(curr,local_rows,Y)==first_hash);

// // //         /* 6. MPI_Ialltoall обмен флагами */
// // //         MPI_Ialltoall(&stop_flag,1,MPI_UNSIGNED_CHAR,
// // //                       all_flags,1,MPI_UNSIGNED_CHAR,
// // //                       MPI_COMM_WORLD,&req_flags);

// // //         /* 7. Вычислить внутренние строки i=2..local_rows-1 */
// // //         for (int i=2; i<=local_rows-1; ++i)
// // //             for (int j=0; j<Y; ++j) {
// // //                 int n = count_neighbors(curr,i,j,local_rows,Y);
// // //                 next[idx(i,j,Y)] = (n==3 || (n==2 && curr[idx(i,j,Y)]));
// // //             }

// // //         /* 8. Ждать отправки вверх */
// // //         MPI_Wait(&req_s_up, MPI_STATUS_IGNORE);
// // //         /* 9. Ждать приёма «ореола» сверху */
// // //         MPI_Wait(&req_r_up, MPI_STATUS_IGNORE);

// // //         /* 10. Вычислить первую реальную строку i=1 */
// // //         for (int j=0; j<Y; ++j) {
// // //             int n = count_neighbors(curr,1,j,local_rows,Y);
// // //             next[idx(1,j,Y)] = (n==3 || (n==2 && curr[idx(1,j,Y)]));
// // //         }

// // //         /* 11. Ждать отправки вниз */
// // //         MPI_Wait(&req_s_dn, MPI_STATUS_IGNORE);
// // //         /* 12. Ждать приёма «ореола» снизу */
// // //         MPI_Wait(&req_r_dn, MPI_STATUS_IGNORE);

// // //         /* 13. Вычислить последнюю реальную строку i=local_rows */
// // //         for (int j=0; j<Y; ++j) {
// // //             int n = count_neighbors(curr,local_rows,j,local_rows,Y);
// // //             next[idx(local_rows,j,Y)] = (n==3 || (n==2 && curr[idx(local_rows,j,Y)]));
// // //         }

// // //         /* 14. Ждать обмена флагами */
// // //         MPI_Wait(&req_flags, MPI_STATUS_IGNORE);

// // //         /* 15. Проверить все флаги */
// // //         int all_stop=1;
// // //         for(int p=0;p<size;++p) all_stop &= all_flags[p];
// // //         MPI_Bcast(&all_stop,1,MPI_INT,0,MPI_COMM_WORLD);

// // //         /* Смена буферов */
// // //         unsigned char *tmp=curr; curr=next; next=tmp;

// // //         /* Собрать и записать поле на rank 0 */
// // //         MPI_Gatherv(&curr[idx(1,0,Y)], sendcnt, MPI_UNSIGNED_CHAR,
// // //                     whole, rcvcounts, displs, MPI_UNSIGNED_CHAR,
// // //                     0, MPI_COMM_WORLD);
// // //         if (rank==0) write_field(X,Y,whole,iter);

// // //         if (all_stop) {
// // //             if(rank==0) printf("Repetition detected at iteration %d\n", iter);
// // //             break;
// // //         }
// // //     }

// // //     /* Финальная сборка и освобождение ресурсов */
// // //     if(rank==0) {
// // //         free(whole);
// // //         free(rcvcounts);
// // //         free(displs);
// // //     }
// // //     free(curr);
// // //     free(next);
// // //     free(all_flags);
// // //     MPI_Finalize();
// // //     return 0;
// // // }




// // /* lab4.c — MPI-реализация «Игры Жизнь» (1-D декомпозиция по строкам, 
// //  * циклические границы). Замер времени цикла итераций.
// //  *
// //  * Сборка: mpicc -O2 -std=c11 lab4.c -o lab4
// //  * Запуск:  mpirun --oversubscribe -np <P> ./lab4 X Y
// //  */

// // #include <mpi.h>
// // #include <stdio.h>
// // #include <stdlib.h>

// // #define ALIVE 1
// // #define DEAD  0
// // #define MAX_ITERS 10000

// // static inline int idx(int i, int j, int cols) { return i*cols + j; }
// // static unsigned long long hash_block(const unsigned char *b, int rows, int cols) {
// //     unsigned long long h = 14695981039346656037ULL;
// //     for (int i = 1; i <= rows; ++i)
// //         for (int j = 0; j < cols; ++j)
// //             h = (h ^ b[idx(i,j,cols)]) * 1099511628211ULL;
// //     return h;
// // }
// // static inline int count_neighbors(const unsigned char *b, int i, int j, int rows, int cols) {
// //     int jp=(j-1+cols)%cols, jn=(j+1)%cols;
// //     return b[idx(i-1,jp,cols)]+b[idx(i-1,j,cols)]+b[idx(i-1,jn,cols)]
// //          + b[idx(i,  jp,cols)]               +b[idx(i,  jn,cols)]
// //          + b[idx(i+1,jp,cols)]+b[idx(i+1,j,cols)]+b[idx(i+1,jn,cols)];
// // }
// // int main(int argc, char **argv) {
// //     MPI_Init(&argc,&argv);
// //     int rank,size; MPI_Comm_rank(MPI_COMM_WORLD,&rank);
// //     MPI_Comm_size(MPI_COMM_WORLD,&size);

// //     if(argc!=3){
// //         if(rank==0) fprintf(stderr,"Usage: %s X Y\n",argv[0]);
// //         MPI_Abort(MPI_COMM_WORLD,1);
// //     }
// //     int X=atoi(argv[1]), Y=atoi(argv[2]);
// //     if(X<4||Y<4){ if(rank==0) fprintf(stderr,"Grid at least 4×4\n");
// //                   MPI_Abort(MPI_COMM_WORLD,1); }

// //     /* 1-D декомпозиция по строкам */
// //     int base=X/size, extra=X%size;
// //     int local_rows=base+(rank<extra);
// //     int offset=rank*base + (rank<extra?rank:extra);

// //     unsigned char *curr=calloc((local_rows+2)*Y,1),
// //                   *next=calloc((local_rows+2)*Y,1);
// //     if(!curr||!next){ perror("calloc"); MPI_Abort(MPI_COMM_WORLD,1); }

// //     /* Инициализация глайдера */
// //     if(rank==0){
// //         int g[5][2]={{1,2},{2,3},{3,1},{3,2},{3,3}};
// //         for(int k=0;k<5;++k){
// //             int gx=g[k][0], gy=g[k][1];
// //             int owner=(gx<extra*(base+1))?gx/(base+1):(gx-extra)/base;
// //             if(owner==0) curr[idx(gx-offset+1,gy,Y)] = ALIVE;
// //         }
// //     }
// //     MPI_Barrier(MPI_COMM_WORLD);

// //     /* Сборка для записи и вывода */
// //     int *rcvcounts=NULL,*displs=NULL;
// //     if(rank==0){
// //         rcvcounts=malloc(size*sizeof(int));
// //         displs=malloc(size*sizeof(int));
// //     }
// //     int sendcnt=local_rows*Y;
// //     MPI_Gather(&sendcnt,1,MPI_INT,rcvcounts,1,MPI_INT,0,MPI_COMM_WORLD);
// //     if(rank==0){
// //         displs[0]=0;
// //         for(int p=1;p<size;++p)
// //             displs[p]=displs[p-1]+rcvcounts[p-1];
// //     }
// //     unsigned char *whole=NULL;
// //     if(rank==0) whole=malloc(X*Y);

// //     /* Время запуска итераций */
// //     double t0=MPI_Wtime();

// //     /* Хэш первого состояния */
// //     unsigned long long first_hash = hash_block(curr,local_rows,Y);

// //     int up=(rank-1+size)%size, down=(rank+1)%size;
// //     unsigned char stop_flag, *all_flags=malloc(size);
// //     MPI_Request rsu, rsd, rru, rrd, rif;

// //     for(int iter=1; iter<=MAX_ITERS; ++iter){
// //         /* 1–4: MPI_Isend/MPI_Irecv граничных строк */
// //         MPI_Isend(&curr[idx(1,0,Y)],       Y,MPI_UNSIGNED_CHAR,up,0,MPI_COMM_WORLD,&rsu);
// //         MPI_Isend(&curr[idx(local_rows,0,Y)],Y,MPI_UNSIGNED_CHAR,down,0,MPI_COMM_WORLD,&rsd);
// //         MPI_Irecv(&curr[idx(0,0,Y)],       Y,MPI_UNSIGNED_CHAR,up,0,MPI_COMM_WORLD,&rru);
// //         MPI_Irecv(&curr[idx(local_rows+1,0,Y)],Y,MPI_UNSIGNED_CHAR,down,0,MPI_COMM_WORLD,&rrd);

// //         /* 5–6: флаг останова и MPI_Ialltoall */
// //         stop_flag = (iter>1 && hash_block(curr,local_rows,Y)==first_hash);
// //         MPI_Ialltoall(&stop_flag,1,MPI_UNSIGNED_CHAR,all_flags,1,MPI_UNSIGNED_CHAR,
// //                       MPI_COMM_WORLD,&rif);

// //         /* 7: внутренние строки */
// //         for(int i=2;i<=local_rows-1;++i)
// //             for(int j=0;j<Y;++j)
// //                 next[idx(i,j,Y)] = (count_neighbors(curr,i,j,local_rows,Y)==3 ||
// //                                    (count_neighbors(curr,i,j,local_rows,Y)==2 && curr[idx(i,j,Y)]));

// //         /* 8–9 */
// //         MPI_Wait(&rsu,MPI_STATUS_IGNORE);
// //         MPI_Wait(&rru,MPI_STATUS_IGNORE);
// //         /* 10 */
// //         for(int j=0;j<Y;++j)
// //             next[idx(1,j,Y)] = (count_neighbors(curr,1,j,local_rows,Y)==3 ||
// //                                (count_neighbors(curr,1,j,local_rows,Y)==2 && curr[idx(1,j,Y)]));

// //         /* 11–12 */
// //         MPI_Wait(&rsd,MPI_STATUS_IGNORE);
// //         MPI_Wait(&rrd,MPI_STATUS_IGNORE);
// //         /* 13 */
// //         for(int j=0;j<Y;++j)
// //             next[idx(local_rows,j,Y)] = (count_neighbors(curr,local_rows,j,local_rows,Y)==3 ||
// //                                         (count_neighbors(curr,local_rows,j,local_rows,Y)==2 && curr[idx(local_rows,j,Y)]));

// //         /* 14 */
// //         MPI_Wait(&rif,MPI_STATUS_IGNORE);
// //         /* 15 */
// //         int all_stop=1;
// //         for(int p=0;p<size;++p) all_stop &= all_flags[p];
// //         MPI_Bcast(&all_stop,1,MPI_INT,0,MPI_COMM_WORLD);
// //         /* swap */
// //         unsigned char *tmp=curr; curr=next; next=tmp;
// //         if(all_stop){ if(rank==0) printf("Repetition at iter %d\n",iter); break; }
// //     }

// //     double time = MPI_Wtime()-t0;
// //     if(rank==0) printf("Total time: %.3f s\n", time);

// //     /* Финальный сбор и запись последнего поля */
// //     MPI_Gatherv(&curr[idx(1,0,Y)], sendcnt, MPI_UNSIGNED_CHAR,
// //                 whole, rcvcounts, displs, MPI_UNSIGNED_CHAR,
// //                 0, MPI_COMM_WORLD);
// //     // if(rank==0){
// //     //     FILE *f=fopen("output.txt","w");
// //     //     for(int i=0;i<X;++i){
// //     //         for(int j=0;j<Y;++j)
// //     //             fputc(whole[idx(i,j,Y)]?'O':'.',f);
// //     //         fputc('\n',f);
// //     //     }
// //     //     fclose(f);
// //     //     free(whole); free(rcvcounts); free(displs);
// //     // }

// //     free(curr); free(next); free(all_flags);
// //     MPI_Finalize();
// //     return 0;
// // }
// /* lab4.c — MPI-реализация «Игры Жизнь» (1-D декомпозиция по строкам, 
//  * циклические границы). Замер времени цикла итераций.
//  *
//  * Сборка: mpicc -O2 -std=c11 lab4.c -o lab4
//  * Запуск:  mpirun --oversubscribe -np <P> ./lab4 X Y
//  */

// #include <mpi.h>
// #include <stdio.h>
// #include <stdlib.h>

// #define ALIVE 1
// #define DEAD  0
// #define MAX_ITERS 10000

// static inline int idx(int i, int j, int cols) { return i*cols + j; }

// static int hash_block(const unsigned char *b, int rows, int cols) {
//     unsigned long long checksum = 0;
//     for (int i = 1; i <= rows; ++i) {
//         for (int j = 0; j < cols; ++j) {
//             if (b[idx(i, j, cols)] == ALIVE) {
//                 /* добавляем линейный индекс клетки */
//                 checksum += (i * cols + j);
//             }
//         }
//     }
//     return checksum;

// }


// static inline int count_neighbors(const unsigned char *b, int i, int j, int rows, int cols) {
//     int jp=(j-1+cols)%cols, jn=(j+1)%cols;
//     return b[idx(i-1,jp,cols)]+b[idx(i-1,j,cols)]+b[idx(i-1,jn,cols)]
//          + b[idx(i,  jp,cols)]               +b[idx(i,  jn,cols)]
//          + b[idx(i+1,jp,cols)]+b[idx(i+1,j,cols)]+b[idx(i+1,jn,cols)];
// }
// int main(int argc, char **argv) {
//     MPI_Init(&argc,&argv);
//     int rank,size; MPI_Comm_rank(MPI_COMM_WORLD,&rank);
//     MPI_Comm_size(MPI_COMM_WORLD,&size);

//     if(argc!=3){
//         if(rank==0) fprintf(stderr,"Usage: %s X Y\n",argv[0]);
//         MPI_Abort(MPI_COMM_WORLD,1);
//     }
//     int X=atoi(argv[1]), Y=atoi(argv[2]);
//     if(X<4||Y<4){ if(rank==0) fprintf(stderr,"Grid at least 4×4\n");
//                   MPI_Abort(MPI_COMM_WORLD,1); }

//     /* 1-D декомпозиция по строкам */
//     int base=X/size, extra=X%size;
//     int local_rows=base+(rank<extra);
//     int offset=rank*base + (rank<extra?rank:extra);

//     unsigned char *curr=calloc((local_rows+2)*Y,1),
//                   *next=calloc((local_rows+2)*Y,1);
//     if(!curr||!next){ perror("calloc"); MPI_Abort(MPI_COMM_WORLD,1); }

//     /* Инициализация глайдера */
//     if(rank==0){
//         int g[5][2]={{1,2},{2,3},{3,1},{3,2},{3,3}};
//         for(int k=0;k<5;++k){
//             int gx=g[k][0], gy=g[k][1];
//             int owner=(gx<extra*(base+1))?gx/(base+1):(gx-extra)/base;
//             if(owner==0) curr[idx(gx-offset+1,gy,Y)] = ALIVE;
//         }
//     }
//     MPI_Barrier(MPI_COMM_WORLD);

//     /* Сборка для записи и вывода */
//     int *rcvcounts=NULL,*displs=NULL;
//     if(rank==0){
//         rcvcounts=malloc(size*sizeof(int));
//         displs=malloc(size*sizeof(int));
//     }
//     int sendcnt=local_rows*Y;
//     MPI_Gather(&sendcnt,1,MPI_INT,rcvcounts,1,MPI_INT,0,MPI_COMM_WORLD);
//     if(rank==0){
//         displs[0]=0;
//         for(int p=1;p<size;++p)
//             displs[p]=displs[p-1]+rcvcounts[p-1];
//     }
//     unsigned char *whole=NULL;
//     if(rank==0) whole=malloc(X*Y);

//     /* Время запуска итераций */
//     double t0=MPI_Wtime();

//     /* Хэш первого состояния */
//     int first_hash = hash_block(curr,local_rows,Y);

//     int up=(rank-1+size)%size, down=(rank+1)%size;
//     unsigned char stop_flag, *all_flags=malloc(size);
//     MPI_Request rsu, rsd, rru, rrd, rif;

//     for(int iter=1; iter<=MAX_ITERS; ++iter){
//         /* 1–4: MPI_Isend/MPI_Irecv граничных строк */
//         MPI_Isend(&curr[idx(1,0,Y)],       Y,MPI_UNSIGNED_CHAR,up,0,MPI_COMM_WORLD,&rsu);
//         MPI_Isend(&curr[idx(local_rows,0,Y)],Y,MPI_UNSIGNED_CHAR,down,0,MPI_COMM_WORLD,&rsd);
//         MPI_Irecv(&curr[idx(0,0,Y)],       Y,MPI_UNSIGNED_CHAR,up,0,MPI_COMM_WORLD,&rru);
//         MPI_Irecv(&curr[idx(local_rows+1,0,Y)],Y,MPI_UNSIGNED_CHAR,down,0,MPI_COMM_WORLD,&rrd);

//         /* 5–6: флаг останова и MPI_Ialltoall */
//         stop_flag = (iter>1 && hash_block(curr,local_rows,Y)==first_hash);
//         MPI_Ialltoall(&stop_flag,1,MPI_UNSIGNED_CHAR,all_flags,1,MPI_UNSIGNED_CHAR,
//                       MPI_COMM_WORLD,&rif);

//         /* 7: внутренние строки */
//         for(int i=2;i<=local_rows-1;++i)
//             for(int j=0;j<Y;++j)
//                 next[idx(i,j,Y)] = (count_neighbors(curr,i,j,local_rows,Y)==3 ||
//                                    (count_neighbors(curr,i,j,local_rows,Y)==2 && curr[idx(i,j,Y)]));

//         /* 8–9 */
//         MPI_Wait(&rsu,MPI_STATUS_IGNORE);
//         MPI_Wait(&rru,MPI_STATUS_IGNORE);
//         /* 10 */
//         for(int j=0;j<Y;++j)
//             next[idx(1,j,Y)] = (count_neighbors(curr,1,j,local_rows,Y)==3 ||
//                                (count_neighbors(curr,1,j,local_rows,Y)==2 && curr[idx(1,j,Y)]));

//         /* 11–12 */
//         MPI_Wait(&rsd,MPI_STATUS_IGNORE);
//         MPI_Wait(&rrd,MPI_STATUS_IGNORE);
//         /* 13 */
//         for(int j=0;j<Y;++j)
//             next[idx(local_rows,j,Y)] = (count_neighbors(curr,local_rows,j,local_rows,Y)==3 ||
//                                         (count_neighbors(curr,local_rows,j,local_rows,Y)==2 && curr[idx(local_rows,j,Y)]));

//         /* 14 */
//         MPI_Wait(&rif,MPI_STATUS_IGNORE);
//         /* 15 */
//         int all_stop=1;
//         for(int p=0;p<size;++p) all_stop &= all_flags[p];
//         MPI_Bcast(&all_stop,1,MPI_INT,0,MPI_COMM_WORLD);
//         /* swap */
//         unsigned char *tmp=curr; curr=next; next=tmp;
//         if(all_stop){ if(rank==0) printf("Repetition at iter %d\n",iter); break; }
//     }

//     double time = MPI_Wtime()-t0;
//     if(rank==0) printf("Total time: %.3f s\n", time);

//     /* Финальный сбор и запись последнего поля */
//     MPI_Gatherv(&curr[idx(1,0,Y)], sendcnt, MPI_UNSIGNED_CHAR,
//                 whole, rcvcounts, displs, MPI_UNSIGNED_CHAR,
//                 0, MPI_COMM_WORLD);
//     if(rank==0){
//         FILE *f=fopen("output.txt","w");
//         for(int i=0;i<X;++i){
//             for(int j=0;j<Y;++j)
//                 fputc(whole[idx(i,j,Y)]?'O':'.',f);
//             fputc('\n',f);
//         }
//         fclose(f);
//         free(whole); free(rcvcounts); free(displs);
//     }

//     free(curr); free(next); free(all_flags);
//     MPI_Finalize();
//     return 0;
// }


#include <mpi.h>
#include <stdio.h>
#include <stdlib.h>

#define ALIVE 1
#define DEAD  0
#define MAX_ITERS 10000

static inline int idx(int i, int j, int cols) { return i*cols + j; }

static int hash_block(const unsigned char *b, int rows, int cols) {
    unsigned long long checksum = 0;
    for (int i = 1; i <= rows; ++i) {
        for (int j = 0; j < cols; ++j) {
            if (b[idx(i, j, cols)] == ALIVE) {
                checksum += i * cols + j;
            }
        }
    }
    return checksum;
}

static inline int count_neighbors(const unsigned char *b, int i, int j, int rows, int cols) {
    int jp = (j-1+cols)%cols, jn = (j+1)%cols;
    return b[idx(i-1,jp,cols)] + b[idx(i-1,j,cols)] + b[idx(i-1,jn,cols)]
         + b[idx(i,  jp,cols)]               + b[idx(i,  jn,cols)]
         + b[idx(i+1,jp,cols)] + b[idx(i+1,j,cols)] + b[idx(i+1,jn,cols)];
}

int main(int argc, char **argv) {
    MPI_Init(&argc,&argv);
    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD,&rank);
    MPI_Comm_size(MPI_COMM_WORLD,&size);

    if (argc != 3) {
        if (rank == 0) fprintf(stderr,"Usage: %s X Y\n",argv[0]);
        MPI_Abort(MPI_COMM_WORLD,1);
    }
    int X = atoi(argv[1]), Y = atoi(argv[2]);
    if (X < 4 || Y < 4) {
        if (rank == 0) fprintf(stderr,"Grid at least 4×4\n");
        MPI_Abort(MPI_COMM_WORLD,1);
    }

    int base = X/size, extra = X%size;
    int local_rows = base + (rank < extra);
    int offset = rank*base + (rank < extra ? rank : extra);

    unsigned char *curr = calloc((local_rows+2)*Y,1);
    unsigned char *next = calloc((local_rows+2)*Y,1);
    if (!curr || !next) { perror("calloc"); MPI_Abort(MPI_COMM_WORLD,1); }

    if (rank == 0) {
        int g[5][2] = {{1,2},{2,3},{3,1},{3,2},{3,3}};
        for (int k = 0; k < 5; ++k) {
            int gx = g[k][0], gy = g[k][1];
            int owner = (gx < extra*(base+1)) ? gx/(base+1) : (gx-extra)/base;
            if (owner == 0) {
                curr[idx(gx-offset+1,gy,Y)] = ALIVE;
            }
        }
    }
    MPI_Barrier(MPI_COMM_WORLD);

    int *rcvcounts = NULL, *displs = NULL;
    if (rank == 0) {
        rcvcounts = malloc(size * sizeof(int));
        displs    = malloc(size * sizeof(int));
    }
    int sendcnt = local_rows * Y;
    MPI_Gather(&sendcnt,1,MPI_INT,rcvcounts,1,MPI_INT,0,MPI_COMM_WORLD);
    if (rank == 0) {
        displs[0] = 0;
        for (int p = 1; p < size; ++p) {
            displs[p] = displs[p-1] + rcvcounts[p-1];
        }
    }
    unsigned char *whole = NULL;
    if (rank == 0) whole = malloc(X * Y);

    double t0 = MPI_Wtime();
    int first_hash = hash_block(curr,local_rows,Y);

    int up = (rank-1+size)%size, down = (rank+1)%size;
    unsigned char stop_flag, *all_flags = malloc(size);
    MPI_Request rsu, rsd, rru, rrd, rif;

    // for (int iter = 1; iter <= MAX_ITERS; ++iter) {
        // MPI_Isend(&curr[idx(1,0,Y)],       Y,MPI_UNSIGNED_CHAR,up,0,MPI_COMM_WORLD,&rsu);
        // MPI_Isend(&curr[idx(local_rows,0,Y)],Y,MPI_UNSIGNED_CHAR,down,0,MPI_COMM_WORLD,&rsd);
        // MPI_Irecv(&curr[idx(0,0,Y)],       Y,MPI_UNSIGNED_CHAR,up,0,MPI_COMM_WORLD,&rru);
        // MPI_Irecv(&curr[idx(local_rows+1,0,Y)],Y,MPI_UNSIGNED_CHAR,down,0,MPI_COMM_WORLD,&rrd);

        // stop_flag = (iter>1 && hash_block(curr,local_rows,Y)==first_hash);
        // MPI_Ialltoall(&stop_flag,1,MPI_UNSIGNED_CHAR,all_flags,1,MPI_UNSIGNED_CHAR,
        //               MPI_COMM_WORLD,&rif);

        // for (int i = 2; i <= local_rows-1; ++i) {
        //     for (int j = 0; j < Y; ++j) {
        //         next[idx(i,j,Y)] = (count_neighbors(curr,i,j,local_rows,Y)==3 ||
        //                            (count_neighbors(curr,i,j,local_rows,Y)==2 && curr[idx(i,j,Y)]));
        //     }
        // }

        // MPI_Wait(&rsu,MPI_STATUS_IGNORE);
        // MPI_Wait(&rru,MPI_STATUS_IGNORE);
        // for (int j = 0; j < Y; ++j) {




            
        //     next[idx(1,j,Y)] = (count_neighbors(curr,1,j,local_rows,Y)==3 ||
        //                        (count_neighbors(curr,1,j,local_rows,Y)==2 && curr[idx(1,j,Y)]));
        // }

        // MPI_Wait(&rsd,MPI_STATUS_IGNORE);
        // MPI_Wait(&rrd,MPI_STATUS_IGNORE);
        // for (int j = 0; j < Y; ++j) {
        //     next[idx(local_rows,j,Y)] = (count_neighbors(curr,local_rows,j,local_rows,Y)==3 ||
        //                                 (count_neighbors(curr,local_rows,j,local_rows,Y)==2 && curr[idx(local_rows,j,Y)]));
        // }

        // MPI_Wait(&rif,MPI_STATUS_IGNORE);
        // int all_stop = 1;
        // for (int p = 0; p < size; ++p) all_stop &= all_flags[p];
        // MPI_Bcast(&all_stop,1,MPI_INT,0,MPI_COMM_WORLD);

        // unsigned char *tmp = curr;
        // curr = next;
        // next = tmp;

        // if (all_stop) {
        //     if (rank == 0) printf("Repetition at iter %d\n",iter);
        //     break;
        // }
    // }


        /* … предыдущее чтение/инициализация остались без изменений … */


    for (int iter = 1; iter <= MAX_ITERS; ++iter) {
        MPI_Request reqs[4];
        MPI_Isend(&curr[idx(1,        0, Y)], Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &reqs[0]);
        MPI_Irecv(&curr[idx(0,        0, Y)], Y, MPI_UNSIGNED_CHAR, up,   0, MPI_COMM_WORLD, &reqs[1]);
        MPI_Isend(&curr[idx(local_rows, 0, Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &reqs[2]);
        MPI_Irecv(&curr[idx(local_rows+1, 0, Y)], Y, MPI_UNSIGNED_CHAR, down, 0, MPI_COMM_WORLD, &reqs[3]);


        MPI_Waitall(4, reqs, MPI_STATUSES_IGNORE);

        /*  Считаем новое поколение во всех строках */
        /*  Внутренние строки, не зависящие от границ */
        for (int i = 2; i <= local_rows-1; ++i) {
            for (int j = 0; j < Y; ++j) {
                int n = count_neighbors(curr, i, j, local_rows, Y);
                next[idx(i,j,Y)] = (n == 3 || (n == 2 && curr[idx(i,j,Y)]));
            }
        }
        /* Верхняя граничная строка */
        for (int j = 0; j < Y; ++j) {
            int n = count_neighbors(curr, 1, j, local_rows, Y);
            next[idx(1,j,Y)] = (n == 3 || (n == 2 && curr[idx(1,j,Y)]));
        }
        /* Нижняя граничная строка */
        for (int j = 0; j < Y; ++j) {
            int n = count_neighbors(curr, local_rows, j, local_rows, Y);
            next[idx(local_rows,j,Y)] = (n == 3 || (n == 2 && curr[idx(local_rows,j,Y)]));
        }

        unsigned char *tmp = curr;
        curr = next;
        next = tmp;

        unsigned char local_flag = (hash_block(curr, local_rows, Y) == first_hash);
        unsigned char global_flag;
        MPI_Allreduce(&local_flag, &global_flag,
                      1, MPI_UNSIGNED_CHAR, MPI_LAND,
                      MPI_COMM_WORLD);

        if (global_flag) {
            if (rank == 0)
                printf("Repetition at iter %d\n", iter);
            break;
        }
    }

    double time = MPI_Wtime() - t0;
    if (rank == 0) printf("Total time: %.3f s\n", time);

    MPI_Gatherv(&curr[idx(1,0,Y)], sendcnt, MPI_UNSIGNED_CHAR,
                whole, rcvcounts, displs, MPI_UNSIGNED_CHAR,
                0, MPI_COMM_WORLD);
    if (rank == 0) {
        FILE *f = fopen("output.txt","w");
        for (int i = 0; i < X; ++i) {
            for (int j = 0; j < Y; ++j) {
                fputc(whole[idx(i,j,Y)] ? 'O' : '.', f);
            }
            fputc('\n',f);
        }
        fclose(f);
        free(whole);
        free(rcvcounts);
        free(displs);
    }

    free(curr);
    free(next);
    free(all_flags);
    MPI_Finalize();
    return 0;
}
//разобраться зачем mpi gather, вывод репетешн отладить


