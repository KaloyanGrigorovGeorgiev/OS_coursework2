#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <sys/wait.h>
#include <signal.h>

void sigchld_handler(int s) {
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

int main(int argc, char *argv[]) {
    if (argc != 2) { fprintf(stderr, "Usage: %s <port>\n", argv[0]); return 1; }

    int port = atoi(argv[1]);
    int srv = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(srv, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    struct sockaddr_in addr = {
        .sin_family = AF_INET,
        .sin_addr.s_addr = INADDR_ANY,
        .sin_port = htons(port)
    };
    bind(srv, (struct sockaddr*)&addr, sizeof(addr));
    listen(srv, 10);

    signal(SIGCHLD, sigchld_handler);

    while (1) {
        int cli = accept(srv, NULL, NULL);
        if (cli < 0) continue;

        if (fork() == 0) {
            close(srv);
            char buf[1024];
            int n;
            while ((n = read(cli, buf, sizeof(buf))) > 0)
                write(cli, buf, n);
            close(cli);
            exit(0);
        }
        close(cli);
    }
}
