#include <mpi.h>
#include <pthread.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <math.h>

#define L                    1000
#define LISTS_COUNT          10
#define TASK_COUNT           100
#define MIN_TASKS_TO_SHARE   2
#define EXECUTOR_FINISHED_WORK 123
#define ASKING_TASK          888
#define SENDING_TASKS        656
#define SENDING_TASK_COUNT   787
#define NO_TASKS_TO_SHARE    -2
#define COS_CONST            10
#define PERCENT              0.5
#define RANK_ROOT            0

typedef struct {
    int  *tasks;  
    double summaryDisBalance;
    int    finishedExecution;
    int    remainingTasks;
    int    executedTasks;
    double globalRes;
    double totalGlobalResult;
    double globalDuration;
} GlobalElements;

static GlobalElements globalElements;
static pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Инициализация глобальных данных
void initGlobalData(void) {
    pthread_mutex_lock(&mutex);
    globalElements.tasks                = malloc(TASK_COUNT * sizeof(int));
    globalElements.totalGlobalResult    = 0.0;
    globalElements.executedTasks        = 0;
    globalElements.globalDuration       = 0.0;
    globalElements.finishedExecution    = 0;
    globalElements.globalRes            = 0.0;
    globalElements.summaryDisBalance    = 0.0;
    pthread_mutex_unlock(&mutex);
}

// Генерация списка задач для данной итерации
void initTasks(int iter) {
    int processRank, processCount;
    MPI_Comm_rank(MPI_COMM_WORLD, &processRank);
    MPI_Comm_size(MPI_COMM_WORLD, &processCount);

    pthread_mutex_lock(&mutex);
    globalElements.remainingTasks = TASK_COUNT;
    for (int i = 0; i < TASK_COUNT; i++) {
        int weight = abs(50 - i % 100)
                   * abs(processRank - (iter % processCount))
                   * L;
        globalElements.tasks[i] = weight;
        if (processRank == 2) {
            printf("task[%d]=%d\n", i, weight);
        }
    }
    pthread_mutex_unlock(&mutex);
}

// Выполнение всех локальных задач
void executeTasks(void) {
    int index = 0;
    while (1) {
        pthread_mutex_lock(&mutex);
        if (globalElements.remainingTasks <= 0) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        int weight = globalElements.tasks[index++];
        globalElements.remainingTasks--;
        globalElements.executedTasks++;
        pthread_mutex_unlock(&mutex);

        //какаято тяжёлая работа

        for (int i = 0; i < weight; i++) {
            globalElements.globalRes += cos(i * COS_CONST);
        }
    }
}

// Отправка сигнала об окончании
void finishWork(void) {
    pthread_mutex_lock(&mutex);
    globalElements.finishedExecution = 1;
    pthread_mutex_unlock(&mutex);

    int processRank;
    MPI_Comm_rank(MPI_COMM_WORLD, &processRank);
    int signal = EXECUTOR_FINISHED_WORK;
    MPI_Send(&signal, 1, MPI_INT, processRank,
             SENDING_TASK_COUNT, MPI_COMM_WORLD);
}

// Попытка забрать задачи у других процессов
void askForTasks(void) {
    int processRank, processCount;
    MPI_Status status;

    MPI_Comm_rank(MPI_COMM_WORLD, &processRank);
    MPI_Comm_size(MPI_COMM_WORLD, &processCount);

    for (int proc = 0; proc < processCount; proc++) {
        if (proc == processRank) continue;

        // шлём запрос
        MPI_Send(&processRank, 1, MPI_INT, proc,
                 ASKING_TASK, MPI_COMM_WORLD);

        // получаем, сколько задач присылают
        int recvCount;
        MPI_Recv(&recvCount, 1, MPI_INT, proc,
                 SENDING_TASK_COUNT, MPI_COMM_WORLD, &status);
//сразу отсылать массив задач  можно вместо двух MPI_Recv
        if (recvCount <= 0) continue;

        // получаем сами задачи
        int *buf = malloc(recvCount * sizeof(int));
        MPI_Recv(buf, recvCount, MPI_INT, proc,
                 SENDING_TASKS, MPI_COMM_WORLD, &status);

        // заменяем локальную очередь
        pthread_mutex_lock(&mutex);
        globalElements.remainingTasks = recvCount;
        memcpy(globalElements.tasks, buf, recvCount * sizeof(int));
        pthread_mutex_unlock(&mutex);

        free(buf);
        executeTasks();  // сразу выполняем пришедшие
        return;          // после удачного стыра выходим
    }
}

// Основной исполнитель (в потоке main)
void executor(void) {
    int processRank;
    MPI_Comm_rank(MPI_COMM_WORLD, &processRank);

    initGlobalData();

    for (int iter = 0; iter < LISTS_COUNT; iter++) {
        MPI_Barrier(MPI_COMM_WORLD);
        double startTime = MPI_Wtime();

        initTasks(iter);
        executeTasks();
        askForTasks();
        double finishTime = MPI_Wtime();
        double iterDuration = finishTime - startTime;

        // собираем статистику по времени
        double longestIter, shortestIter;
        MPI_Allreduce(&iterDuration, &longestIter,  1,
                      MPI_DOUBLE, MPI_MAX, MPI_COMM_WORLD);
        MPI_Allreduce(&iterDuration, &shortestIter, 1,
                      MPI_DOUBLE, MPI_MIN, MPI_COMM_WORLD);

        // собираем статистику по задачам и суммам
        int totalExecutedTasks;
        MPI_Allreduce(&globalElements.executedTasks,
                      &totalExecutedTasks, 1,
                      MPI_INT, MPI_SUM, MPI_COMM_WORLD);

        double localResult = globalElements.globalRes;
        double globalResultSum;
        MPI_Allreduce(&localResult,
                      &globalResultSum, 1,
                      MPI_DOUBLE, MPI_SUM, MPI_COMM_WORLD);

        MPI_Barrier(MPI_COMM_WORLD);

        double disBalance = (longestIter - shortestIter) / longestIter;

        pthread_mutex_lock(&mutex);
        globalElements.summaryDisBalance  += disBalance;
        globalElements.totalGlobalResult  += globalResultSum;
        globalElements.globalDuration     += iterDuration;
        pthread_mutex_unlock(&mutex);

        if (processRank == RANK_ROOT) {
            printf("Iter %d: tasks=%d, imbalance=%.2f%%, sum=%.6f\n",
                   iter, totalExecutedTasks,
                   disBalance * 100.0,
                   globalResultSum);
        }
    }

    finishWork();

    if (processRank == RANK_ROOT) {
        printf("Total sum: %.6f\n", globalElements.totalGlobalResult);
        printf("Avg imbalance: %.2f%%\n",
               (globalElements.summaryDisBalance / LISTS_COUNT) * 100.0);
        printf("Total duration: %.6f s\n",
               globalElements.globalDuration);
    }
}

// Поток-приёмник запросов
void *receiver(void *arg) {
    MPI_Status status;
    while (1) {
        pthread_mutex_lock(&mutex);
        if (globalElements.finishedExecution) {
            pthread_mutex_unlock(&mutex);
            break;
        }
        pthread_mutex_unlock(&mutex);

        int asker;
        MPI_Recv(&asker, 1, MPI_INT, MPI_ANY_SOURCE,
                 ASKING_TASK, MPI_COMM_WORLD, &status);

        if (asker == EXECUTOR_FINISHED_WORK) {
            break;
        }

        pthread_mutex_lock(&mutex);
        int available = globalElements.remainingTasks;
        if (available >= MIN_TASKS_TO_SHARE) {
            int give = (int)(available * PERCENT);
            globalElements.remainingTasks -= give;
            MPI_Send(&give, 1, MPI_INT, asker,
                     SENDING_TASK_COUNT, MPI_COMM_WORLD);
            MPI_Send(&globalElements.tasks[available - give],
                     give, MPI_INT, asker,
                     SENDING_TASKS, MPI_COMM_WORLD);
        } else {
            int none = NO_TASKS_TO_SHARE;
            MPI_Send(&none, 1, MPI_INT, asker,
                     SENDING_TASK_COUNT, MPI_COMM_WORLD);
        }
        pthread_mutex_unlock(&mutex);
    }
    return NULL;
}

int main(int argc, char **argv) {
    int provided;
    MPI_Init_thread(&argc, &argv,
                    MPI_THREAD_MULTIPLE, &provided);
    if (provided != MPI_THREAD_MULTIPLE) {
        fprintf(stderr, "Need MPI_THREAD_MULTIPLE\n");
        MPI_Abort(MPI_COMM_WORLD, 1);
    }

    pthread_t recv_thread;
    pthread_create(&recv_thread, NULL, receiver, NULL);

    executor();

    pthread_join(recv_thread, NULL);

    pthread_mutex_destroy(&mutex);
    free(globalElements.tasks);
    MPI_Finalize();
    return 0;
}
