#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>


static char **split_cmd(const char *cmd) {
    char *copy = strdup(cmd);
    if (!copy) return NULL;


    int n = 0;
    char *p = copy;
    while (*p) {
        while (*p == ' ') p++;
        if (*p) { n++; while (*p && *p != ' ') p++; }
    }

    char **argv = malloc((n + 1) * sizeof(char *));
    if (!argv) { free(copy); return NULL; }

    int i = 0;
    p = copy;
    while (*p) {
        while (*p == ' ') p++;
        if (*p) {
            argv[i++] = p;
            while (*p && *p != ' ') p++;
            if (*p) *p++ = '\0';
        }
    }
    argv[i] = NULL;
    return argv;
}

int main(int argc, char *argv[]) {
    if (argc != 3) {
        fprintf(stderr, "pipe2: usage: pipe2 <cmd1> <cmd2>\n");
        return 1;
    }

    int pipefd[2];
    if (pipe(pipefd) == -1) {
        perror("pipe2: pipe");
        return 1;
    }

    pid_t pid1 = fork();
    if (pid1 == -1) {
        perror("pipe2: fork");
        return 1;
    }
    if (pid1 == 0) {
        if (dup2(pipefd[1], STDOUT_FILENO) == -1) {
            perror("pipe2: dup2");
            _exit(1);
        }
        close(pipefd[0]);
        close(pipefd[1]);

        char **cmd1_argv = split_cmd(argv[1]);
        if (!cmd1_argv) { perror("pipe2: malloc"); _exit(1); }
        execvp(cmd1_argv[0], cmd1_argv);
        perror("pipe2: execvp");
        _exit(1);
    }

    pid_t pid2 = fork();
    if (pid2 == -1) {
        perror("pipe2: fork");
        return 1;
    }
    if (pid2 == 0) {
        if (dup2(pipefd[0], STDIN_FILENO) == -1) {
            perror("pipe2: dup2");
            _exit(1);
        }
        close(pipefd[0]);
        close(pipefd[1]);

        char **cmd2_argv = split_cmd(argv[2]);
        if (!cmd2_argv) { perror("pipe2: malloc"); _exit(1); }
        execvp(cmd2_argv[0], cmd2_argv);
        perror("pipe2: execvp");
        _exit(1);
    }

    close(pipefd[0]);
    close(pipefd[1]);

    int status1, status2;
    waitpid(pid1, &status1, 0);
    waitpid(pid2, &status2, 0);

    if (WIFEXITED(status2)) {
        return WEXITSTATUS(status2);
    } else if (WIFSIGNALED(status2)) {
        return 128 + WTERMSIG(status2);
    }
    return 1;
}