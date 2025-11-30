#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>

#define N 5

sem_t semA, semB, semC;
pthread_mutex_t print_mutex;

void *threadA(void *arg) {
    for (int i = 0; i < N; i++) {
        sem_wait(&semA);
        pthread_mutex_lock(&print_mutex);
        printf("a %d\n", i);
        pthread_mutex_unlock(&print_mutex);
        sem_post(&semB);
    }
    return 0;
}

void *threadB(void *arg) {
    for (int i = 0; i < N; i++) {
        sem_wait(&semB);
        pthread_mutex_lock(&print_mutex);
        printf("b %d\n", i);
        pthread_mutex_unlock(&print_mutex);
        sem_post(&semC);
    }
    return 0;
}

void *threadC(void *arg) {
    for (int i = 0; i < N; i++) {
        sem_wait(&semC);
        pthread_mutex_lock(&print_mutex);
        printf("c %d\n", i);
        pthread_mutex_unlock(&print_mutex);
        sem_post(&semA);
    }
    return 0;
}

int main() {
    pthread_t a, b, c;

    sem_init(&semA, 0, 1);
    sem_init(&semB, 0, 0);
    sem_init(&semC, 0, 0);
    pthread_mutex_init(&print_mutex, 0);

    pthread_create(&a, 0, threadA, 0);
    pthread_create(&b, 0, threadB, 0);
    pthread_create(&c, 0, threadC, 0);

    pthread_join(a, 0);
    pthread_join(b, 0);
    pthread_join(c, 0);

    sem_destroy(&semA);
    sem_destroy(&semB);
    sem_destroy(&semC);
    pthread_mutex_destroy(&print_mutex);

    return 0;
}
