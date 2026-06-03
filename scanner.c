#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <pthread.h>

char *target_ip;

const char* get_service(int port) {
    switch(port) {
        case 21:   return "FTP";
        case 22:   return "SSH";
        case 23:   return "Telnet";
        case 25:   return "SMTP";
        case 53:   return "DNS";
        case 80:   return "HTTP";
        case 110:  return "POP3";
        case 143:  return "IMAP";
        case 443:  return "HTTPS";
        case 3306: return "MySQL";
        case 3389: return "RDP";
        case 8080: return "HTTP-Alt";
        default:   return "Unknown";
    }
}

void* scan_port(void *arg) {
    int port = *(int*)arg;
    free(arg);

    int sock;
    struct sockaddr_in target;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return NULL;

    struct timeval tv = {1, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    target.sin_addr.s_addr = inet_addr(target_ip);

    int result = connect(sock, (struct sockaddr*)&target, sizeof(target));
    close(sock);

    if (result == 0) {
        printf("[OPEN]  Port %-6d %s\n", port, get_service(port));
        fflush(stdout);
    }
    return NULL;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: ./scanner <IP> <start_port> <end_port>\n");
        return 1;
    }

    target_ip = argv[1];
    int start = atoi(argv[2]);
    int end   = atoi(argv[3]);
    int thread_count = end - start + 1;

    printf("Scanning %s ports %d to %d (multithreaded)...\n", target_ip, start, end);

    pthread_t threads[thread_count];

    for (int i = 0; i < thread_count; i++) {
        int *port = malloc(sizeof(int));
        *port = start + i;
        pthread_create(&threads[i], NULL, scan_port, port);
    }

    for (int i = 0; i < thread_count; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("Scan complete.\n");
    return 0;
}
