#include<stdlib.h>
#include <unistd.h>
#include<stdio.h>
#include<pthread.h>

int counter = 0;
pthread_mutex_t mutexCounter;

unsigned long gettid() {
    return (unsigned long)pthread_self();
}

void* routine(void *arg) {
    while(counter <= 100) {
        pthread_mutex_lock(&mutexCounter);
        printf("Counter: %d\n", counter++);
        pthread_mutex_unlock(&mutexCounter);
        // sleep(1);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    pthread_t t1, t2;
    pthread_mutex_init(&mutexCounter, NULL);
    pthread_create(&t1, NULL, &routine, NULL);
    pthread_create(&t2, NULL, &routine, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_mutex_destroy(&mutexCounter);
    return 0;
}