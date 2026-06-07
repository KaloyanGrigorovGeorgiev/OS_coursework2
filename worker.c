#include <stdio.h>
#include <signal.h>
#include <unistd.h>

static volatile sig_atomic_t stop_flag = 0;
static volatile sig_atomic_t status_flag = 0;
static volatile sig_atomic_t current_tick = 0;

static void handle_stop(int signo) {
    (void)signo;
    stop_flag = 1;
}

static void handle_usr1(int signo) {
    (void)signo;
    status_flag = 1;
}

int main(void) {
    struct sigaction sa_stop = {0};
    sa_stop.sa_handler = handle_stop;
    sigemptyset(&sa_stop.sa_mask);
    sa_stop.sa_flags = 0;

    struct sigaction sa_usr1 = {0};
    sa_usr1.sa_handler = handle_usr1;
    sigemptyset(&sa_usr1.sa_mask);
    sa_usr1.sa_flags = 0;

    sigaction(SIGINT,  &sa_stop, NULL);
    sigaction(SIGTERM, &sa_stop, NULL);
    sigaction(SIGUSR1, &sa_usr1, NULL);

    int counter = 0;

    while (!stop_flag) {
        sleep(1);

        if (stop_flag)
            break;

        ++counter;
        current_tick = counter;
        printf("tick %d\n", counter);
        fflush(stdout);

        if (status_flag) {
            status_flag = 0;
            printf("status: tick %d\n", counter);
            fflush(stdout);
        }
    }

    printf("shutdown after %d ticks\n", counter);
    fflush(stdout);
    return 0;
}