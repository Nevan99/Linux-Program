
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>

#include <pthread.h>
#define SERVER_IP "127.0.0.1"   // localhost for local client
#define PORT 12346
#define BUF_SIZE 512

int main() {
    int sockfd;
    struct sockaddr_in serv_addr;
    char buf[BUF_SIZE];
    ssize_t recv_size;

    sockfd = socket(AF_INET, SOCK_STREAM, 0);
    if (sockfd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    serv_addr.sin_family = AF_INET;
    serv_addr.sin_port = htons(PORT);
    inet_pton(AF_INET, SERVER_IP, &serv_addr.sin_addr);

    if (connect(sockfd, (struct sockaddr *)&serv_addr, sizeof(serv_addr)) < 0) {
        perror("connect");
        close(sockfd);
        exit(EXIT_FAILURE);
    }

    printf("Connected to chat server. Type messages below:\n");

    // Thread for sending messages
    void *send_thread(void *arg) {
        int sockfd = *(int *)arg;
        char buf[BUF_SIZE];
        while (1) {
            printf("You: ");
            if (fgets(buf, BUF_SIZE, stdin) == NULL) break;
            if (send(sockfd, buf, strlen(buf), 0) <= 0) break;
        }
        return NULL;
    }

    // Thread for receiving messages
    void *recv_thread(void *arg) {
        int sockfd = *(int *)arg;
        char buf[BUF_SIZE + 1];
        ssize_t recv_size;
        while (1) {
            recv_size = recv(sockfd, buf, BUF_SIZE, 0);
            if (recv_size <= 0) break;
            buf[recv_size] = '\0';
            printf("Peer: %s", buf);
        }
        return NULL;
    }

    pthread_t t_send, t_recv;
    pthread_create(&t_send, NULL, send_thread, &sockfd);
    pthread_create(&t_recv, NULL, recv_thread, &sockfd);

    // Wait for either thread to finish
    pthread_join(t_send, NULL);
    pthread_join(t_recv, NULL);

    close(sockfd);
    return 0;
}