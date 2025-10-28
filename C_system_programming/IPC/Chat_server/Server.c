#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <pthread.h>

#define PORT 12346
#define BUF_SIZE 512

int main() {
    int server_fd, client1_fd, client2_fd;
    struct sockaddr_in server_addr, client_addr;
    socklen_t addrlen = sizeof(client_addr);
    // Buffer and thread data will be handled in thread functions

    // Struct for thread arguments
    struct relay_args {
        int from_fd;
        int to_fd;
    };

    // Thread function to relay messages from one client to another
    void *relay_messages(void *arg) {
        struct relay_args *args = (struct relay_args *)arg;
        int from_fd = args->from_fd;
        int to_fd = args->to_fd;
        char buf[BUF_SIZE];
        ssize_t recv_size;
        while (1) {
            recv_size = recv(from_fd, buf, BUF_SIZE, 0);
            if (recv_size <= 0) break; // Client disconnected
            send(to_fd, buf, recv_size, 0);
        }
        free(arg); // Free the argument struct
        return NULL;
    }

    // Create socket
    server_fd = socket(AF_INET, SOCK_STREAM, 0);
    if (server_fd == -1) {
        perror("socket");
        exit(EXIT_FAILURE);
    }

    int opt = 1;
    setsockopt(server_fd, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    // Bind socket
    server_addr.sin_family = AF_INET;
    server_addr.sin_addr.s_addr = INADDR_ANY;
    server_addr.sin_port = htons(PORT);

    if (bind(server_fd, (struct sockaddr *)&server_addr, sizeof(server_addr)) == -1) {
        perror("bind");
        close(server_fd);
        exit(EXIT_FAILURE);
    }

    // Listen
    if (listen(server_fd, 2) == -1) {
        perror("listen");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Waiting for 2 clients...\n");

    // Accept first client
    client1_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (client1_fd == -1) {
        perror("accept client1");
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Client 1 connected.\n");

    // Accept second client
    client2_fd = accept(server_fd, (struct sockaddr *)&client_addr, &addrlen);
    if (client2_fd == -1) {
        perror("accept client2");
        close(client1_fd);
        close(server_fd);
        exit(EXIT_FAILURE);
    }
    printf("Client 2 connected.\n");

    // Create threads for bidirectional communication
    pthread_t t1, t2;
    struct relay_args *args1 = malloc(sizeof(struct relay_args));
    struct relay_args *args2 = malloc(sizeof(struct relay_args));
    args1->from_fd = client1_fd;
    args1->to_fd = client2_fd;
    args2->from_fd = client2_fd;
    args2->to_fd = client1_fd;

    pthread_create(&t1, NULL, relay_messages, args1);
    pthread_create(&t2, NULL, relay_messages, args2);

    // Wait for either thread to finish (client disconnects)
    pthread_join(t1, NULL);
    pthread_join(t2, NULL);

    // Cleanup
    close(client1_fd);
    close(client2_fd);
    close(server_fd);
    return 0;
}