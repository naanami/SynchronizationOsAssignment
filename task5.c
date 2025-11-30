#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define N 6
#define K 3

sem_t printers;
pthread_mutex_t print_mutex;
int current_printing = 0;

void *print_job(void *arg) {
    int id = *(int*)arg;
    free(arg);

    sem_wait(&printers);
    pthread_mutex_lock(&print_mutex);
    current_printing++;
    printf("thread %d is printing... (current printing: %d)\n", id, current_printing);
    pthread_mutex_unlock(&print_mutex);

    usleep(200000);

    pthread_mutex_lock(&print_mutex);
    current_printing--;
    pthread_mutex_unlock(&print_mutex);
    sem_post(&printers);

    return 0;
}

int main() {
    pthread_t threads[N];

    sem_init(&printers, 0, K);
    pthread_mutex_init(&print_mutex, 0);

    for (int i = 0; i < N; i++) {
        int *id = malloc(sizeof(int));
        *id = i;
        pthread_create(&threads[i], 0, print_job, id);
    }

    for (int i = 0; i < N; i++)
        pthread_join(threads[i], 0);

    sem_destroy(&printers);
    pthread_mutex_destroy(&print_mutex);

    return 0;
}
