#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>

long long counter = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spin;
int n = 4;
long long m = 1000000;

typedef enum { sync_none, sync_mutex, sync_spin } sync_mode;
sync_mode mode = sync_none;

void *worker(void *_) {
    for (long long i = 0; i < m; i++) {
        if (mode == sync_mutex) pthread_mutex_lock(&mutex);
        if (mode == sync_spin)  pthread_spin_lock(&spin);
        counter++;
        if (mode == sync_mutex) pthread_mutex_unlock(&mutex);
        if (mode == sync_spin)  pthread_spin_unlock(&spin);
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc < 2) return 1;
    if (strcmp(argv[1], "mutex") == 0) mode = sync_mutex;
    if (strcmp(argv[1], "spin") == 0)  mode = sync_spin;
    if (argc >= 3) n = atoi(argv[2]);
    if (argc >= 4) m = atoll(argv[3]);

    if (mode == sync_mutex) pthread_mutex_init(&mutex, 0);
    if (mode == sync_spin)  pthread_spin_init(&spin, 0);

    pthread_t *t = malloc(n * sizeof(pthread_t));
    for (int i = 0; i < n; i++) pthread_create(&t[i], 0, worker, 0);
    for (int i = 0; i < n; i++) pthread_join(t[i], 0);

    printf("%lld\n%lld\n", (long long)(n * m), counter);

    if (mode == sync_mutex) pthread_mutex_destroy(&mutex);
    if (mode == sync_spin)  pthread_spin_destroy(&spin);
    return 0;
}

