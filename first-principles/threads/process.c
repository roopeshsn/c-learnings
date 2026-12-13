#include<stdlib.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif
#include<stdio.h>
#include<pthread.h>

int main(int argc, char *argv[]) {
    int pid = fork();
    printf("Hello from process %d!\n", getpid());
    return 0;
}