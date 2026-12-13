#include<stdlib.h>
#include <unistd.h>
#include<stdio.h>
#include<pthread.h>

int counter = 0;
pthread_mutex_t mutex;

unsigned long gettid() {
    return (unsigned long)pthread_self();
}

void* routine(void *arg) {
    printf("Test from threads! Process: %d, Thread: %ld \n", getpid(), gettid());
    sleep(3);
    pthread_mutex_lock(&mutex);
    for(int i = 0; i < 100; i++) {
        counter++;
    }
    pthread_mutex_unlock(&mutex);
    printf("Thread ending! Process: %d, Thread: %ld \n", getpid(), gettid());
    return NULL;
}

int main(int argc, char *argv[]) {
    printf("counter: %d\n", counter);
    pthread_t t1, t2;
    pthread_mutex_init(&mutex, NULL);
    pthread_create(&t1, NULL, &routine, NULL);
    pthread_create(&t2, NULL, &routine, NULL);
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);
    pthread_mutex_destroy(&mutex);
    printf("Threads has finished! Process: %d, Thread: %ld \n", getpid(), gettid());

    printf("counter: %d", counter);
    return 0;
}