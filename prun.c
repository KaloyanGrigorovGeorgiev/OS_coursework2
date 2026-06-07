#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <fcntl.h>

int main(int argc, char *argv[]) {
    int n = argc - 1; 
    pid_t pids[n];

    for (int i = 0; i < n; i++) {
        pids[i] = fork();

        if (pids[i] < 0) {
            perror("prun: fork");
            exit(1);
        }

        if (pids[i] == 0) {

            int devnull = open("/dev/null", O_WRONLY);
            if (devnull >= 0) {
                dup2(devnull, STDOUT_FILENO);
                close(devnull);
            }

            char *copy = strdup(argv[i + 1]);
            char *words[64];
            int k = 0;
            char *token = strtok(copy, " ");
            while (token != NULL) {
                words[k++] = token;
                token = strtok(NULL, " ");
            }
            words[k] = NULL;
            execvp(words[0], words);

            perror("prun: execvp");
            exit(127);
        }

    }

    for (int i = 0; i < n; i++) {
        int status;
        pid_t pid = waitpid(-1, &status, 0); 
        int idx = 0;
        for (int j = 0; j < n; j++) {
            if (pids[j] == pid) {
                idx = j;
                break;
            }
        }

        int code = WIFEXITED(status) ? WEXITSTATUS(status) : 1;
        printf("[%d] \"%s\" exited with status %d\n", pid, argv[idx + 1], code);
    }

    return 0;
}