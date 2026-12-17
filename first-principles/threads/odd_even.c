#include<stdlib.h>
#include <unistd.h>
#include<stdio.h>
#include<pthread.h>

#define MAX_COUNT 100

int counter = 0;
int turn = 0;
pthread_mutex_t mutexCounter;
pthread_cond_t mutexCond;

void* print_odd_even(void *arg) {
    int thread_id = *(int*)arg;
    while(1) {
        pthread_mutex_lock(&mutexCounter);
        int turn = counter % 2;
        while ( turn != thread_id && counter <= MAX_COUNT) {
            pthread_cond_wait(&mutexCond, &mutexCounter);
        }
        if (counter > MAX_COUNT) {
            pthread_cond_signal(&mutexCond);
            pthread_mutex_unlock(&mutexCounter);
            break;
        }
        if (thread_id == 0) {
            printf("Even thread: %d\n", counter);
        } else {
            printf("Odd thread: %d\n", counter);
        }
        counter++;
        pthread_cond_signal(&mutexCond);
        pthread_mutex_unlock(&mutexCounter);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t t1, t2;
    int id1 = 0;
    int id2 = 1;
    pthread_mutex_init(&mutexCounter, NULL);
    pthread_cond_init(&mutexCond, NULL);
    pthread_create(&t1, NULL, &print_odd_even, &id1);
    pthread_create(&t2, NULL, &print_odd_even, &id2);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_mutex_destroy(&mutexCounter);
    pthread_cond_destroy(&mutexCond);
    return 0;
}