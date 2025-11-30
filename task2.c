#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

long long balance = 0;
pthread_mutex_t mutex;
pthread_spinlock_t spin;

typedef enum { use_mutex, use_spin } lock_mode;
lock_mode mode = use_mutex;

int deposits = 4;
int withdraws = 4;
long long repeats = 100000;

void *deposit(void *_) {
    for (long long i = 0; i < repeats; i++) {
        if (mode == use_mutex) pthread_mutex_lock(&mutex);
        if (mode == use_spin)  pthread_spin_lock(&spin);
        balance++;
        if (mode == use_mutex) pthread_mutex_unlock(&mutex);
        if (mode == use_spin)  pthread_spin_unlock(&spin);
    }
    return 0;
}

void *withdraw(void *_) {
    for (long long i = 0; i < repeats; i++) {
        if (mode == use_mutex) pthread_mutex_lock(&mutex);
        if (mode == use_spin)  pthread_spin_lock(&spin);
        balance--;
        if (mode == use_mutex) pthread_mutex_unlock(&mutex);
        if (mode == use_spin)  pthread_spin_unlock(&spin);
    }
    return 0;
}

int main(int argc, char **argv) {
    if (argc >= 2 && strcmp(argv[1], "spin") == 0) mode = use_spin;

    if (mode == use_mutex) pthread_mutex_init(&mutex, 0);
    if (mode == use_spin)  pthread_spin_init(&spin, 0);

    pthread_t d[deposits], w[withdraws];

    for (int i = 0; i < deposits; i++) pthread_create(&d[i], 0, deposit, 0);
    for (int i = 0; i < withdraws; i++) pthread_create(&w[i], 0, withdraw, 0);

    for (int i = 0; i < deposits; i++) pthread_join(d[i], 0);
    for (int i = 0; i < withdraws; i++) pthread_join(w[i], 0);

    printf("final balance: %lld\n", balance);

    if (mode == use_mutex) pthread_mutex_destroy(&mutex);
    if (mode == use_spin)  pthread_spin_destroy(&spin);
    return 0;
}

