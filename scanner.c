#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

int scan_port(char *ip, int port) {
    int sock;
    struct sockaddr_in target;

    sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) return -1;

    struct timeval tv = {1, 0};
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof(tv));
    setsockopt(sock, SOL_SOCKET, SO_SNDTIMEO, &tv, sizeof(tv));

    target.sin_family = AF_INET;
    target.sin_port = htons(port);
    target.sin_addr.s_addr = inet_addr(ip);

    int result = connect(sock, (struct sockaddr *)&target, sizeof(target));
    close(sock);

    return (result == 0) ? 1 : 0;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: ./scanner <IP> <start_port> <end_port>\n");
        return 1;
    }

    char *ip = argv[1];
    int start = atoi(argv[2]);
    int end   = atoi(argv[3]);

    printf("Scanning %s ports %d to %d...\n", ip, start, end);

    for (int port = start; port <= end; port++) {
        if (scan_port(ip, port) == 1) {
            printf("[OPEN]  Port %d\n", port);
        }
    }

    printf("Scan complete.\n");
    return 0;
}
