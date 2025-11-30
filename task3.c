#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define BUFFER_SIZE 8
#define P 3
#define C 3
#define K 5

int buffer[BUFFER_SIZE];
int in_pos = 0, out_pos = 0;
sem_t empty_slots, full_slots;
pthread_mutex_t buffer_mutex;

void *producer(void *arg) {
    int id = *(int*)arg;
    for (int i = 0; i < K; i++) {
        sem_wait(&empty_slots);
        pthread_mutex_lock(&buffer_mutex);
        buffer[in_pos] = i;
        printf("producer %d produced %d at %d\n", id, i, in_pos);
        in_pos = (in_pos + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&full_slots);
        usleep(50000);
    }
    free(arg);
    return 0;
}

void *consumer(void *arg) {
    int id = *(int*)arg;
    for (int i = 0; i < K; i++) {
        sem_wait(&full_slots);
        pthread_mutex_lock(&buffer_mutex);
        int val = buffer[out_pos];
        printf("consumer %d consumed %d from %d\n", id, val, out_pos);
        out_pos = (out_pos + 1) % BUFFER_SIZE;
        pthread_mutex_unlock(&buffer_mutex);
        sem_post(&empty_slots);
        usleep(70000);
    }
    free(arg);
    return 0;
}

int main() {
    pthread_t producers[P], consumers[C];

    sem_init(&empty_slots, 0, BUFFER_SIZE);
    sem_init(&full_slots, 0, 0);
    pthread_mutex_init(&buffer_mutex, 0);

    for (int i = 0; i < P; i++) {
        int *id = malloc(sizeof(int));
        *id = i;
        pthread_create(&producers[i], 0, producer, id);
    }
    for (int i = 0; i < C; i++) {
        int *id = malloc(sizeof(int));
        *id = i;
        pthread_create(&consumers[i], 0, consumer, id);
    }

    for (int i = 0; i < P; i++)
        pthread_join(producers[i], 0);
    for (int i = 0; i < C; i++)
        pthread_join(consumers[i], 0);

    sem_destroy(&empty_slots);
    sem_destroy(&full_slots);
    pthread_mutex_destroy(&buffer_mutex);
    return 0;
}
