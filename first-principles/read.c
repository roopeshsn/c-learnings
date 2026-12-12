#include<stdio.h>
#include <unistd.h>
#include <fcntl.h>

int main() {
    // int x;
    // scanf("%d", &x);
    // printf("%d\n", x);

    // char buffer[100];
    // if (fgets(buffer, sizeof(buffer), stdin) != NULL) {
    //     printf("You typed: %s", buffer);
    // }


    int fd = open("file.txt", O_RDONLY);
    char buffer[100];
    ssize_t n = read(fd, buffer, sizeof(buffer));
    close(fd);
    for(int i = 0; i < 100; i++) {
        printf("%c", buffer[i]);
    }
}