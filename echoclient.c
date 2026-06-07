#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>

int main(int argc, char *argv[]) {
    if (argc != 4) { fprintf(stderr, "Usage: %s <host> <port> <message>\n", argv[0]); return 1; }

    int sock = socket(AF_INET, SOCK_STREAM, 0);

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_port = htons(atoi(argv[2]))
    };
    inet_pton(AF_INET, argv[1], &addr.sin_addr);

    connect(sock, (struct sockaddr*)&addr, sizeof(addr));

    write(sock, argv[3], strlen(argv[3]));
    shutdown(sock, SHUT_WR);

    char buf[1024];
    int n;
    while ((n = read(sock, buf, sizeof(buf))) > 0)
        write(1, buf, n);

    printf("\n");
    close(sock);
    return 0;
}
