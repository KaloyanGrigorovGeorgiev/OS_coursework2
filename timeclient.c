#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <netdb.h>
#include <errno.h>

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "timeclient: usage: timeclient <host> <port>\n");
        return 1;
    }

    char *endptr;
    long port = strtol(argv[2], &endptr, 10);
    if (*endptr != '\0' || port <= 0 || port > 65535) {
        fprintf(stderr, "timeclient: invalid port: %s\n", argv[2]);
        return 1;
    }

    struct addrinfo hints = {0};
    hints.ai_family = AF_UNSPEC;
    hints.ai_socktype = SOCK_STREAM;

    struct addrinfo *res;
    int err = getaddrinfo(argv[1], argv[2], &hints, &res);
    if (err != 0) {
        fprintf(stderr, "timeclient: %s\n", gai_strerror(err));
        return 1;
    }

    int sock_fd = -1;
    struct addrinfo *rp;
    for (rp = res; rp != NULL; rp = rp->ai_next) {
        sock_fd = socket(rp->ai_family, rp->ai_socktype, rp->ai_protocol);
        if (sock_fd < 0)
            continue;
        if (connect(sock_fd, rp->ai_addr, rp->ai_addrlen) == 0)
            break;
        close(sock_fd);
        sock_fd = -1;
    }
    freeaddrinfo(res);

    if (sock_fd < 0) {
        fprintf(stderr, "timeclient: %s\n", strerror(errno ? errno : ECONNREFUSED));
        return 1;
    }

    char buf[256];
    ssize_t n;
    while ((n = read(sock_fd, buf, sizeof(buf))) > 0) {
        fwrite(buf, 1, n, stdout);
    }
    if (n < 0) {
        perror("timeclient: read");
        close(sock_fd);
        return 1;
    }

    close(sock_fd);
    return 0;
}
