#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>     // close()
#include <arpa/inet.h>  // inet_pton()
#include <sys/socket.h>

#define BUFFER_SIZE 1024

int main(void) {
    int sockfd;
    struct sockaddr_in server_addr;
    char buffer[BUFFER_SIZE];

    const char *server_ip = "127.0.0.1";
    int server_port = 8080;

    // 1. Create socket
    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd < 0) {
        perror("socket");
        return 1;
    }

    // 2. Set server address
    memset(&server_addr, 0, sizeof(server_addr));
    server_addr.sin_family = AF_INET;
    server_addr.sin_port = htons(server_port);

    if (inet_pton(AF_INET, server_ip, &server_addr.sin_addr) <= 0) {
        perror("inet_pton");
        close(sockfd);
        return 1;
    }

    // 3. Connect to server
    if (connect(sockfd, (struct sockaddr *)&server_addr, sizeof(server_addr)) < 0) {
        perror("connect");
        close(sockfd);
        return 1;
    }

    printf("Connected to server %s:%d\n", server_ip, server_port);

    // 4. Read from socket
    while (1) {
        ssize_t bytes_read = recv(sockfd, buffer, sizeof(buffer), 0);

        if (bytes_read < 0) {
            perror("recv");
            break;
        }

        if (bytes_read == 0) {
            printf("Server closed the connection\n");
            break;
        }

        printf("Received %zd bytes: ", bytes_read);
        fwrite(buffer, 1, bytes_read, stdout);
        printf("\n");
        fflush(stdout);
    }

    // 5. Close socket
    close(sockfd);

    return 0;
}